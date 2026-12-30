/* =====================================================================
 * measure.c - Messablaeufe vom FETCH Stand: 27.11.2026
 *
 *  DAC AD5689:  Kanal A = Gate (source1), Kanal B = Drain (source2)
 *  ADC ADS8866: misst den Strom ueber den TIA (Rohwerte, Umrechnung am PC)
 *  TIM3:        Zeitbasis fuer Transienten / Stress / MSM
 *
 *  Messarten: IDVG ... Zeile 52
							 transient ... Zeile 111
							 wait_temp_equi ... Zeile 198
			         stress ... Zeile 288
							 MSM ... Zeile 339
 *  Alle Messungen schreiben in buffer[] und senden danach Header + Daten.
 *  Am Ende jeder Messung: DUT spannungsfrei, abort_requested = false, LED aus.
 * ===================================================================== */
 
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include "measure.h"
#include "ADS8866.h"
#include "AD5689.h"
#include "TIMER.h"
#include "UART.h"        
#include "PINs.h"        
#include "settings.h"
#include "SEND_DATA.h"
#include "temp.h"

#define BUF_MAX 8000u                     /* 10 kB*/
#define TEMP_WINDOW      30        /* Anzahl Messwerte im Fenster */
#define TEMP_STABLE_K    0.5f      /* erlaubte Schwankung im Fenster */
#define TEMP_MAX_MEAS    4500

#define CHUNK_N      1000u                 /* Werte pro Paket                    */
#define CHK_HDR_LEN  23u                   /* "#CHK SEQ=00000 N=1000\r\n" = 23   */
#define CHK_END_MAX  24u                   /* "#CEND SUM=65535\r\n" + Reserve     */

#define TXBUF_LEN    (CHK_HDR_LEN + 2u * CHUNK_N + CHK_END_MAX)   /* 2047 Byte */

/* gemeinsamer Speicher: entweder Messpuffer (ADC-Rohwerte, alle Messarten)
   ODER die 2 Pakete fuers Streaming - nie beides gleichzeitig */
static union {
	uint16_t buffer[BUF_MAX];
	uint8_t  txbuf[2][TXBUF_LEN];
} mem;
/* Zeiger statt #define, damit lokale Variablen namens "buffer" (z. B. in
   wait_temp_equi) weiter funktionieren */
static uint16_t *const buffer = mem.buffer;
static uint8_t (*const txbuf)[TXBUF_LEN] = mem.txbuf;

static void transient_stream(Measure_Param *param);   /* weiter unten */

/* ---------------------------------------------------------------------
 * get_adc_average: avg ADC-Wandlungen mitteln (gerundet), avg=0 -> 1
 * --------------------------------------------------------------------- */
static uint16_t get_adc_average(uint32_t avg)
{
	uint32_t sum = 0;
	uint32_t i;

	if (avg == 0)
		avg = 1;
	for (i = 0; i < avg; i++)
		sum += ADS8866_GET_CONV();
	return (uint16_t)((sum + avg / 2u) / avg);    /* gerundet */
}

/* ---------------------------------------------------------------------
 * IDVG: Transferkennlinie ID(VG)
 *  Drain fix auf source2_voltage, Gate von sweep_start bis sweep_stop
 *  in sweep_step-Schritten; pro Punkt sweep_time [ms] einschwingen.
 * --------------------------------------------------------------------- */
