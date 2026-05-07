<h1 align="center">🤖 2026年中国工程机器人大赛——四足项目</h1>

<p align="center">
  <strong>驱动舵机控制板代码库</strong> · 已封装串口、驱动板、机器人控制，开箱即用
</p>

---

## 📖 代码说明

该项目为 2026 年中国工程机器人大赛四足项目的驱动舵机控制板代码库，包含了 `bsp_uart`、`DriveBoard`、`SmartRobot` 等模块，已实现通过驱动舵机控制板来控制舵机。用户只需在 `MainFrameCpp` 中调用相关函数即可控制机器人动作。

## 🏗️ 整体代码架构

项目采用**分层、模块化**的设计思想，底层硬件抽象为板级支持包，中间层封装通信协议，顶层提供机器人控制接口。各层职责清晰，便于维护与扩展。

```
QuadRuped_Robot/
├── Apps/                   # 应用层
│   ├── Inc/
│   │   ├── MainFrame.hpp   # 主程序头文件
│   │   └── SmartRobot.hpp  # 机器人控制接口
│   └── Src/
│       ├── MainFrame.cpp   # 主初始化与循环入口
│       └── SmartRobot.cpp  # 机器人动作逻辑实现
├── Mods/                   # 模块层
│   ├── Inc/
│   │   └── DriveBoard.hpp  # 舵机驱动板通信模块
│   └── Src/
│       └── DriveBoard.cpp  # 协议帧组装与发送
├── Bsp/                    # 板级支持包（BSP）
│   ├── Inc/
│   │   └── bsp_uart.h      # 串口抽象层接口
│   └── Src/
│       └── bsp_uart.c      # 串口 DMA/中断/阻塞 收发实现
├── Sys/
│   └── Inc/
│       └── std_cpp.h       # C/C++ 混合编程桥接（MainInitCpp/MainFrameCpp 声明）
├── Core/Drivers/MDK-ARM    # STM32 HAL 库与项目工程配置
└── README.md
```

### 层次关系与调用流程

```mermaid
graph TD
    A[MainFrameCpp 主循环] --> B[SmartRobot 应用层]
    B --> C[DriveBoard 通信模块]
    C --> D[bsp_uart 串口抽象层]
    D --> E[STM32 HAL 库 & 硬件]

    F[MainInitCpp 初始化] --> B
    B -->|Start| C
    C -->|Init| D
```

- **`Sys/std_cpp.h`** 提供了 C 与 C++ 的桥梁，声明了 `MainInitCpp()` 和 `MainFrameCpp()`，它们由 STM32 主函数调用。
- **`Apps/SmartRobot`** 是机器人控制的核心入口，采用单例模式，封装了启动逻辑和动作函数（如 `Test`）。它通过 `DriveBoard` 发送舵机角度指令。
- **`Mods/DriveBoard`** 负责将舵机 ID 与角度值组装成协议帧（`$...`格式），再调用 `bsp_uart` 进行发送。
- **`Bsp/bsp_uart`** 抽象了串口通信，支持阻塞、中断、DMA 三种收发模式，并提供实例注册机制，可同时管理多个串口。接收采用 DMA+空闲中断，保证高效不丢帧。

这种分层设计使得上层无需关心底层硬件细节，更换 MCU 或通信方式时只需修改 BSP 层，极大提升了代码的可移植性和可测试性。

## 📁 代码结构（原有说明）

- **`bsp_uart`** – 底层串口通信模块，提供串口初始化、数据发送和接收等功能  
- **`DriveBoard`** – 驱动舵机控制板模块，封装了对舵机控制板的操作，包括控制命令的发送等  
- **`SmartRobot`** – 智能机器人模块，提供对机器人的控制接口，用户通过调用该模块的函数实现对舵机与机器人的控制  
- **`MainFrameCpp`** – 主程序模块，用户在该模块中调用 `SmartRobot` 模块的函数，完成具体动作逻辑

## 🚀 使用说明

1. 将代码库克隆到本地  
2. 根据需要在 `SmartRobot` 模块中实现具体的控制逻辑。例如，你想实现一个简单的前进功能，可以编写一个 `MoveForward` 函数，同时在对应的 `.hpp` 文件中将其声明为 `public`，实例代码如下：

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

3. 在 `MainFrameCpp` 中调用相关函数来实现前进功能。  
> 注意：`MainFrameCpp` 中有两个函数：`void MainInitCpp()` 负责初始化，`void MainFrameCpp()` 负责循环执行。你编写的功能代码应放在 `MainFrameCpp()` 中，这样它会在每次循环时运行。例如：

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

看到这里，恭喜你已经成功实现了一个简单的前进功能！你可以根据需要继续添加其他功能，例如后退、转弯等，只需在 `SmartRobot` 模块中编写相应函数，并在 `MainFrameCpp` 中调用即可。

## 📝 补充说明

- 在 `SmartRobot::SetPosition(unsigned char *pos)` 函数中，我们计划实现一个能够**计算从当前位置移动到传入位置所花费的总时间**的功能。这样在该函数内部统一进行延时即可，无需在每个功能函数中单独写延时。  
  *后续会在该函数中实现这个功能，敬请期待！*
