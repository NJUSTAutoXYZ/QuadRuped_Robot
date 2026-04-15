# <center>2026年中国工程机器人大赛——四足项目<center>

## 代码说明：
该工程为2026年中国工程机器人大赛四足项目驱动舵机控制板代码库，包含了``bsp_uart``、``DriveBoard``、``SmartRobot``等模块，已实现驱动舵机控制板来控制舵机。用户只需要在``MainFrameCpp``中调用相关函数即可实现对舵机的控制。

## 代码结构：
- ``bsp_uart``：底层串口通信模块，提供了串口初始化、数据发送和接收等功能。
- ``DriveBoard``：驱动舵机控制板模块，封装了对舵机控制板的操作，包括控制命令的发送等。
- ``SmartRobot``：智能机器人模块，提供了对智能机器人的控制接口，用户可以通过调用该模块的函数来实现对机器人的控制。
- ``MainFrameCpp``：主程序模块，用户可以在该模块中调用``SmartRobot``模块的函数来实现对舵机和机器人的控制。

## 使用说明：
1. 将代码库克隆到本地。
2. 根据需要在``SmartRobot``模块中实现具体的控制逻辑。例如：你想实现一个简单的前进功能，可以编写一个``MoveForward``函数，同时在``.hpp``文件中声明该函数（``public``），实例代码如下：
```cpp
void SmartRobot::MoveForward() 
{
    // 定义三个不同的舵机位置数组，分别对应不同的动作
    static unsigned char pos_1[12] = {90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90};
    static unsigned char pos_2[12] = {100, 80, 100, 80, 100, 80, 100, 80, 100, 80, 100, 80};
    static unsigned char pos_3[12] = {110, 70, 110, 70, 110, 70, 110, 70, 110, 70, 110, 70};

    if (is_start)
    {
        SetServoPos(pos_1);
        Hal_Delay(1000);
        SetServoPos(pos_2);
        Hal_Delay(1000);
        SetServoPos(pos_3);
        Hal_Delay(1000);
    }
}
```
3. 在``MainFrameCpp``中调用相关函数来实现前进功能。
注意：``MainFrameCpp``中的有两个函数：``void MainInitCpp()``和``void MainFrameCpp()``，前者用于初始化，后者用于循环执行。你写的功能代码应该放在``MainFrameCpp()``函数中，这样它会在每次循环时执行。例如
```cpp
#include "MainFrame.hpp"
#include "std_cpp.h"
#include "SmartRobot.hpp"

void MainInitCpp()
{
    smart_robot.Start();
}

void MainFrameCpp()
{
    smart_robot.MoveForward();
}
```
看到这里，恭喜你已经成功实现了一个简单的前进功能！你可以根据需要继续添加其他功能，例如后退、转弯等。只需要在``SmartRobot``模块中编写相应的函数，并在``MainFrameCpp``中调用即可。

## 补充说明：
- 在``SmartRobot``的``void SmartRobot::SetPosition(unsigned char *pos)``函数中，打算实现一个可以计算出**从当前位置，移动到传入位置总共要花的时间**的功能。这样在该函数内部进行延时即可，不需要在每个功能函数中都写一个延时了。
*后续会在该函数中实现这个功能，敬请期待！*
