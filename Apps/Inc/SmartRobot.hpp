#pragma once

#include "DriveBoard.hpp"

class SmartRobot
{
    SINGLETON(SmartRobot) {};

private:
    unsigned char position[12];
    bool is_started = false;

    DriveBoard &drive_board = DriveBoard::GetInstance();

    void SetPosition(unsigned char *pos);

public:
    void Start();

    void Test();

	void Move();
};

extern SmartRobot &smart_robot;
