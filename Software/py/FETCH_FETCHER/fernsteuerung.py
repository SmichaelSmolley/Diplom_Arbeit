"""Netzwerk-Fernsteuerung: ein zweiter PC steuert das Messgerät über diesen PC.

Ablauf
  Laptop (hängt per COM-Port am Gerät):  "Fernsteuerung erlauben" -> FernServer
      lauscht auf TCP-Port 7777 und zeigt Adresse + PIN an.
  Anderer PC:  Adresse + PIN eingeben -> Instrument.connect_remote()
      Danach arbeitet die GUI dort genau wie mit einem COM-Port.

Protokoll
  1. Client sendet  "FETCH-PIN <pin>\\n"
  2. Server antwortet "FETCH-OK\\n" | "FETCH-DENIED\\n" | "FETCH-BUSY\\n"
  3. Danach werden die Bytes 1:1 durchgereicht: Client -> UART, UART -> Client.

Nur für das Labornetz gedacht: keine Verschlüsselung, die PIN geht im Klartext.
"""

import socket
import threading

PORT = 7777
HELLO = b"FETCH-PIN "
OK, DENIED, BUSY = b"FETCH-OK\n", b"FETCH-DENIED\n", b"FETCH-BUSY\n"


def eigene_ip():
    """IP-Adresse dieses PCs im lokalen Netz (es wird nichts gesendet)."""
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.connect(("10.255.255.255", 1))
        ip = s.getsockname()[0]
        s.close()
        return ip
    except OSError:
        try:
            return socket.gethostbyname(socket.gethostname())
        except OSError:
            return "?"


def rechnername():
    return socket.gethostname()


class FernServer:
    """Reicht die serielle Verbindung eines Instrument an genau einen Netzwerk-Client weiter."""

    def __init__(self, instrument, pin, port=PORT):
        self.instrument = instrument
        self.pin = str(pin)
        self.port = port
        self._sock = None
        self._client = None
        self._client_addr = None
        self._lock = threading.Lock()
        self._running = False

    @property
    def client_connected(self):
        return self._client is not None

    def _log(self, kind, text):
        self.instrument.log_queue.put((kind, text))

    # ---------- Start / Stopp ----------
    def start(self):
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        sock.bind(("", self.port))           # OSError, wenn der Port belegt ist
        sock.listen(1)
        sock.settimeout(1.0)
        self._sock = sock
        self._running = True
        threading.Thread(target=self._accept_loop, name="FETCH-fern-accept", daemon=True).start()
        self._log("SYSTEM", f"Fernsteuerung aktiv: {eigene_ip()}:{self.port}")

    def stop(self):
        self._running = False
        self._drop_client("Fernsteuerung beendet.")
        if self._sock is not None:
            try:
                self._sock.close()
            except OSError:
                pass
            self._sock = None

    # ---------- Verbindungen ----------
    def _accept_loop(self):
        while self._running:
            try:
                conn, addr = self._sock.accept()
            except socket.timeout:
                continue
            except OSError:
                break
            threading.Thread(target=self._handshake, args=(conn, addr), daemon=True).start()

    def _handshake(self, conn, addr):
        try:
            conn.settimeout(10)
            line = b""
            while not line.endswith(b"\n") and len(line) < 64:
                chunk = conn.recv(1)
                if not chunk:
                    break
                line += chunk
            line = line.strip()
            if not line.startswith(HELLO) or line[len(HELLO):].decode(errors="replace") != self.pin:
                conn.sendall(DENIED)
                conn.close()
                self._log("ERROR", f"Fernsteuerung: falsche PIN von {addr[0]}, abgewiesen.")
                return
            with self._lock:
                if self._client is not None:
                    conn.sendall(BUSY)
                    conn.close()
                    self._log("SYSTEM", f"Fernsteuerung: {addr[0]} abgewiesen, schon verbunden.")
                    return
                conn.sendall(OK)
                conn.settimeout(1.0)
                self._client, self._client_addr = conn, addr
                self.instrument.tap = self._to_client      # UART -> Client
            self._log("SYSTEM", f"Fernsteuerung: {addr[0]} verbunden und steuert jetzt das Gerät.")
            self._client_loop(conn)
        except OSError:
            try:
                conn.close()
            except OSError:
                pass

    def _client_loop(self, conn):
        """Client -> UART. Läuft, bis der Client trennt oder stop() kommt."""
        rest = b""
        while self._running and self._client is conn:
            try:
                data = conn.recv(4096)
            except socket.timeout:
                continue
            except OSError:
                break
            if not data:
                break
            if not self.instrument.write_raw(data):
                self._log("ERROR", "Fernsteuerung: Weitergabe an das Gerät fehlgeschlagen.")
            # gesendete Zeilen auch hier im Log zeigen
            rest += data
            *lines, rest = rest.replace(b"\r", b"").split(b"\n")
            for line in lines:
                if line:
                    self._log("TX", f"[Fern] {line.decode(errors='replace')}")
        self._drop_client(f"Fernsteuerung: {self._client_addr[0] if self._client_addr else '?'} getrennt.")

    def _to_client(self, data):
        conn = self._client
        if conn is None:
            return
        try:
            conn.sendall(data)
        except OSError:
            self._drop_client("Fernsteuerung: Verbindung zum Client verloren.")

    def _drop_client(self, message):
        with self._lock:
            conn, self._client = self._client, None
            if self.instrument.tap == self._to_client:
                self.instrument.tap = None
        if conn is not None:
            try:
                conn.close()
            except OSError:
                pass
            self._log("SYSTEM", message)
