#include "uart.h"

void UART_Init(void) {
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN | RCC_APB2ENR_IOPAEN;

    GPIOA->CRH &= ~((0xFU << (4U * 1U)) | (0xFU << (4U * 2U)));

    GPIOA->CRH |= (0x9U << (4U * 1U));

    GPIOA->CRH |= (0x8U << (4U * 2U));
    GPIOA->ODR |= (1U << 10U);

    
    USART1->BRR = (468U << 4) | 12U;

    
    USART1->CR1 = 0U;
    USART1->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void UART_Write(uint8_t data) {
    while ((USART1->SR & USART_SR_TXE) == 0U) {
        
    }
    USART1->DR = data;
}

void UART_WriteInt(int32_t val) {
    char buf[12];
    uint32_t uval;
    int i = 0;

    if (val < 0) {
        UART_Write('-');
        uval = (uint32_t)(-(val + 1)) + 1U;
    } else {
        uval = (uint32_t)val;
    }

    if (uval == 0U) {
        UART_Write('0');
        return;
    }

    while (uval > 0U) {
        buf[i++] = (char)('0' + (uval % 10U));
        uval /= 10U;
    }

    while (i > 0) {
        UART_Write((uint8_t)buf[--i]);
    }
}

uint8_t UART_Read(void) {
    while (1) {
        uint32_t sr = USART1->SR;

        if ((sr & USART_SR_ORE) != 0U) {
            (void)USART1->DR;
            continue;
        }

        if ((sr & USART_SR_RXNE) != 0U) {
            return (uint8_t)(USART1->DR & 0xFFU);
        }
    }
}

void UART_WriteString(const char *str) {
    while (*str != '\0') {
        UART_Write((uint8_t)(*str));
        str++;
    }
}