void IDVG(Measure_Param *param)
{
	Data_Header hdr;
	uint32_t n, i;
	float step, span;

	param->sense_mode_idvg = false;               

	if (measure_prepare(param))
	{
		/* Punktanzahl: |Stop-Start|/Step + 1, gerundet */
		step = param->source1_sweep_step;
		if (step < 0.0f) step = -step;
			span = param->source1_sweep_stop - param->source1_sweep_start;
		if (span < 0.0f) span = -span;
		if (step <= 0.0f)
			n = 1;
		else
			n = (uint32_t)(span / step + 0.5f) + 1u;
		if (n > BUF_MAX)
			n = BUF_MAX;
		if (param->source1_sweep_stop < param->source1_sweep_start)
			step = -step;                         /* abwaerts sweepen */

		AD5689_set_Voltage(param->source2_voltage, AD5689_ADDR_DAC_B);   /* Drain fix */

		/* Sweep: Gate setzen -> einschwingen -> messen (abbrechbar) */
		for (i = 0; i < n; i++)
		{
			if (abort_requested)
				break;
			AD5689_set_Voltage(param->source1_sweep_start + (float)i * step, AD5689_ADDR_DAC_A);
			wait_ms((int)(param->source1_sweep_time + 0.5f));             /* einschwingen */
			buffer[i] = get_adc_average(param->sense_average);
		}

		/* Ergebnis senden: Header (Typ, Punktanzahl, Range, Mittelung) + Rohdaten */
		memset(&hdr, 0, sizeof(hdr));            
		hdr.type  = DATA_IDVG;
		hdr.n     = i;                            
		hdr.range = (param->sense_range == SENSE_RANGE_100n) ? 0u : 1u;
		hdr.avg   = param->sense_average;

		send_measure_header(&hdr);
		send_measure_buffer(&hdr, buffer);
	}

	/* Aufraeumen: DUT spannungsfrei, Abort zuruecksetzen, LED aus */
	AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_A);  
	AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_B);
	abort_requested = false;
	LED_MEASURE = 0;
}

/* ---------------------------------------------------------------------
 * transient: ID(t) bei konstanter Gate- und Drain-Spannung
 *  Nach settle_ms werden transient_points Punkte im festen Abstand
 *  dt_us (TIM3) aufgenommen. Zu spaete Punkte werden gezaehlt (late).
 * --------------------------------------------------------------------- */
void transient(Measure_Param *param)
{
	Data_Header hdr;
	uint32_t n, i, dt;
	uint16_t late = 0;

	param->sense_mode_transient = false;        /* Start-Flag zuruecksetzen */
	if (measure_prepare(param))
	{
		if (param->transient_stream)
		{
			transient_stream(param);             /* Daten waehrend der Messung */
		}
		else
		{
			n = param->transient_points;
			if (n == 0)       n = 1;
			if (n > BUF_MAX)  n = BUF_MAX;

			/* Arbeitspunkt anlegen und einschwingen lassen */
			AD5689_set_Voltage(param->source2_voltage, AD5689_ADDR_DAC_B);
			AD5689_set_Voltage(param->source1_voltage, AD5689_ADDR_DAC_A);
			wait_ms((int)param->transient_settle_ms);

			/* TIM3 gibt den Takt vor; Rueckgabe = tatsaechlich eingestelltes dt */
			dt = tim3_set_period(param->transient_dt_us);
			tim3_start();                     /* t = 0 */

			for (i = 0; i < n; i++)
			{
				if (i > 0)
				{
					/* UIF schon gesetzt -> letzte Messung dauerte laenger als dt */
					if (TIM3->SR & TIM_SR_UIF)
						late++;
					if (tim3_wait())          /* ABORT */
						break;
				}
				buffer[i] = get_adc_average(param->sense_average);
			}
			tim3_stop();

			memset(&hdr, 0, sizeof(hdr));    /* nicht benutzte Felder = 0 */
			hdr.type       = DATA_TRANSIENT;
			hdr.n          = i;               /* bei ABORT weniger */
			hdr.range      = (param->sense_range == SENSE_RANGE_100n) ? 0u : 1u;
			hdr.avg        = param->sense_average;
			hdr.dt_us      = dt;              /* echter Abstand */
			hdr.t_start_us = 0;

			send_measure_header(&hdr);
			send_measure_buffer(&hdr, buffer);

			if (late > 0)                     /* Hinweis erscheint im Python-Log */
			{
				uart_put_string("WARNING: dt zu kurz, Punkte zu spaet: ");
				uart_put_u32(late);
				uart_put_string("\r\n");
			}
		}
	}

	/* Aufraeumen (beide Varianten): DUT spannungsfrei, Abort zuruecksetzen, LED aus */
	AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_A);
	AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_B);
	abort_requested = false;
	LED_MEASURE = 0;
}

