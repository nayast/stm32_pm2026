#include <stdint.h>
#include <stm32f10x.h>
#include "ssd1306.h"
#include "timer.h"

static volatile uint8_t current_digit = 0U;
static volatile uint8_t need_redraw = 0U;

void TIM1_UP_IRQHandler(void) {
    if (TIM1->SR & TIM_SR_UIF) {
        TIM1->SR &= ~TIM_SR_UIF;
        current_digit = (current_digit + 1U) % 10U;
        need_redraw = 1U;
    }
}

int __attribute__((noreturn)) main(void) {
    ssd1306_init();
    ssd1306_draw_digit(current_digit);
    TIM1_Init_1s();

    while (1) {
        if (need_redraw) {
            need_redraw = 0U;
            ssd1306_draw_digit(current_digit);
        }
        __NOP();
    }
}