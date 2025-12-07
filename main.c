/*
 * ADC.c
 *
 *  Created on: 24 Nov 2025
 *      Author: rafid
 */

/***
 * adc configured in 3 channels
 * channels CH2, CH3, CH5,
 * let's say we want to put our data from channel 5 into first sequence then
 * assign the binary number 5 (0101) into the first sequence register. (SQ1)
 */

#include "stm32f411xe.h"
#include "ADC.h"

#define ADCEN 	(1U<<8)
#define GPIOAEN (1U<<0)
#define ADC_CH1 (1U<<0)
#define ADC_SEQLEN1 0x00
#define CR2_AD0N (1U<<0)
#define CR2_SWSRT (1U<<30)
#define SR_EOC (1U<<1)
#define CR2_CONT (1U<<1)

void pa1_adc_init(void)
{
	/*Enable clock access to gpioA 1*/
	RCC->AHB1ENR |= GPIOAEN;
	/*Set pa1 as ADC mode*/
	GPIOA->MODER |= (1U << 2);
	GPIOA->MODER |= (1U << 3);

	/***Configure ADC module***/

	/*Enable clock access to ADC module*/
	RCC-> APB1ENR |= ADCEN;
	/*CHANNELING AND SEQUENCING*/
	ADC1->SQR3 = ADC_CH1;
	/*SEQUENCE LENGTH*/
	ADC1->SQR1 = ADC_SEQLEN1;
	/*ENABLE ADC REGISTER*/
	ADC1->CR2 |= CR2_AD0N;
}

void adc_conversion(void)
{
	/*Enable Contineous Conversion*/
	ADC1->CR2 |= CR2_CONT;
	/*Start conversion*/
	ADC1->CR2 |= CR2_SWSRT;
}

uint32_t adc_read(void)
{
	/*Wait for the conversion to complete*/
	while(!(ADC1->SR & SR_EOC)){}

	/*Read  the conversion*/
	return (ADC1->DR);
}