/* Kopf- und Endzeile in das Paket schreiben, Rueckgabe = Gesamtlaenge */
static uint16_t chunk_finish(uint8_t *b, uint32_t seq, uint32_t n, uint16_t sum)
{
	char tmp[32];
	uint16_t pos;
	int len;

	sprintf(tmp, "#CHK SEQ=%05lu N=%04lu\r\n", (unsigned long)(seq % 100000u),
	        (unsigned long)n);                   /* feste Laenge 23 Zeichen    */
	memcpy(b, tmp, CHK_HDR_LEN);                 /* ohne '\0' -> Daten bleiben */
	pos = (uint16_t)(CHK_HDR_LEN + 2u * n);
	len = sprintf(tmp, "#CEND SUM=%u\r\n", (unsigned)sum);
	memcpy(b + pos, tmp, (size_t)len);
	return (uint16_t)(pos + (uint16_t)len);
}

/* ---------------------------------------------------------------------
 * transient_stream: wie transient(), aber die Daten gehen waehrend der
 *  Messung paketweise per DMA raus (Ping-Pong). Punkte unbegrenzt.
 * --------------------------------------------------------------------- */

static void transient_stream(Measure_Param *param)
{
  Data_Header hdr;
	uint32_t n, i, dt, j = 0, seq = 0;
	uint16_t sum_chunk = 0, sum_all = 0, late = 0, overrun = 0, v, len;
	uint8_t act = 0;                             /* Haelfte, die gefuellt wird */
	uint8_t *data;
	
	n = param->transient_points;
	if (n == 0) n = 1;
	
	AD5689_set_Voltage(param->source2_voltage, AD5689_ADDR_DAC_B);
	AD5689_set_Voltage(param->source1_voltage, AD5689_ADDR_DAC_A);
	wait_ms((int)param->transient_settle_ms);
	
	dt = tim3_set_period(param->transient_dt_us);
	
	/* Header VOR dem Start, blockierend (dauert ca. 15 ms) */
	memset(&hdr, 0, sizeof(hdr));
	hdr.type  = DATA_TRANSIENT;
	hdr.n     = n;                               /* geplant                    */
	hdr.range = (param->sense_range == SENSE_RANGE_100n) ? 0u : 1u;
	hdr.avg   = param->sense_average;
	hdr.dt_us = dt;
	hdr.chunk = CHUNK_N;
	send_measure_header(&hdr);

	data = &txbuf[act][CHK_HDR_LEN];
	
	tim3_start();                                /* t = 0                      */
	for (i = 0; i < n; i++)
	{
		if (i > 0)
		{
			if (TIM3->SR & TIM_SR_UIF)
				late++;
			if (tim3_wait())                     /* ABORT                      */
				break;
		}
		v = get_adc_average(param->sense_average);
		data[2u * j]      = (uint8_t)(v & 0xFFu);    /* little endian         */
		data[2u * j + 1u] = (uint8_t)(v >> 8);
		sum_chunk = (uint16_t)(sum_chunk + v);
		sum_all   = (uint16_t)(sum_all + v);
		j++;
		
	  if (j == CHUNK_N)                        /* Haelfte voll -> senden     */
		{
			len = chunk_finish(txbuf[act], seq++, j, sum_chunk);
			if (uart1_tx_dma_busy())              /* andere Haelfte noch unterwegs? */
			{
				overrun++;                       /* -> zu schnell fuer die UART */
				uart1_tx_dma_wait();
			}
			uart1_tx_dma_start(txbuf[act], len);
			act ^= 1u;                           /* Rollen tauschen            */
			data = &txbuf[act][CHK_HDR_LEN];
			j = 0;
			sum_chunk = 0;
		}
	}
	
	tim3_stop();

	/* Rest (letztes, evtl. kurzes Paket) */
	if (j > 0)
	{
		len = chunk_finish(txbuf[act], seq++, j, sum_chunk);
		uart1_tx_dma_wait();
		uart1_tx_dma_start(txbuf[act], len);
	}
	uart1_tx_dma_wait();                          /* ab hier wieder uart_put_*  */

	uart_put_string("#END N=");
	uart_put_u32(i);
	uart_put_string(" SUM=");
	uart_put_u32(sum_all);
	uart_put_string(" #DONE\r\n");

	if (late > 0)
	{
		uart_put_string("WARNING: dt zu kurz, Punkte zu spaet: ");
		uart_put_u32(late);
		uart_put_string("\r\n");
	}
	if (overrun > 0)
	{
		uart_put_string("WARNING: UART zu langsam, Pakete verzoegert: ");
		uart_put_u32(overrun);
		uart_put_string("\r\n");
	}
	
}

