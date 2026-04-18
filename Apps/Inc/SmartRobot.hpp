#pragma once

#include "DriveBoard.hpp"

typedef uint8_t byte;

class DynamicArray
{
private:
    byte *data;
    size_t size;

public:
    DynamicArray(size_t size) : size(size)
    {
        data = new byte[size];
    }
    ~DynamicArray()
    {
        delete[] data;
    }
    
    byte &operator[](size_t index)
    {
        return data[index];
    }
    const byte &operator[](size_t index) const
    {
        return data[index];
    }
};

class SmartRobot
{
    SINGLETON(SmartRobot) {};

private:
    unsigned char position[8];
    bool is_started = false;

    DriveBoard &drive_board = DriveBoard::GetInstance();

    void SetPosition(unsigned char *pos);

public:
    void Start();

    void Test();
};

extern SmartRobot &smart_robot;
