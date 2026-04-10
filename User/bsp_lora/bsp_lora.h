#ifndef __BSP_LORA_H
#define __BSP_LORA_H

#include "main.h"

/* LLCC68模块工作模式宏定义 */
#define LORA_MODE_TRANSPARENT  GPIO_PIN_RESET // 透传模式 MD0=0
#define LORA_MODE_AT           GPIO_PIN_SET   // AT配置模式 MD0=1

/* 函数声明 */
void LoRa_Init(void);
void LoRa_SetMode(GPIO_PinState mode);
void LoRa_SendData(uint8_t *data, uint16_t len);
void LoRa_SendATCommand(char *cmd, char *response, uint16_t timeout);

#endif
