#include <stdint.h>
#include <stm32f10x.h>
#include "uart.h"

#define RX_BUF_SIZE 64U

static int parse_int(const char **p, int32_t *out_val) {
    const char *s = *p;
    int32_t sign = 1;
    int32_t val = 0;
    int has_digits = 0;

    while (*s == ' ' || *s == '\t') {
        s++;
    }

    if (*s == '-') {
        sign = -1;
        s++;
    } else if (*s == '+') {
        s++;
    }

    while (*s >= '0' && *s <= '9') {
        has_digits = 1;
        val = val * 10 + (*s - '0');
        s++;
    }

    if (!has_digits) {
        return 0;
    }

    *out_val = val * sign;
    *p = s;
    return 1;
}

static void process_expression(const char *line) {
    const char *p = line;
    int32_t a = 0;
    int32_t b = 0;
    char op = 0;

    if (!parse_int(&p, &a)) {
        UART_WriteString("Error: invalid first operand\r\n");
        return;
    }

    while (*p == ' ' || *p == '\t') {
        p++;
    }

    if (*p == '+' || *p == '-' || *p == '*' || *p == '/') {
        op = *p;
        p++;
    } else {
        UART_WriteString("Error: expected operator (+, -, *, /)\r\n");
        return;
    }

    if (!parse_int(&p, &b)) {
        UART_WriteString("Error: invalid second operand\r\n");
        return;
    }

    while (*p == ' ' || *p == '\t') {
        p++;
    }
    if (*p != '\0') {
        UART_WriteString("Error: unexpected trailing characters\r\n");
        return;
    }

    if (op == '+') {
        UART_WriteString(" = ");
        UART_WriteInt(a + b);
        UART_WriteString("\r\n");
    } else if (op == '-') {
        UART_WriteString(" = ");
        UART_WriteInt(a - b);
        UART_WriteString("\r\n");
    } else if (op == '*') {
        UART_WriteString(" = ");
        UART_WriteInt(a * b);
        UART_WriteString("\r\n");
    } else if (op == '/') {
        if (b == 0) {
            UART_WriteString("Error: division by zero\r\n");
        } else {
            UART_WriteString(" = ");
            UART_WriteInt(a / b);
            UART_WriteString("\r\n");
        }
    }
}

int __attribute__((noreturn)) main(void) {
    char line[RX_BUF_SIZE];
    uint32_t idx = 0U;

    UART_Init();
    UART_WriteString("Calculator ready (e.g. 12 + 34):\r\n");

    while (1) {
        uint8_t ch = UART_Read();

        UART_Write(ch);

        if (ch == '\r' || ch == '\n') {
            if (idx > 0U) {
                UART_WriteString("\r\n");
                line[idx] = '\0';
                process_expression(line);
                idx = 0U;
            }
        } else if (ch == '\b' || ch == 127U) {
            if (idx > 0U) {
                idx--;
            }
        } else {
            if (idx < (RX_BUF_SIZE - 1U)) {
                line[idx++] = (char)ch;
            } else {
                idx = 0U;
                UART_WriteString("\r\nError: input too long\r\n");
            }
        }
    }
}