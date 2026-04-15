#include "bsp_uart.h"
#include "string.h"

#define BSPUART_MAX_CANINSTS 3// 最多支持3个BSP_UART实例

/// @brief 记录所有BSP_UART实例，便于管理和查找（static化避免外部调用）
static BspUart_Instance *bspuart_insts[BSPUART_MAX_CANINSTS] = {NULL}; // BSP_UART实例注册表
static uint8_t bspuart_insts_count = 0;                                // 已注册的BSP_UART实例数量

/**
 * @brief 注册BSP_UART实例
 * @param inst 指向要注册的BSP_UART实例的指针
 * @param huart UART句柄
 * @param rx_type 接收模式
 * @param tx_type 发送模式
 * @param rx_setlen 期望接收的数据长度
 * @param rx_callback 接收回调函数
 */
void BspUart_InstRegister(BspUart_Instance *inst, UART_HandleTypeDef *huart, BspUart_Type rx_type, BspUart_Type tx_type, uint16_t rx_setlen, BspUart_InstRxCallback rx_callback)
{
    // 检验参数有效性
    if (inst == NULL || huart == NULL)
        return; // 参数无效，直接返回

    // 初始化实例
    inst->huart = huart;             // UART句柄
    inst->rx_type = rx_type;         // 接收模式
    inst->tx_type = tx_type;         // 发送模式
    inst->rx_callback = rx_callback; // 接收回调函数

    // 清空接收缓冲区
    memset(inst->rx_buf, 0, sizeof(inst->rx_buf)); // 接收缓冲区清零
    inst->rx_setlen = rx_setlen;                   // 期望接收的数据长度
    inst->rx_len = 0;                              // 实际接收的数据长度

    // 根据工作模式，配置UART接收
    switch (inst->rx_type)
    {
    case BspUart_Type_Normal:
        // 普通模式，阻塞接收
        HAL_UART_Receive(inst->huart, inst->rx_buf, inst->rx_setlen, HAL_MAX_DELAY);
        break;
    case BspUart_Type_IT:
        // 使能接收中断，每次接收1字节
        HAL_UART_Receive_IT(inst->huart, &inst->rx_byte, 1);
        break;
    case BspUart_Type_DMA:
        // 启动DMA接收，接收指定长度的数据，同时关闭DMA半满中断
        HAL_UARTEx_ReceiveToIdle_DMA(inst->huart, inst->rx_buf, inst->rx_setlen);
        __HAL_DMA_DISABLE_IT(inst->huart->hdmarx, DMA_IT_HT);
        break;
    default:
        break;
    }

    // 注册实例：1、注册表未满；2、同一UART句柄只能注册一次
    if (bspuart_insts_count < BSPUART_MAX_CANINSTS)
    {
        // 检查是否已存在相同UART句柄的实例
        for (uint8_t i = 0; i < bspuart_insts_count; i++)
        {
            if (bspuart_insts[i]->huart == inst->huart)
            {
                // 已存在相同UART句柄的实例，进入错误中断
                Error_Handler();
            }
        }
        // 注册实例到注册表
        bspuart_insts[bspuart_insts_count++] = inst;
    }
}

/**
 * @brief 通过BSP_UART实例发送数据
 * @param inst BSP_UART实例
 * @param tx_data 指向要发送的数据缓冲区的指针
 * @param tx_len 要发送的数据长度
 * @note 根据实例的发送模式，选择不同的发送方式
 */
void BspUart_Transmit(BspUart_Instance *inst, uint8_t *tx_data, uint16_t tx_len)
{
    // 检验参数有效性
    if (inst->huart == NULL || tx_data == NULL || tx_len == 0)
        return; // 参数无效，直接返回

    // 根据发送模式，配置UART发送
    switch (inst->tx_type)
    {
    case BspUart_Type_Normal:
        // 普通模式，阻塞发送
        HAL_UART_Transmit(inst->huart, tx_data, tx_len, 100);
        break;
    case BspUart_Type_IT:
        // 中断模式，非阻塞发送
        HAL_UART_Transmit_IT(inst->huart, tx_data, tx_len);
        break;
    case BspUart_Type_DMA:
        // DMA模式，非阻塞发送
        HAL_UART_Transmit_DMA(inst->huart, tx_data, tx_len);
        break;
    default:
        // 未知模式，进入软件错误中断
        Error_Handler();
        break;
    }
}

/**
 * @brief UART接收完成回调函数（DMA模式）
 * @param huart UART句柄
 * @param Size 接收到的数据长度
 * @note 该函数会在DMA接收完成后被HAL库自动调用
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    // 遍历所有已经注册的示例，根据huart句柄找到对应的实例，并调用其回调函数
    for (uint8_t i = 0; i < bspuart_insts_count; i++)
    {
        BspUart_Instance *inst = bspuart_insts[i]; // 获取当前实例
        if (inst->huart == huart)
        {
            if (inst->rx_callback != NULL)
            {
                inst->rx_len = Size;                                        // 记录实际接收到的数据长度
                inst->rx_callback(inst->huart, inst->rx_buf, inst->rx_len); // 调用用户自定义的回调函数
            }
            // 执行后清空接收缓冲区和接收长度
            memset(inst->rx_buf, 0, sizeof(inst->rx_buf));
            inst->rx_len = 0;
            // 重新使能DMA接收，并关闭半满中断，这是为了防止重复触发中断
            HAL_UARTEx_ReceiveToIdle_DMA(inst->huart, inst->rx_buf, inst->rx_setlen);
            __HAL_DMA_DISABLE_IT(inst->huart->hdmarx, DMA_IT_HT);
        }
    }
}
