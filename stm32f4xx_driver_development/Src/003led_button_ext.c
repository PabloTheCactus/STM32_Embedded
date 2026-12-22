/*
 * 003led_button_ext.c
 *
 *  Created on: Dec 20, 2026
 *      Author: maksy
 */



#include "stm32f407xx.h"

#define HIGH 1
#define BTN_PRESSED 1


void delay(void)
{
	for(uint32_t i = 0; i < 500000; i++);
}


void EXTI0_IRQHandler(void)//button interrupt handling
{
	GPIO_IRQHandling(12);//calls driver macro
}



int main(void)
{

	GPIO_Handle_t GpioLed;
	GPIO_Handle_t UserButton;

	GPIO_PeriClockControl(GPIOB, ENABLE);
	UserButton.pGPIOx = GPIOB;
	UserButton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	UserButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	UserButton.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	UserButton.GPIO_PinConfig.GPIO_PinOPType = GPIO_PIN_PU;//для того щоб не підключати зовнішній резистор на бредборді

	GPIO_Init(&UserButton);


	GPIO_PeriClockControl(GPIOD, ENABLE);
	GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


	GPIO_Init(&GpioLed);


	while(1){
		while(GPIO_ReadFromInputPin(GPIOB, GPIO_PIN_NO_12) == BTN_PRESSED)
		{
			delay();
			GPIO_ToggleOutputPin(GPIOD, GPIO_PIN_NO_14);
			break;
		}
	}
	return 0;
}
