
/*
 * Vaccine Fridge.c
 *
 * Created: 10/5/2026 9:50:13 AM
 * Author : Muhammed.Waleed
 */ 

#include <avr/io.h>
#include "util/delay.h"

#include "uart.h"
#include "spi.h"
#include "i2c.h"

#include "hal_eeprom.h"
#include "hal_lcd.h"
#include "hal_temp.h"

#define GoodState 0
#define BadState 1
#define NearLimit 2

#define PortLeds PORTD	
#define redled 2
#define yellowled 3
#define greenled 4
#define Buzz 5

int GetState(int temp);
void UseState(int temp);
void PrintTemp(int temp);
void EEpromInit();
void AddEvent(int temp );
void UartSendSlave(int temp);

int main(void)
{
	SET_BIT(DDRD,redled);
	SET_BIT(DDRD,yellowled);
	SET_BIT(DDRD,greenled);
	SET_BIT(DDRD,Buzz);
	
	int temp = 0;
	uart_init(9600);
	spi_init();
	i2c_init();
	lcd_init();
	EEpromInit();
	
    /* Replace with your application code */
    while (1) 
    {
		temp_read_x10(&temp);
		UseState(temp);
		PrintTemp(temp);
		AddEvent(temp);
		UartSendSlave(temp);
		
		_delay_ms(10000);		
    }
}

int GetState(int temp)
{
	if (temp > 2 || temp < 8)
	{
		return GoodState;
	}
	
	if (temp < 2 || temp > 8)
	{
		return BadState;
	}
	
	if(temp == 8 || temp == 2)
	{
		return NearLimit;	
	}
	
}

void UseState(int temp)
{
	
	switch (GetState(temp))
	{
		case GoodState:
		SET_BIT(PORTD,greenled);
		CLR_BIT(PORTD,yellowled);
		CLR_BIT(PORTD,greenled);
		CLR_BIT(PORTD,Buzz);		
		break;
		case NearLimit:
		CLR_BIT(PORTD,greenled);
		SET_BIT(PORTD,yellowled);
		CLR_BIT(PORTD,greenled);
		CLR_BIT(PORTD,Buzz)	;	
		break;
		case BadState:
		CLR_BIT(PORTD,greenled);
		CLR_BIT(PORTD,yellowled);
		SET_BIT(PORTD,greenled);
		SET_BIT(PORTD,Buzz)	;	
		break;
		
	}
	
}

void PrintTemp(int temp)
{
	lcd_clear();
	lcd_set_cursor(0,0);
	lcd_print('T');
	_delay_ms(10);
	lcd_set_cursor(0 , 2);
	lcd_print_2d(temp);
	_delay_ms(10);
}

void EEpromInit()
{
	
	eeprom_write_byte(0,0);
	
}


void AddEvent(int temp )
{
	int Addr;
	char string[8];
	eeprom_read_byte(0,&Addr);
		switch (GetState(temp))
		{
			case GoodState:
			string = "Good";
			eeprom_write_byte(Addr + 1 , temp);
			eeprom_write_block(Addr + 2 , &string , 8);
			break;
			case NearLimit:
			string = "Limit";
			eeprom_write_byte(Addr + 1 , temp);
			eeprom_write_block(Addr + 2 , &string , 8);
			break;
			case BadState:
			string = "Bad";
			eeprom_write_byte(Addr + 1 , temp);
			eeprom_write_block(Addr + 2 , &string , 8);
			break;
		}
	
	eeprom_write_byte(0,Addr+10);
	
}

void UartSendSlave(int temp)
{
	
		switch (GetState(temp))
		{
			case GoodState:
			uart_print_number(temp);
			uart_puts("Good");
			
			break;
			case NearLimit:
			uart_print_number(temp);
			uart_puts("Near");
			
			break;
			case BadState:
			uart_print_number(temp);
			uart_puts("Bad");
			
			break;
		}
	
}