/* ---------------------------------------------------------------------
 * Temp_equilibrium: true, wenn die letzten TEMP_WINDOW Werte innerhalb
 *  von TEMP_STABLE_K liegen (max - min). Vorher (count < Fenster) false.
 * --------------------------------------------------------------------- */
static bool Temp_equilibrium(float* buffer, int count)
{
	float max = buffer[0];
	float min = buffer[0];
	int i = 0;
	
	if(count < TEMP_WINDOW){return false;}
	
	for(i = 0; i < TEMP_WINDOW; i++)
	{
		if(buffer[i] > max){max = buffer[i];}
		if(buffer[i] < min){min = buffer[i];}
	}
	return ((max - min) <= TEMP_STABLE_K);
}

/* ---------------------------------------------------------------------
 * wait_temp_equi: wartet, bis die Temperatur (Sensor OW_ANALOG) stabil ist
 *  Ringpuffer mit 30 Werten; Ende bei STABLE oder nach TEMP_MAX_MEAS
 *  Messungen (TIMEOUT). Jeder Messwert wird als "#TEMP A=.." gesendet.
 * --------------------------------------------------------------------- */
void wait_temp_equi(Measure_Param *param)
{
	param->temp_equilibrium_wait = false;
	abort_requested = false;  
	
	float buffer[30] = {0};
	char text[32];
	uint16_t count = 0;
	float t;
	int k;
	int i = 0;

	const char *result = "TIMEOUT";
	
	/* messen, gueltige Werte in den Ringpuffer, Stabilitaet pruefen */
	for(k = 0; k < TEMP_MAX_MEAS; k++)
	{
		t = get_temp(OW_ANALOG);
		if (t > -100.0f)                          /* gueltig (Fehlerwert ist -1000) */
		{
			buffer[i] = t;
			i = (i + 1) % TEMP_WINDOW;
			if (count < TEMP_WINDOW)
				count++;
			
			sprintf(text, "#TEMP A=%.2f\r\n", (double)t);    /* Zwischenstand fuers Log */
			uart_put_string(text);
			
		}
		if (Temp_equilibrium(buffer, count))
		{
			result = "STABLE";
			break;
		}
	}
	
	/* Hinweis: result ist nie NULL und abort wird in der Schleife nicht
	   abgefragt -> "#ABORTED" wird derzeit nie ausgegeben */
	if (result == NULL)
	uart_put_string("#ABORTED\r\n");
	else
	{
		sprintf(text, "#TEMP %s A=%.2f\r\n", result, (double)t);
		uart_put_string(text);
	}

	abort_requested = false;
	LED_MEASURE = 0;
}

/* ---------------------------------------------------------------------
 * stress_wait_ms: ms Millisekunden ueber TIM3 (1-ms-Takt) warten.
 *  Rueckgabe true = ABORT waehrend des Wartens.
 * --------------------------------------------------------------------- */
static bool stress_wait_ms(uint32_t ms)
{
	uint32_t k;
	bool aborted = false;

	tim3_set_period(1000u);           /* 1 ms */
	tim3_start();
	for (k = 0; k < ms; k++)
	{
		if (tim3_wait())
		{
			aborted = true;
			break;
		}
	}
	tim3_stop();
	return aborted;
}

/* ---------------------------------------------------------------------
 * stress_on: Stressspannungen anlegen
 *  Gate = stress_voltage; Drain nur bei HCD (Hot Carrier), sonst 0 V (BTI)
 * --------------------------------------------------------------------- */
static void stress_on(const Measure_Param *p)
{
	float vd = (p->stress_type == STRESS_HCD) ? p->stress_drain_voltage : 0.0f;

	AD5689_set_Voltage(p->stress_voltage, AD5689_ADDR_DAC_A);   /* Gate  */
	AD5689_set_Voltage(vd,                AD5689_ADDR_DAC_B);   /* Drain */
}

