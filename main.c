/*
 * My_Terminal.c
 *
 * Created: 9/18/2024 10:36:28 PM
 * Author : Soham
 */ 

#include <avr/io.h>

#include "UART.h"

uint8_t My_str[30] = {"PatelSoham \r Jitendrabhai 13 \0"};

uint32_t cnt;
const char help[5] = "help\0"; 
const char invalid_CMD[16] = "Invalid CMD ! \0";
const char user[8] = "Soham: >";
bool is_helpok = false;

int main(void)
{
	Init_UART1();
	EnLoopBackMode;
	UART1Transmit(&user[0], 8);
	
    while (1)
    {
		if (isResComplete)
		{
			UART1Transmit(&ReceiveBuff[0], ReceiveLenght);
			ReceiveLenght = 0;
			isResComplete = false;
			UART1Transmit(&user[0], 8);
		}
    }
}

