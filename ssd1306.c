#include "ssd1306.h"
#include "spi.h"
#include <stm32f10x.h>

#define RES_PIN 2U
#define DC_PIN  6U
#define CS_PIN  4U

static const uint8_t digits_5x7[10][5] = {
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
    {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
    {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x06, 0x49, 0x49, 0x29, 0x1E}  // 9
};

static void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms * 8000; i++) {
        __NOP();
    }
}

static void ssd1306_write_cmd(uint8_t cmd) {
    GPIOA->ODR &= ~(1U << CS_PIN);
    GPIOA->ODR &= ~(1U << DC_PIN);
    SPI1_Write(cmd);
    GPIOA->ODR |= (1U << CS_PIN);
}

static void ssd1306_write_data(uint8_t data) {
    GPIOA->ODR &= ~(1U << CS_PIN);
    GPIOA->ODR |= (1U << DC_PIN);
    SPI1_Write(data);
    GPIOA->ODR |= (1U << CS_PIN);
}

void ssd1306_init(void) {
    SPI1_Init();

    GPIOA->ODR &= ~(1U << RES_PIN);
    delay_ms(10);
    GPIOA->ODR |= (1U << RES_PIN);
    delay_ms(10);

    ssd1306_write_cmd(0xAE);
    ssd1306_write_cmd(0xD5);
    ssd1306_write_cmd(0x80);
    ssd1306_write_cmd(0xA8);
    ssd1306_write_cmd(0x3F);
    ssd1306_write_cmd(0xD3);
    ssd1306_write_cmd(0x00);
    ssd1306_write_cmd(0x40);
    ssd1306_write_cmd(0x8D);
    ssd1306_write_cmd(0x14);
    ssd1306_write_cmd(0x20);
    ssd1306_write_cmd(0x00);
    ssd1306_write_cmd(0xA1);
    ssd1306_write_cmd(0xC8);
    ssd1306_write_cmd(0xDA);
    ssd1306_write_cmd(0x12);
    ssd1306_write_cmd(0x81);
    ssd1306_write_cmd(0xCF);
    ssd1306_write_cmd(0xD9);
    ssd1306_write_cmd(0xF1);
    ssd1306_write_cmd(0xDB);
    ssd1306_write_cmd(0x40);
    ssd1306_write_cmd(0xA4);
    ssd1306_write_cmd(0xA6);
    ssd1306_write_cmd(0xAF);
}

void ssd1306_draw_digit(uint8_t digit) {
    if (digit > 9U) {
        digit = 0U;
    }

    ssd1306_write_cmd(0x21);
    ssd1306_write_cmd(0x00);
    ssd1306_write_cmd(0x05);

    ssd1306_write_cmd(0x22);
    ssd1306_write_cmd(0x00);
    ssd1306_write_cmd(0x00);

    for (uint8_t i = 0; i < 5; i++) {
        ssd1306_write_data(digits_5x7[digit][i]);
    }
    ssd1306_write_data(0x00);
}