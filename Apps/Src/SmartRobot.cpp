#include "SmartRobot.hpp"

SmartRobot &smart_robot = SmartRobot::GetInstance();

void SmartRobot::Start()
{
    if (!is_started)
    {
        drive_board.Init(&huart1);
        is_started = true;
    }
}

void SmartRobot::Test()
{
    static unsigned char test_pos1[8] = {0, 30, 60, 90, 120, 150, 180, 150};
    static unsigned char test_pos2[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    
    if (is_started)
    {
        SetPosition(test_pos1);
        HAL_Delay(2000);
        SetPosition(test_pos2);
        HAL_Delay(2000);
    }
}

void SmartRobot::SetPosition(unsigned char *pos)
{
    for (int i = 0; i < 8; i++)
    {
        position[i] = pos[i];
        drive_board.SendFrame((unsigned char)(2 * i + 1), position[i]);
        HAL_Delay(10);
    }
}
