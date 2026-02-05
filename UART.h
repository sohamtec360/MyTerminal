/*
 * UART.h
 *
 * Created: 8/25/2024 6:02:10 PM
 *  Author: Soham
 */ 


#ifndef UART_H_
#define UART_H_

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdbool.h>

#define EnLoopBackMode			(isLoopBack=1)
#define DisLoopBackMode			(isLoopBack=0)

uint16_t Delay;
uint8_t *TransmitBuff,TransmitLength;
volatile uint8_t ReceiveBuff[255], ReceiveLenght;

//*****// LoopBack Mode //*****//
//This mode is used to transmit the received data back to transmitter
bool isLoopBack;
uint8_t LoopBackData;
volatile bool isResComplete;

void Init_UART0();
void Init_UART0_INT();
void UART0Transmit(uint8_t*, uint8_t);
void UART0TransmitInt(uint8_t*, uint8_t);


void Init_UART1();
void Init_UART1_INT();
void UART1Transmit(uint8_t*, uint8_t);
void UART1TransmitInt(uint8_t*, uint8_t);

#endif /* UART_H_ */