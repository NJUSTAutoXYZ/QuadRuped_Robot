#include "SmartRobot.hpp"

SmartRobot &smart_robot = SmartRobot::GetInstance();

void SmartRobot::Start()
{
    if (!is_started)
    {
        drive_board.Init();
        is_started = true;
    }
}

void SmartRobot::Test()
{
    static unsigned char test_pos[12] = {0, 30, 60, 90, 120, 150, 180, 150, 120, 90, 60, 30};
    
    if (is_started)
    {
        SetPosition(test_pos);
    }
}

void SmartRobot::Move()
{
}


void SmartRobot::SetPosition(unsigned char *pos)
{
    for (int i = 0; i < 12; i++)
    {
        position[i] = pos[i];
        drive_board.SendFrame((unsigned char)(1 + i), position[i]);
        HAL_Delay(10);
    }
}