/* ---------------------------------------------------------------------
 * stress: Stress anlegen, danach optional IDVG und/oder transient
 *  STATIC:  einmal fuer stress_time [ms]
 *  dynamisch: stress_cycles x (on_time an / off_time 0 V)
 * --------------------------------------------------------------------- */
void stress(Measure_Param *param)
{
	uint32_t k;
	bool aborted = false;
	param->stress_output = false;
	
	if(measure_prepare(param))
	{
		if(param->stress_mode == STRESS_STATIC)
		{
			stress_on(param);
			aborted = stress_wait_ms(param->stress_time);
		}
		else //Dynamisch
		{
			/* Pulsstress: an -> warten -> 0 V -> warten */
			for(k = 0; k < param->stress_cycles && !aborted; k++)
			{
				stress_on(param);
				aborted = stress_wait_ms(param->stress_on_time);
				AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_AB);
				if(!aborted)
				{
					aborted = stress_wait_ms(param->stress_off_time);
				}
			}
		}
		AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_AB);
		
		/* optionale Messung direkt nach dem Stress (nur wenn nicht abgebrochen) */
		if(!aborted && param->stress_after_idvg)
		{
			IDVG(param);
		}
		if(!aborted && param->stress_after_transient)
		{
			transient(param);
		}
	}
	
	AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_AB);
	abort_requested = false;
	LED_MEASURE = 0;
}


/* =====================================================================
 * MSM (Measure-Stress-Measure)
 *  Ablauf: [Referenzmessung] -> { Stress t_k -> Messung } x msm_cycles
 *  Stresszeit waechst pro Zyklus um msm_time_factor.
 *  Bei Transient-Messung wachsen die Abstaende annaehernd logarithmisch:
 *  gap = max(dt_min, t * q), q als Festkomma q24 (q24 = q * 2^24).
 * ===================================================================== */

/* Restzeit fuer Abstaende > 16 Bit, die in Stuecken geladen werden */
static uint64_t msm_tim_rest;           

/* naechster Messzeitpunkt: t + max(dt_min, t*q) */
static uint64_t msm_next_time(uint64_t t_us, uint32_t dt_min_us, uint32_t q24)
{
	uint64_t gap = (t_us * q24) >> 24;

	if (gap < dt_min_us)
		gap = dt_min_us;
	return t_us + gap;
}

/* Anzahl Punkte von t_start bis t_stop (bricht bei n_max+1 ab) */
static uint32_t msm_count_points(uint64_t t_start, uint64_t t_stop,
                                 uint32_t dt_min, uint32_t q24, uint32_t n_max)
{
	uint32_t n = 0;
	uint64_t t = t_start;

	while (t <= t_stop && n <= n_max)
	{
		n++;
		t = msm_next_time(t, dt_min, q24);
	}
	return n;
}

/* kleinstes q24, mit dem t_start..t_stop in n_max Punkte passt.
   0 = linear (passt schon mit dt_min). Bisektion, ca. 24 Durchlaeufe,
   wird waehrend des Stresses gerechnet. */
static uint32_t msm_calc_q24(uint64_t t_start, uint64_t t_stop,
                             uint32_t dt_min, uint32_t n_max)
{
	uint32_t lo = 0;
	uint32_t hi = 1uL << 24;             /* q = 1.0 -> Abstand verdoppelt sich */
	uint32_t mid;

	if (msm_count_points(t_start, t_stop, dt_min, 0, n_max) <= n_max)
		return 0;
	while (hi - lo > 1u)
	{
		mid = lo + (hi - lo) / 2u;
		if (msm_count_points(t_start, t_stop, dt_min, mid, n_max) <= n_max)
			hi = mid;
		else
			lo = mid;
	}
	return hi;
}

/* TIM3: 1 Tick = 1 us, ARR pro Punkt neu laden (ARPE aus -> gilt sofort).
   16 Bit: lange Abstaende in Stuecke zerlegen, nie ein winziges Reststueck */
