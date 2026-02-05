/*
 * UART.c
 *
 * Created: 8/25/2024 6:01:45 PM
 *  Author: Soham
 */

#include "UART.h"

/**	UART0 Initalization**/

void Init_UART0()
{
	sei();
	UCSR0B |= (1<<RXEN0) | (1<<TXEN0) | (1<<RXCIE0);		// Receive and Transmit enable, Transmit interrupt enable
	UCSR0C |= (1<<UCSZ01) | (1<<UCSZ00);								//8 Bit mode
	UBRR0H = 0X00;
	UBRR0L = 0X67;
	return;
}

void Init_UART0_INT()
{
	sei();
	UCSR0B |= (1<<RXEN0) | (1<<TXEN0) | (1<<TXCIE0) | (1<<RXCIE0);		// Receive and Transmit enable, Transmit interrupt enable
	UCSR0C |= (1<<UCSZ01) | (1<<UCSZ00);								//8 Bit mode
	UBRR0H = 0X00;
	UBRR0L = 0X67;
	return;
}

/**	UART0 Transmit and Receive fnction **/

void UART0Transmit(uint8_t *Data, uint8_t Length)
{
	UCSR0B &= ~(1<<TXCIE1);
	while (Length--)
	{
		while(!(UCSR0A&(1<<UDRE0))){;}
		UDR0 = *Data;
		Data++;
		while(!(UCSR0A&(1<<TXC0))){;}
		UCSR0A |= (1<<TXC0);
	}
	return;
}

void UART0TransmitInt(uint8_t* Data, uint8_t Length)
{
	sei();
	TransmitBuff = Data;
	TransmitLength = Length;
	UDR0= *TransmitBuff++;
	return;
}

/**	UART0 Transmit and Receive ISR **/

ISR(USART0_TX_vect)
{
	if (isLoopBack)
	{
		//do nothing or resend data only if comm fail
	}else{
		if (--TransmitLength)
		{
			UDR0 = *TransmitBuff++;
		}else{
			
		}
	}
	return;
}
ISR(USART0_RX_vect)
{
	if (isLoopBack)
	{
		LoopBackData = UDR0;
		if (ReceiveLenght==256)
		{
			ReceiveLenght=0;
		}else{
			ReceiveBuff[ReceiveLenght] = LoopBackData;		//To store enter in receive buffer
			if ((LoopBackData == 0X0A) || (LoopBackData == 0X0D))
			{
				isResComplete = 1;
			}
			ReceiveLenght++;
		}														
		UDR0 = LoopBackData;
	}else{
		ReceiveBuff[ReceiveLenght] = UDR0;
		if ((ReceiveBuff[ReceiveLenght] == 0X0A) || (ReceiveBuff[ReceiveLenght] == 0X0D))// || (ReceiveBuff[ReceiveLenght] == '\r') || (ReceiveBuff[ReceiveLenght] == '\n'))
		{
			isResComplete = 1;
		}
		ReceiveLenght ++;
	}
}

/**	UART1 Initalization**/

void Init_UART1()
{
	sei();
	UCSR1B |= (1<<RXEN1) | (1<<TXEN1) | (1<<RXCIE1);					// Receive and Transmit enable, Receive interrupt enable
	UCSR1C |= (1<<UCSZ11) | (1<<UCSZ10);								//8 Bit mode
	UBRR1H = 0X00;
	UBRR1L = 0X67;
	return;
}

void Init_UART1_INT()
{
	sei();
	UCSR1B |= (1<<RXEN1) | (1<<TXEN1) | (1<<TXCIE1) | (1<<RXCIE1);		// Receive and Transmit enable, Transmit and Receive interrupt enable
	UCSR1C |= (1<<UCSZ11) | (1<<UCSZ10);								//8 Bit mode
	UBRR1H = 0X00;
	UBRR1L = 0X67;
	return;
}

/**	UART1 Transmit and Receive fnction **/

void UART1Transmit(uint8_t *Data, uint8_t Length)
{
	UCSR1B &= ~(1<<TXCIE1);
	while (Length--)
	{
		while(!(UCSR1A&(1<<UDRE1))){;}
		UDR1 = *Data;
		Data++;
		while(!(UCSR1A&(1<<TXC1))){;}
		UCSR1A |= (1<<TXC1);
	}
	return;
}

void UART1TransmitInt(uint8_t* Data, uint8_t Length)
{
	sei();
	TransmitBuff = Data;
	TransmitLength = Length;
	UDR1= *TransmitBuff++;
	return;
}

/**	UART1 ISR **/

ISR(USART1_RX_vect)
{
	if (isLoopBack){
		LoopBackData = UDR1;
		if (ReceiveLenght==256){
			ReceiveLenght=0;
		}else{
			ReceiveBuff[ReceiveLenght] = LoopBackData;		//To store enter in receive buffer
			if ((LoopBackData == 0X0A) || (LoopBackData == 0X0D)){
				isResComplete = 1;
		}
			ReceiveLenght++;
		}
		UDR1 = LoopBackData;
	}else{
		ReceiveBuff[ReceiveLenght] = UDR1;
		if ((ReceiveBuff[ReceiveLenght] == 0X0A) || (ReceiveBuff[ReceiveLenght] == 0X0D))// || (ReceiveBuff[ReceiveLenght] == '\r') || (ReceiveBuff[ReceiveLenght] == '\n'))
		{		
			isResComplete = 1;
		}
		ReceiveLenght ++;
	}
}
