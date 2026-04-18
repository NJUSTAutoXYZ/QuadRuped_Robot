#include "DriveBoard.hpp"

void DriveBoard::Init(UART_HandleTypeDef *huart)
{
    BspUart_InstRegister(&uart_inst, huart, BspUart_Type_DMA, BspUart_Type_Normal, 64, nullptr);
    HAL_Delay(100);
}

void DriveBoard::SendFrame(unsigned char servo_id, unsigned char angle)
{
    frame[0] = 0x24;
    frame[1] = servo_id + 64;
    frame[2] = ((angle / 100) + 48);
    frame[3] = ((angle % 100) / 10 + 48);
    frame[4] = ((angle % 10) + 48);
    frame[5] = 0x23;

    BspUart_Transmit(&uart_inst, frame, 6);
}

void DriveBoard::WaitForReady()
{
    while (uart_inst.huart->gState != HAL_UART_STATE_READY)
    {
        HAL_Delay(1);
    }
}