static void msm_tim_load(uint64_t us)
{
	uint32_t chunk;

	if (us == 0u)
		us = 1u;
	if (us > 2u * 65536u)
		chunk = 65536u;
	else if (us > 65536u)
		chunk = (uint32_t)(us / 2u);
	else
		chunk = (uint32_t)us;

	TIM3->ARR    = (uint16_t)(chunk - 1u);
	msm_tim_rest = us - chunk;
}

/* TIM3 fuer MSM einrichten (1 us/Tick) und ersten Zeitpunkt laden */
static void msm_tim_start(uint64_t first_us)       /* t = 0 */
{
	tim3_stop();
	TIM3->CR1 &= (uint16_t)~TIM_CR1_ARPE;        /* neuer ARR gilt sofort */
	TIM3->PSC  = (uint16_t)(SystemCoreClock / 1000000u - 1u);   /* 1 Tick = 1 us */
	TIM3->ARR  = 0xFFFFu;
	TIM3->EGR  = TIM_EGR_UG;                     /* PSC uebernehmen */
	TIM3->SR   = 0;                              /* von UG gesetztes UIF loeschen */
	msm_tim_load(first_us);
	TIM3->CNT  = 0;
	TIM3->CR1 |= TIM_CR1_CEN;
}

/* warten bis zum Soll-Zeitpunkt, true = ABORT */
static bool msm_tim_wait(void)
{
	for (;;)
	{
		if (tim3_wait())                      /* UIF abwarten, true = ABORT */
			return true;
		if (msm_tim_rest == 0u)
			return false;
		msm_tim_load(msm_tim_rest);           /* naechstes Stueck */
	}
}

/* Lesespannungen setzen.
   aus dem Stress: zuerst Gate, dann Drain. Aus 0 V (Zyklus 0): Drain, dann Gate */
static void msm_read_on(const Measure_Param *p, float vg, bool from_stress)
{
	if (from_stress)
	{
		AD5689_set_Voltage(vg,                AD5689_ADDR_DAC_A);   /* Gate  */
		AD5689_set_Voltage(p->source2_voltage, AD5689_ADDR_DAC_B);  /* Drain */
	}
	else
	{
		AD5689_set_Voltage(p->source2_voltage, AD5689_ADDR_DAC_B);  /* Drain */
		AD5689_set_Voltage(vg,                AD5689_ADDR_DAC_A);   /* Gate  */
	}
}

/* ID-VG-Sweep ohne measure_prepare() und ohne Senden, Drain ist schon gesetzt.
   Rueckgabe: gemessene Punkte (bei ABORT weniger) */
static uint32_t idvg_sweep(const Measure_Param *p)
{
	uint32_t n, i;
	float step, span;

	step = p->source1_sweep_step;
	if (step < 0.0f) step = -step;
	span = p->source1_sweep_stop - p->source1_sweep_start;
	if (span < 0.0f) span = -span;
	if (step <= 0.0f)
		n = 1;
	else
		n = (uint32_t)(span / step + 0.5f) + 1u;
	if (n > BUF_MAX)
		n = BUF_MAX;
	if (p->source1_sweep_stop < p->source1_sweep_start)
		step = -step;                            

	for (i = 0; i < n; i++)
	{
		if (abort_requested)
			break;
		AD5689_set_Voltage(p->source1_sweep_start + (float)i * step, AD5689_ADDR_DAC_A);
		wait_ms((int)(p->source1_sweep_time + 0.5f));  
		buffer[i] = get_adc_average(p->sense_average);
	}
	return i;
}


/* Recovery-Zeit ms -> us, begrenzt auf 32 Bit (~71 min) */
static uint64_t msm_stop_us(uint32_t t_rec_ms)
{
	uint64_t t = (uint64_t)t_rec_ms * 1000u;

	if (t > 0xFFFFFFFFuL)
		t = 0xFFFFFFFFuL;
	return t;
}


/* Recovery-Zeit: gleich der Stresszeit oder fester Wert msm_recovery_time */
static uint32_t msm_recovery_ms(const Measure_Param *p, uint32_t t_stress_ms)
{
	return p->msm_recovery_stress_time ? t_stress_ms : p->msm_recovery_time;
}


