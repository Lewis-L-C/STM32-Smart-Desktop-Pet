# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 项目概述

STM32F103C8T6 智能桌面宠物（Keil MDK5 + STM32F10x 标准外设库 StdPeriph，裸机无 RTOS）。通过蓝牙(USART3)/语音(USART1) 控制舵机动作，OLED 显示表情，TIM3 中断驱动呼吸灯。

## 构建与烧录

- 本工程为 **Keil MDK5 工程**，非 CMake/Makefile 构建。无法用命令行直接编译，需用 Keil uVision 打开 `Project.uvprojx` 手动 Build。
- 烧录：串口 FlyMcu（BOOT0 拉高，选择 `Objects/Project.hex`）或 ST-Link/J-Link SWD。
- 编译产物在 `Objects/`，已被 `.gitignore` 忽略。

## 架构

```
User/main.c         # 入口：初始化(舵机→OLED→蓝牙)，主循环按 Action_Mode 分发动作
User/stm32f10x_it.c # 中断处理（TIM3 更新中断在 main.c 中实现）
HardWare/           # 板级驱动，模块间通过头文件解耦
  Servo.c           # 舵机角度→PWM占空比换算（依赖 PWM.c）
  PWM.c             # TIM2(5路舵机) + TIM3(呼吸灯, 20ms 更新中断)
  PetAction.c       # 19 种动作组合，驱动 Servo.c
  BlueTooth.c       # USART1(语音) + USART3(蓝牙)，中断接收解析指令
  OLED.c            # 软件 I2C(SSD1306)，PB8=SCL/PB9=SDA
  Face_Config.c     # OLED 表情位图（取模数据）
Library/            # STM32F10x 标准外设库（未使用的外设文件勿删，uvprojx 引用）
Start/              # 启动文件 startup_stm32f10x_md.s + CMSIS
```

## 关键数据流

1. 蓝牙/语音串口接收中断 → 更新全局变量（`Action_Mode`、`Face_Mode`、`SpeedDelay`、`AllLed`、`BreatheLed` 等，声明于 `BlueTooth.h`）。
2. 主循环 `while(1)` 按 `Action_Mode`（0~19）调用 `PetAction.c` 对应动作函数。
3. 舵机角度最终经 `PWM.c` 写入 TIM 比较寄存器（20ms 周期，0.5~2.5ms 脉宽）。
4. `TIM3_IRQHandler`（在 main.c）实现呼吸灯渐变：`AllLed` 开关、`BreatheLed` 呼吸，`PWM_LED1/2` 控制 PB0/PB1。

## 修改约定

- **新增外设**：在 `HardWare/` 加 `.c/.h`，并在 `Project.uvprojx` 中通过 Keil 界面（或手动编辑 XML）加入工程，否则不参与编译。
- **动作新增**：在 `PetAction.c/.h` 添加动作函数，并在 `main.c` 主循环的分发 `else if` 链中注册新的模式号。
- 串口指令解析、波特率(9600)、引脚定义都集中在 `BlueTooth.c` / `PWM.c`，改硬件接线先看这两个文件。
- 工程作者为 Sngels_wyh，保留头部版权注释，勿删。
