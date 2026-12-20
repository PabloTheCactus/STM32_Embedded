/*
 * 002led_button_toggle.c
 *
 *  Created on: Dec 18, 2026
 *      Author: maksy
 */


#include "stm32f407xx.h"

void delay(void)
{
	for(uint32_t i = 0; i < 500000; i++);
}
int main(void)
{

	GPIO_Handle_t GpioLed;
	GPIO_Handle_t UserButton;

	GPIO_PeriClockControl(GPIOA, ENABLE);
	UserButton.pGPIOx = GPIOA;
	UserButton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	UserButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;


	GPIO_PeriClockControl(GPIOD, ENABLE);
	GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


	GPIO_Init(&GpioLed);


	while(1){
		while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) == 1)
		{
			delay();
			GPIO_ToggleOutputPin(GPIOD, GPIO_PIN_NO_14);
			break;
		}
	}
	return 0;
}