/* ---------------------------------------------------------------------
 * msm_measure: eine Messung innerhalb des MSM (fuellt buffer[] und hdr,
 *  sendet aber NICHT). Typ: MSM_TRANSIENT, MSM_IDVG oder MSM_SPOT.
 *  cycle 0 = Referenzmessung (kommt aus 0 V, nicht aus dem Stress).
 *  Rueckgabe true = ABORT.
 * --------------------------------------------------------------------- */
static bool msm_measure(const Measure_Param *p, Data_Header *hdr,
                        uint32_t cycle, uint32_t t_stress_sum,
                        uint32_t t_rec_ms, uint32_t q24,
                        uint32_t dt_min, uint32_t n_max,
                        uint16_t *late, uint16_t *clipped)
{
	uint32_t i = 0;
	uint64_t t, next, t_start, t_stop;
	bool aborted = false;
	bool from_stress = (cycle > 0u);

	memset(hdr, 0, sizeof(*hdr));             
	hdr->range       = (p->sense_range == SENSE_RANGE_100n) ? 0u : 1u;
	hdr->avg         = p->sense_average;
	hdr->cycle       = cycle;
	hdr->t_stress_ms = t_stress_sum;

	/* Transiente von meas_delay bis Recovery-Ende, Abstaende wachsen mit q24 */
	if (p->msm_meas_type == MSM_TRANSIENT)
	{
		t_start = (uint64_t)p->msm_meas_delay * 1000u;
		t_stop  = (uint64_t)t_rec_ms * 1000u;
		if (t_stop > 0xFFFFFFFFuL)           
		{
			t_stop = 0xFFFFFFFFuL;
			(*clipped)++;
		}
		if (t_stop < t_start)
			t_stop = t_start;                 

		msm_read_on(p, p->source1_voltage, from_stress);
		msm_tim_start(t_start);               
		t = t_start;
		/* Zeitpunkt abwarten, sofort naechsten Abstand laden, dann messen
		   -> Timer laeuft waehrend der Messung schon weiter (kein Drift) */
		while (i < n_max && t <= t_stop)
		{
			if (msm_tim_wait())             
			{
				aborted = true;
				break;
			}
			next = msm_next_time(t, dt_min, q24);
			msm_tim_load(next - t);          
			buffer[i++] = get_adc_average(p->sense_average);
		
			/* UIF schon gesetzt -> Messung dauerte laenger als der Abstand */
		  if ((TIM3->SR & TIM_SR_UIF) && msm_tim_rest == 0u)
			  (*late)++;
			t = next;
		}
		tim3_stop();

		hdr->type       = DATA_MSM_TRANSIENT;
		hdr->t_start_us = (uint32_t)t_start;
		hdr->t_stop_us  = (uint32_t)t_stop;
		hdr->dt_min_us  = dt_min;
		hdr->log_q24    = q24;
	}
	/* komplette ID-VG-Kennlinie nach meas_delay */
	else if (p->msm_meas_type == MSM_IDVG)
	{
		msm_read_on(p, p->source1_sweep_start, from_stress);
		aborted = delay_ms_abortable(p->msm_meas_delay);
		if (!aborted)
			i = idvg_sweep(p);
		if (abort_requested)
			aborted = true;
		hdr->type = DATA_MSM_IDVG;
	}
	else /* MSM_SPOT */
	{
		/* Einzelpunkt nach meas_delay */
		msm_read_on(p, p->source1_voltage, from_stress);
		aborted = delay_ms_abortable(p->msm_meas_delay);
		if (!aborted)
			buffer[i++] = get_adc_average(p->sense_average);
		hdr->type       = DATA_SPOT;
		hdr->t_start_us = p->msm_meas_delay * 1000u;   
	}

	hdr->n = i;                             
	return aborted;
}

/* ---------------------------------------------------------------------
 * MSM: Hauptablauf Measure-Stress-Measure
 *  Trick: die Daten der letzten Messung werden WAEHREND des naechsten
 *  Stresses gesendet (pending), damit keine Zeit verloren geht.
 *  Warnungen am Ende: late (dt_min zu kurz), clipped (Recovery gekuerzt),
 *  over (Senden dauerte laenger als die Stresszeit).
 * --------------------------------------------------------------------- */
