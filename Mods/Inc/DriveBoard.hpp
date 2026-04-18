#pragma once

#include "bsp_uart.h"

#define SINGLETON(x)                  \
public:                               \
    static x &GetInstance()           \
    {                                 \
        static x instance;            \
        return instance;              \
    }                                 \
                                      \
private:                              \
    x(const x &) = delete;            \
    x &operator=(const x &) = delete; \
    x()

class DriveBoard
{
    SINGLETON(DriveBoard) {};

private:
    BspUart_Instance uart_inst;
    unsigned char frame[6];

    void WaitForReady();

public:
    void Init(UART_HandleTypeDef *huart);

    void SendFrame(unsigned char servo_id, unsigned char angle);
};