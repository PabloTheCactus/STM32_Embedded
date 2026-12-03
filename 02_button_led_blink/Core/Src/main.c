#include "stm32f407xx.h"



void Clock_Set_HSE(){
	RCC->CR |= (1UL << 16);//activating HSE
	while(!((RCC->CR) & (1UL << 17)));//polling
	RCC->CFGR &= ~(3UL << 0); // reseting SW[1:0]
	RCC->CFGR |=  (1UL << 0); // setting HSE as SYSCLK
	while ((RCC->CFGR & (3UL << 2)) != (1UL << 2)); // waiting for SWS == 01
	RCC->CR &= ~(1UL << 0);//setting HSI low
}

void Button_Activate(){
	RCC->AHB1ENR |= (1UL << 0);//activating GPIOA
	GPIOA->MODER &= ~(3UL << 0);//Clearing the bits while also setting them to 0
}

int Button_led_blink(int k){
	if(k == 0){
	RCC->AHB1ENR |= (1UL << 3);//activating GPIOD
	GPIOD->MODER &= ~(3UL << 26);//Clearing the bits
	GPIOD->MODER |= (1UL << 26);//setting output mode for pin 26
	}
	while(!((GPIOA->IDR) & (1UL << 0)));//waiting for a button press
	GPIOD->ODR |= (1UL << 13);//turning orange diode on
	while(!((GPIOA->IDR) & (1UL << 0)));//waiting for a button press
	GPIOD->ODR &= ~(1UL << 13);//turning orange diode off
}


int main(void){
	int k = 0;

	Clock_Set_HSE();
	Button_Activate();
	while(1){
		Button_led_blink(k);
		if (k == 0)k++;
	}
}
