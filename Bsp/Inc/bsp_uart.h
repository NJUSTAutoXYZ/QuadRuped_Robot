#ifndef __BSP_UART_H__
#define __BSP_UART_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include "stm32f1xx_hal.h"
#include "usart.h"
#include "stdbool.h"

    // 定义UART接收回调函数类型
    typedef void (*BspUart_InstRxCallback)(UART_HandleTypeDef *huart, uint8_t *rx_data, uint16_t rx_size);

    // 定义BSP_UART工作类型
    typedef enum
    {
        BspUart_Type_Normal, // 普通模式
        BspUart_Type_IT,     // 中断模式
        BspUart_Type_DMA,    // DMA模式
    } BspUart_Type;

    // 定义BSP_UART实例
    typedef struct
    {
        UART_HandleTypeDef *huart;          // UART句柄
        BspUart_Type rx_type;               // 接收模式
        BspUart_Type tx_type;               // 发送模式
        BspUart_InstRxCallback rx_callback; // 接收回调函数

        uint8_t rx_buf[128]; // 接收缓冲区
        uint8_t rx_byte;     // 单次接收的字节，IT模式下始终为1
        uint16_t rx_setlen;  // 期望接收的数据长度
        uint16_t rx_len;     // 实际接收的数据长度
    } BspUart_Instance;

    /// @brief 注册BSP_UART实例
    void BspUart_InstRegister(BspUart_Instance *inst, UART_HandleTypeDef *huart, BspUart_Type rx_type, BspUart_Type tx_type, uint16_t rx_setlen, BspUart_InstRxCallback rx_callback);

    /// @brief 通过BSP_UART实例发送数据
    void BspUart_Transmit(BspUart_Instance *inst, uint8_t *tx_data, uint16_t tx_len);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_UART_H__ */
