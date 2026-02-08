/**
 ******************************************************************************
 * @file           : main.cpp
 * @author         : Sezgin - Eren
 * 						Akbayin
 * @brief          : Main program body
 ******************************************************************************
 */

#include <stdint.h>
#include <stdio.h>
#include "STM32F4xx_IT.hpp"
#include "STM32F4xx_GPIO.hpp"
#include "STM32F4xx_SPI.hpp"
#include "STM32F4xx_TIMER.hpp"


volatile uint32_t a=10;
volatile Status_TypeDef_e Status = STATUS_OK;
uint8_t* RxData;
uint8_t TxData[1] = {0x75};

SPI Encoder(SPI::SPI2, PB15, PB14, PB13, PB12, SPI::MASTER, SPI::UNIDIRECTION, SPI::LOW, SPI::SECOND_CLOCK, SPI::DIV_256, SPI::MSB);


int main(void)
{
	SysConfig();

	PWM A(TIM1, 10000, PE9, PWM::POLARITY_HIGH, PE8, PWM::POLARITY_HIGH);

	A.setDuty(50);

	A.PWMStart();

	A.PWMNStart();
	/* Loop forever */
	while(1)
	{

		Encoder.TransmitReceiveIT(TxData, RxData, 1,nullptr);

		SysSleep(a);
	}
}
