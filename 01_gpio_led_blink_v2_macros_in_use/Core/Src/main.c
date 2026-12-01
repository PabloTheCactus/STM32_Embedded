#include "stm32f407xx.h"//device peripheral access layer header file


void Clock_Set_HSE(){
	RCC->CR |= 16;
	while (!((RCC->CR) & ~(1UL<<17)));
}

void LED_Orange_High_State(){
	RCC->AHB1ENR & ~(1UL << 3);
	RCC->AHB1ENR |= (1UL << 3);
	GPIOD->MODER & ~(3UL << 26);
	GPIOD->MODER |= (1UL << 26);
	GPIOD->ODR &= ~(1UL << 13);
	GPIOD->ODR |= (1UL << 13);
	return;
}
void LED_Orange_Low_State(){
	RCC->AHB1ENR & ~(1UL << 3);
	return;
}

int main(void){

	Clock_Set_HSE();
	while(1){
		LED_Orange_High_State();
	}
}
