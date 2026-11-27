#include "timer.h"

void TIM1_Init_1s(void) {
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;
    RCC->APB2RSTR |= RCC_APB2RSTR_TIM1RST;
    RCC->APB2RSTR &= ~RCC_APB2RSTR_TIM1RST;

    // При F_TIM1 = 72 МГц: 72 000 000 / ((7199 + 1) * (9999 + 1)) = 1 Гц
    // но для симуляции в PicSimLab было взято ARR 14999,
    // т.к. при 9999 в симуляторе цифры от 0 до 9 отображаись за 6 секунд
    TIM1->PSC = 7199;
    TIM1->ARR = 14999;

    TIM1->DIER |= TIM_DIER_UIE;

    NVIC_ClearPendingIRQ(TIM1_UP_IRQn);
    NVIC_EnableIRQ(TIM1_UP_IRQn);

    // Запуск таймера
    TIM1->CR1 |= TIM_CR1_CEN;
}