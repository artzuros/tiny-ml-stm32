#ifndef BOARD_SETUP_H
#define BOARD_SETUP_H

#include <stdarg.h>   // For variable argument functions
#include <string.h>   // For string operations
#include <stdio.h>    // For standard I/O functions
#include <stm32f4xx_hal.h> // STM32 HAL library

// ----------------- LED Configuration -----------------
#define LED_PIN         GPIO_PIN_5
#define LED_PORT        GPIOA
#define PWM_TIMER       TIM2
#define PWM_CHANNEL     TIM_CHANNEL_1

// ----------------- UART Configuration -----------------
#define UART_TX_PIN     GPIO_PIN_2
#define UART_RX_PIN     GPIO_PIN_3
#define UART_PORT       GPIOA
#define UART_INSTANCE   USART2
#define UART_BAUDRATE   115200
#define PRINT_BUFFER_SIZE 128 // UART printf buffer size

// ----------------- Function Prototypes -----------------
void init_GPIO_pins(void);             // Initialize GPIO pins for LED and UART
void init_UART2(void);                 // Initialize UART2 peripheral
void init_TIM2(void);                  // Initialize TIM2 for PWM
void analogWrite(uint8_t duty_cycle);  // Set LED brightness (0–100%)
void UART_printf(const char* format, ...); // printf-style UART output

#endif // BOARD_SETUP_H