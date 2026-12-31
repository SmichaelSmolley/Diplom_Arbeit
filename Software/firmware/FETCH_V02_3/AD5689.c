#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "TIMER.h"
#include "AD5689.h"
#include "SPI.h"
#include "PINs.h"

#define DAC_V_MAX   2.5f    /* DAC-Bereich bei DAC_GAIN = 0 */
#define GATE_V_MAX  5.0f    /* Gate-Spannung bei V_DAC = 0 V */
#define GATE_GAIN   2.0f    /* Betrag der Verstaerkung der Gate-Stufe */

bool AD5689_DAC_OUTPUT_GAIN = 0;

void AD5689_init()
{
	/* Nach dem Reset steht der DAC auf 0 V -> Gate = 5 V (invertierende Stufe).
	   Deshalb nur kurz warten und das Gate gleich danach auf 0 V setzen. */
	DAC_NRESET = 0;
	wait_ms(1);
	DAC_NRESET = 1;
	wait_ms(1);
	
	DAC_GAIN = 0;
	
	AD5689_send_command(AD5689_CMD_POWER_DOWN, AD5689_ADDR_DAC_AB, 0xFF3C);
	
	AD5689_set_Voltage(0.0f, AD5689_ADDR_DAC_AB);   /* Gate und Drain 0 V */
	
}

void AD5689_send_command(AD5689_cmd command,
                         AD5689_addr address,
                         uint16_t data)
{
		spi1_mode(SPI_DEV_DAC);
    DAC_SPI_NCS = 0;

    spi1_transfer8((uint8_t)((command << 4) | address));
    spi1_transfer8((uint8_t)(data >> 8));
    spi1_transfer8((uint8_t)data);

    DAC_SPI_NCS = 1;
}

/* Spannung am DUT einstellen [V], nicht die am DAC-Pin:
   Gate  (Kanal B): OPV-Stufe invertiert, V_G = 5 V - 2 * V_DAC
                    (V_DAC 0 V -> 5 V, 2,5 V -> 0 V), also V_DAC = (5 V - V_G) / 2
   Drain (Kanal A): V_D = V_DAC
   beide (AB):      beide nacheinander, jeder mit seiner Umrechnung */
void AD5689_set_Voltage(float Volt, AD5689_addr address)
{
	float v_dac;

	if (address == AD5689_ADDR_DAC_AB)
	{
		AD5689_set_Voltage(Volt, AD5689_GATE);
		AD5689_set_Voltage(Volt, AD5689_DRAIN);
		return;
	}

	v_dac = (address == AD5689_GATE) ? (GATE_V_MAX - Volt) / GATE_GAIN : Volt;

	if (v_dac < 0.0f)
		v_dac = 0.0f;
	if (v_dac > DAC_V_MAX)
		v_dac = DAC_V_MAX;

	AD5689_send_command(AD5689_CMD_WRITE_DAC, address,
	                    (uint16_t)((v_dac / DAC_V_MAX) * 65535.0f + 0.5f));
}
