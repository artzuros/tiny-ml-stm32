#include "board_setup.h"

// ----------------- Global handles -----------------
UART_HandleTypeDef huart2;
TIM_HandleTypeDef htim2;

// UART printf buffer
char uart_print_buffer[PRINT_BUFFER_SIZE];

// ----------------- SysTick Handler -----------------
extern "C" void SysTick_Handler(void) {
    HAL_IncTick();
}

// ----------------- GPIO Initialization -----------------
void init_GPIO_pins(void) {
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // Configure LED pin (PWM output)
    GPIO_InitStruct.Pin       = LED_PIN;
    GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull      = GPIO_NOPULL;
    GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(LED_PORT, &GPIO_InitStruct);

    // Configure UART TX/RX pins
    GPIO_InitStruct.Pin       = UART_TX_PIN | UART_RX_PIN;
    GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull      = GPIO_NOPULL;
    GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(UART_PORT, &GPIO_InitStruct);
}

// ----------------- UART Initialization -----------------
void init_UART2(void) {
    __HAL_RCC_USART2_CLK_ENABLE();

    huart2.Instance          = UART_INSTANCE;
    huart2.Init.BaudRate     = UART_BAUDRATE;
    huart2.Init.WordLength   = UART_WORDLENGTH_8B;
    huart2.Init.StopBits     = UART_STOPBITS_1;
    huart2.Init.Parity       = UART_PARITY_NONE;
    huart2.Init.Mode         = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;

    HAL_UART_Init(&huart2);
}

// ----------------- PWM Timer Initialization -----------------
void init_TIM2(void) {
    __HAL_RCC_TIM2_CLK_ENABLE();

    htim2.Instance = PWM_TIMER;
    htim2.Init.Prescaler     = 79;    // Adjust depending on clock
    htim2.Init.CounterMode   = TIM_COUNTERMODE_UP;
    htim2.Init.Period        = 999;   // 1000 steps (0-999)
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    HAL_TIM_PWM_Init(&htim2);

    TIM_OC_InitTypeDef sConfigOC = {0};
    sConfigOC.OCMode     = TIM_OCMODE_PWM1;
    sConfigOC.Pulse      = htim2.Init.Period / 2; // 50% duty
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;

    HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, PWM_CHANNEL);
    HAL_TIM_PWM_Start(&htim2, PWM_CHANNEL);
}

// ----------------- Set LED brightness -----------------
void analogWrite(uint8_t duty_cycle) {
    if (duty_cycle > 100) duty_cycle = 100;
    uint32_t pulse = (htim2.Init.Period * duty_cycle) / 100;
    __HAL_TIM_SET_COMPARE(&htim2, PWM_CHANNEL, pulse);
}

// ----------------- UART printf -----------------
void UART_printf(const char* format, ...) {
    va_list args_list;
    va_start(args_list, format);
    vsnprintf(uart_print_buffer, PRINT_BUFFER_SIZE, format, args_list);
    va_end(args_list);

    HAL_UART_Transmit(&huart2, (uint8_t*)uart_print_buffer, strlen(uart_print_buffer), HAL_MAX_DELAY);
}