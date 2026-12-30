#include <stm32f10x.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "NVIC.h"
#include "UART.h"

static volatile char uart_rx_buffer[UART_RX_BUFFER_SIZE];
static volatile uint8_t uart_rx_index = 0;
static volatile bool uart_rx_complete = false;

volatile bool abort_requested = false;

void USART1_IRQHandler()
{
	if (USART1->SR & USART_SR_RXNE)     // RXNE
	{
		char zeichen;

		zeichen = USART1->DR;

		/* ABORT-Erkennung: unabhaengig vom Empfangspuffer, damit sie auch
		   waehrend einer laufenden Messung funktioniert ("ABOR" und "ABORT") */
		{
			static uint8_t abort_match = 0;
			static const char abort_key[] = "ABOR";

			if (zeichen == abort_key[abort_match])
			{
				abort_match++;
				if (abort_match == 4)
				{
					abort_requested = true;
					abort_match = 0;
				}
			}
			else
			{
				abort_match = (zeichen == 'A') ? 1 : 0;
			}
		}

		if (!uart_rx_complete)
		{
			if (zeichen == '\n' || zeichen == '\r')
			{
				uart_rx_buffer[uart_rx_index] = '\0';
				uart_rx_index = 0;

				uart_rx_complete = true;
			}
			else
			{
				if (uart_rx_index < UART_RX_BUFFER_SIZE - 1)
				{
					uart_rx_buffer[uart_rx_index] = zeichen;
					uart_rx_index++;
				}
				else
				{
					// Buffer voll -> String abschließen
					uart_rx_buffer[UART_RX_BUFFER_SIZE - 1] = '\0';

					uart_rx_index = 0;

					uart_rx_complete = true;
				}
			}
		}
	}
}

void uart1_Tx_Interupt(bool setting)
{
	setting
		? (USART1->CR1 |= USART_CR1_RXNEIE)
		: (USART1->CR1 &= ~USART_CR1_RXNEIE);
}

void uart1_tx_dma_init()
{
	RCC->AHBENR |= RCC_AHBENR_DMA1EN; // dma1 mit clock versorgen
	DMA1_Channel4->CCR = 0; //chanal deaktivieren
	DMA1_Channel4->CPAR = (uint32_t)&USART1->DR;
	DMA1_Channel4->CCR = DMA_CCR4_DIR | DMA_CCR4_MINC | DMA_CCR4_PL_0; //speicher -> uart, speicher increment, priorität mittel 	
	USART1->CR3 |= USART_CR3_DMAT; //aktivert das uart dma fordert
}

bool uart1_tx_dma_busy(void)
{
	/* laeuft, solange der Kanal an ist und noch Bytes uebrig sind */
	return ((DMA1_Channel4->CCR & DMA_CCR4_EN) != 0u) && (DMA1_Channel4->CNDTR != 0u);
}

void uart1_tx_dma_start(const uint8_t* buffer, uint16_t length)
{
	DMA1_Channel4->CCR &= ~DMA_CCR4_EN;
	DMA1->IFCR = DMA_IFCR_CGIF4;                          /* Flags Kanal 4 loeschen */
	DMA1_Channel4->CMAR  = (uint32_t)buffer;
	DMA1_Channel4->CNDTR = length;
	DMA1_Channel4->CCR  |= DMA_CCR4_EN;   
}

void uart1_tx_dma_wait()
{
	while (uart1_tx_dma_busy());
	while ((USART1->SR & USART_SR_TC) == 0u);
}

void set_up_uart1()
{
	RCC->APB2ENR |= 0x4; //GPIOA mit einem Takt versorgen
  
  GPIOA->CRH &= 0xFFFFFF0F;     // reset  PA.9 configuration-bits 
  GPIOA->CRH |= 0xB0;           //Tx (PA9) - alt. out push-pull

  GPIOA->CRH &= 0xFFFFF0FF;     //reset PA.10 configuration-bits 
  GPIOA->CRH |= 0x400;          //Rx (PA10) - floating
	
  RCC->APB2ENR |= 0x4000;       //USART1 mit einem Takt versrogen

	USART1->CR1 &= ~0x1000;       // M: Word length:0 --> Start bit, 8 Data bits, n Stop bit
	USART1->CR1 &= ~0x0400;       // PCE (Parity control enable):0 --> No Parity
	
	USART1->CR2 &= ~0x3000;       // STOP:00 --> 1 Stop bit
	
  //USART1->BRR = 0x341;        // set Baudrate to 9600 Baud (SysClk 72Mhz)

	USART1->BRR = 0x0341; // baud 9600
	
	NVIC_init(USART1_IRQn, 2); //NVIC INT priorität 2
	
  USART1->CR1 |= 0x0C;          // enable  Receiver and Transmitter
	
  USART1->CR1 |= 0x2000;        // Set USART Enable Bit
}

void uart1_Rx_Interupt(bool setting)
{
	setting
		? (USART1->CR1 |= USART_CR1_RXNEIE)
		: (USART1->CR1 &= ~USART_CR1_RXNEIE);
}

void uart_put_char(char zeichen)	
{
	while (!(USART1->SR & 0x80)); //warten, bis die letzten Daten gesendet wurden
	USART1->DR = zeichen;				//Daten in Senderegister schreiben
}

void uart_put_string(char *string)
{
  while (*string)  {
    uart_put_char (*string++);
  }
}

void uart1_set_baud(uint32_t baud)
{
	uint32_t usartdiv;

	usartdiv = (SystemCoreClock + (baud / 2)) / baud;

	USART1->BRR = usartdiv;
}

bool uart_string_received(void)
{
    return uart_rx_complete;
}

void uart_put_u32(uint32_t v)
{
	char buf[10];
	int i = 0;

	if (v == 0)
	{
		uart_put_char('0');
		return;
	}
	while (v > 0)
	{
		buf[i++] = (char)('0' + (v % 10));
		v /= 10;
	}
	while (i > 0)
	{
		uart_put_char(buf[--i]);
	}
}

/* ============================================================
   String holen
   ============================================================ */

char* uart_get_string(void)
{
    if (uart_rx_complete)
    {
        uart_rx_complete = false;

        return (char*)uart_rx_buffer;
    }

    return NULL;
}