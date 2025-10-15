#include "stm32f10x.h"
#define DELAY 50

void system_init(void);
void GPIO_config(void);
void delay_ms(int ms);
void LEDs_Off(void);
void LED_On(uint8_t led_num);

int main(void)
{
    system_init();
    LEDs_Off();

    while (1)
    {

        if ((GPIOA->IDR & (1<<0)) != 0) LED_On(1);
        else if ((GPIOA->IDR & (1<<1)) != 0) LED_On(2);
        else if ((GPIOA->IDR & (1<<2)) != 0) LED_On(3);
    }
}

void system_init(void)
{
    RCC->APB2ENR |= 0xFC;
    GPIO_config();
}

void GPIO_config(void)
{
    //PA0, PA1, PA2
    GPIOA->CRL |= 0x44444444;


    //PB3, PB4, PB5
    GPIOB->CRL |= 0x33333333;
}

void LEDs_Off(void)
{
    GPIOB->BRR = (1<<3) | (1<<4) | (1<<5);
}

void LED_On(uint8_t led_num)
{
    LEDs_Off();
    switch(led_num)
    {
        case 1: GPIOB->BSRR = (1<<3); break;
        case 2: GPIOB->BSRR = (1<<4); break;
        case 3: GPIOB->BSRR = (1<<5); break;
        default: break;
    }
}
