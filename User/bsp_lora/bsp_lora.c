#include "bsp_lora.h"
#include "usart.h"
#include "gpio.h"
#include <string.h>
#include <stdio.h>

// 内部函数：等待模块就绪 (AUX为高电平)
static void LoRa_WaitReady(void) {
    while(HAL_GPIO_ReadPin(LORA_AUX_GPIO_Port, LORA_AUX_Pin) == GPIO_PIN_RESET);
}

/**
 * @brief 初始化LLCC68模块
 */
void LoRa_Init(void)
{
    // 1. 设置模块为透传模式 (MD0=0)
    LoRa_SetMode(LORA_MODE_TRANSPARENT);
    HAL_Delay(100);
    printf("LLCC68 Module Initialized in Transparent Mode.\r\n");
}

/**
 * @brief 设置LLCC68模块工作模式
 */
void LoRa_SetMode(GPIO_PinState mode)
{
    // 通过控制MD0引脚切换模式: LOW=透传, HIGH=AT模式
    HAL_GPIO_WritePin(LORA_MD0_GPIO_Port, LORA_MD0_Pin, mode);
    HAL_Delay(20); // 等待模式切换稳定
}

/**
 * @brief 透传模式发送数据
 */
void LoRa_SendData(uint8_t *data, uint16_t len)
{
    // 1. 确保模块在透传模式
    LoRa_SetMode(LORA_MODE_TRANSPARENT);
    
    // 2. 等待模块就绪
    LoRa_WaitReady();
    
    // 3. 发送数据
    HAL_UART_Transmit(&huart2, data, len, 1000);
}

/**
 * @brief 发送AT指令并等待应答
 */
void LoRa_SendATCommand(char *cmd, char *response, uint16_t timeout)
{
    char rx_buffer[64] = {0};
    uint8_t rx_index = 0;
    uint32_t start_tick = HAL_GetTick();

    // 1. 切换至AT模式
    LoRa_SetMode(LORA_MODE_AT);
    
    // 2. 发送AT指令 (以回车换行结尾)
    HAL_UART_Transmit(&huart2, (uint8_t*)cmd, strlen(cmd), 1000);
    HAL_UART_Transmit(&huart2, (uint8_t*)"\r\n", 2, 1000);
    
    // 3. 等待应答 (简单的超时轮询)
    while(HAL_GetTick() - start_tick < timeout) {
        if(__HAL_UART_GET_FLAG(&huart2, UART_FLAG_RXNE)) {
            char ch = (char)(huart2.Instance->DR & 0xFF);
            if(ch != '\r' && ch != '\n' && rx_index < 63) {
                rx_buffer[rx_index++] = ch;
            }
            // 收到结束符或完整的OK应答，退出等待
            if(strstr(rx_buffer, "OK") != NULL) {
                break;
            }
            start_tick = HAL_GetTick(); // 重置超时
        }
    }
    rx_buffer[rx_index] = '\0';
    
    // 4. 输出应答信息
    if(strlen(rx_buffer) > 0) {
        printf("AT Resp: %s\r\n", rx_buffer);
        if(response != NULL) {
            strcpy(response, rx_buffer);
        }
    }
    
    // 5. 切回透传模式
    LoRa_SetMode(LORA_MODE_TRANSPARENT);
}