void MSM(Measure_Param *param)
{
	Data_Header hdr;
	uint32_t k, t0, t_stress, sum_ms, t_rec, q24, n_max, dt_min;
	uint16_t late = 0;
	uint16_t over = 0;
	uint16_t clipped = 0;
	bool pending = false;
	bool aborted = false;
	bool transient_type;
	float t_next;

	param->sense_mode_msm = false;
	transient_type = (param->msm_meas_type == MSM_TRANSIENT);

	/* Transient braucht eine Recovery-Zeit > 0 */
	if (transient_type && !param->msm_recovery_stress_time && param->msm_recovery_time == 0u)
	{
		uart_put_string("ERROR: MSM_RECOVERY_TIME = 0\r\n");
	}
	else if (measure_prepare(param))         
	{
		/* Parameter begrenzen */
		n_max = param->msm_max_points;
		if (n_max == 0)       n_max = 1;
		if (n_max > BUF_MAX)  n_max = BUF_MAX;
		dt_min = param->transient_dt_us;      
		if (dt_min == 0)      dt_min = 1;

		t_stress = param->msm_start_time;
		sum_ms   = 0;
		q24      = 0;

		// Referenzmessung vor dem ersten Stress
		if (param->msm_initial_measure)
		{
			t_rec = msm_recovery_ms(param, t_stress);
			if (transient_type)
				q24 = msm_calc_q24((uint64_t)param->msm_meas_delay * 1000u,
				                   msm_stop_us(t_rec), dt_min, n_max);
			aborted = msm_measure(param, &hdr, 0, 0, t_rec, q24, dt_min, n_max, &late, &clipped);
			pending = true;
		}

		/* Hauptschleife: Stress -> (Senden + q24 rechnen) -> Rest warten -> Messen */
		for (k = 1; k <= param->msm_cycles && !aborted; k++)
		{
			stress_on(param);
			t0 = millis();                    /* Stress-Start */


			/* vorherige Messung senden, waehrend der Stress schon laeuft */
			if (pending)
			{
				send_measure_header(&hdr);
				send_measure_buffer(&hdr, buffer);
				pending = false;
			}
			t_rec = msm_recovery_ms(param, t_stress);
			if (transient_type)
				q24 = msm_calc_q24((uint64_t)param->msm_meas_delay * 1000u,
				                   msm_stop_us(t_rec), dt_min, n_max);

			/* Senden/Rechnen dauerte laenger als die Stresszeit -> zu lang gestresst */
			if ((millis() - t0) > t_stress)   
				over++;

			/* Rest der Stresszeit abwarten (abbrechbar) */
			while ((millis() - t0) < t_stress)
			{
				if (abort_requested)
				{
					aborted = true;
					break;
				}
			}
			if (aborted)
				break;

			sum_ms += millis() - t0;
			aborted = msm_measure(param, &hdr, k, sum_ms, t_rec, q24, dt_min, n_max, &late, &clipped);
			pending = true;                  

			
			/* naechste Stresszeit = t_stress * Faktor, gegen Ueberlauf begrenzt */
			t_next = (float)t_stress * (float)param->msm_time_factor + 0.5f;
			if (t_next > 4.0e9f)
				t_next = 4.0e9f;
			t_stress = (uint32_t)t_next;
		}

		AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_A);   
		AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_B);   

		/* letzte Messung senden */
		if (pending)
		{
			send_measure_header(&hdr);
			send_measure_buffer(&hdr, buffer);
		}
		

		/* gesammelte Warnungen ausgeben */
		if (late > 0)                       
		{
			uart_put_string("WARNING: dt_min zu kurz, Punkte zu spaet: ");
			uart_put_u32(late);
			uart_put_string("\r\n");
		}
		if (clipped > 0)
		{
			uart_put_string("WARNING: Recovery > 71 min, gekuerzt in Zyklen: ");
			uart_put_u32(clipped);
			uart_put_string("\r\n");
		}
		if (over > 0)
		{
			uart_put_string("WARNING: Senden laenger als Stress, Zyklen: ");
			uart_put_u32(over);
			uart_put_string("\r\n");
		}
	}

	AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_A);   
	AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_B);
	abort_requested = false;
	LED_MEASURE = 0;
}
