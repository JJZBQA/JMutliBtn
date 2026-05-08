# JMutliBtn - 多功能按钮驱动库

**版本**: v1.0
**日期**: 2026-05-07
**作者**: SD_05 Project

---

## 目录

1. [概述](#1-概述)
2. [功能特性](#2-功能特性)
3. [系统架构](#3-系统架构)
4. [API 参考](#4-api-参考)
5. [使用示例](#5-使用示例)
6. [配置说明](#6-配置说明)
7. [状态机设计](#7-状态机设计)

---

## 1. 概述

JMutliBtn 是一个轻量级、高效的多功能按钮驱动库，专为嵌入式系统设计。它提供了完整的按钮事件检测功能，包括消抖、单击、双击、长按等多种事件识别。

### 1.1 设计理念

- **轻量化**: 最小化内存占用，适合资源受限的 MCU
- **模块化**: 清晰的 API 接口，易于集成
- **可扩展**: 支持多个按钮同时管理
- **高可靠**: 完善的消抖算法，避免误触发

---

## 2. 功能特性

### 2.1 核心功能

| 功能 | 说明 |
|------|------|
| 按键消抖 | 可配置的消抖深度（默认 1 个 tick） |
| 短按检测 | 检测按钮按下事件 |
| 释放检测 | 检测按钮释放事件 |
| 单击识别 | 单次快速按下并释放 |
| 双击识别 | 连续两次快速点击 |
| 长按检测 | 检测长按事件（默认 1000ms） |
| 长按保持 | 长按期间周期性触发事件 |
| 多按钮管理 | 链表结构管理多个按钮 |

### 2.2 技术参数

| 参数 | 默认值 | 说明 |
|------|--------|------|
| TICKS_INTERVAL | 20ms | 定时器中断间隔 |
| DEBOUNCE_TICKS | 1 | 消抖滤波深度（0-7） |
| SHORT_TICKS | 10 (200ms) | 短按阈值 |
| LONG_TICKS | 50 (1000ms) | 长按阈值 |
| LONG_REPEAT_TICKS | 3 (60ms) | 长按重复间隔 |
| PRESS_REPEAT_MAX_NUM | 15 | 最大重复计数 |

---

## 3. 系统架构

### 3.1 整体架构图

```mermaid
graph TB
    subgraph "应用层 Application"
        APP[用户应用程序<br/>User Application]
    end

    subgraph "JMutliBtn 库"
        API[公共 API<br/>Public API]
        SM[状态机引擎<br/>State Machine]
        DB[消抖处理<br/>Debounce]
        LM[链表管理<br/>List Manager]
    end

    subgraph "硬件抽象层 HAL"
        GPIO[GPIO 读取函数<br/>HAL GPIO Read]
    end

    subgraph "硬件层 Hardware"
        BTN[物理按钮<br/>Physical Buttons]
    end

    APP --> API
    API --> SM
    API --> LM
    SM --> DB
    SM --> API
    LM --> API
    DB --> GPIO
    GPIO --> BTN

    style APP fill:#e1f5ff
    style API fill:#fff4e1
    style SM fill:#fff4e1
    style DB fill:#fff4e1
    style LM fill:#fff4e1
    style GPIO fill:#f0f0f0
    style BTN fill:#ffe1e1
```

### 3.2 数据流图

```mermaid
flowchart LR
    A[GPIO 电平] --> B[消抖处理]
    B --> C{电平稳定?}
    C -->|是| D[状态机处理]
    C -->|否| A
    D --> E[事件识别]
    E --> F[触发回调]
    F --> G[应用层响应]

    style A fill:#ffe1e1
    style B fill:#fff4e1
    style D fill:#fff4e1
    style E fill:#fff4e1
    style F fill:#e1f5ff
    style G fill:#e1f5ff
```

---

## 4. API 参考

### 4.1 数据结构

#### Button 结构体

```c
struct Button {
    uint16_t ticks;                         // 滴答计数器
    uint8_t repeat : 4;                     // 重复计数器 (0-15)
    uint8_t event : 4;                      // 当前事件 (0-15)
    uint8_t state : 3;                      // 状态机状态 (0-7)
    uint8_t debounce_cnt : 3;               // 消抖计数器 (0-7)
    uint8_t active_level : 1;               // 有效电平 (0 或 1)
    uint8_t button_level : 1;               // 当前按钮电平
    uint8_t button_id;                      // 按钮标识符
    uint8_t (*hal_button_level)(uint8_t);   // HAL 函数读取 GPIO
    BtnCallback callback;                   // 回调函数
    Button *next;                           // 链表中的下一个按钮
};
```

#### ButtonEvent 枚举

```c
typedef enum {
    BTN_PRESS_DOWN = 0,      // 按钮按下
    BTN_PRESS_UP,            // 按钮释放
    BTN_PRESS_REPEAT,        // 重复按下检测
    BTN_SINGLE_CLICK,        // 单击完成
    BTN_DOUBLE_CLICK,        // 双击完成
    BTN_LONG_PRESS_START,    // 长按开始
    BTN_LONG_PRESS_HOLD,     // 长按保持
    BTN_EVENT_COUNT,         // 事件总数
    BTN_NONE_PRESS           // 无事件
} ButtonEvent;
```

#### ButtonState 枚举

```c
typedef enum {
    BTN_STATE_IDLE = 0,      // 空闲状态
    BTN_STATE_PRESS,         // 按下状态
    BTN_STATE_RELEASE,       // 释放状态等待超时
    BTN_STATE_REPEAT,        // 重复按下状态
    BTN_STATE_LONG_HOLD      // 长按保持状态
} ButtonState;
```

### 4.2 核心 API

#### button_init - 初始化按钮

```c
void button_init(Button *handle,
                 uint8_t (*pin_level)(uint8_t),
                 uint8_t active_level,
                 uint8_t button_id,
                 BtnCallback callback);
```

**参数说明**:
- `handle`: 按钮句柄指针
- `pin_level`: GPIO 读取函数指针
- `active_level`: 按下时的电平（0=低电平有效，1=高电平有效）
- `button_id`: 按钮 ID
- `callback`: 事件回调函数

**使用示例**:
```c
uint8_t read_button_gpio(uint8_t id) {
    return HAL_GPIO_ReadPin(BUTTON_PORT, BUTTON_PIN[id]);
}

void button_callback(Button *btn, uint8_t event) {
    // 处理按钮事件
}

Button btn1;
button_init(&btn1, read_button_gpio, 0, 0, button_callback);
```

#### button_start - 启动按钮

```c
int button_start(Button *handle);
```

**返回值**:
- `0`: 成功
- `-1`: 按钮已存在
- `-2`: 参数无效

#### button_stop - 停止按钮

```c
void button_stop(Button *handle);
```

#### button_ticks - 定时器_tick 处理

```c
void button_ticks(void);
```

**说明**: 需要在定时器中断中周期性调用（默认 20ms）

#### button_get_event - 获取事件

```c
ButtonEvent button_get_event(Button *handle);
```

**返回值**: 当前按钮事件

### 4.3 工具函数

```c
// 获取重复次数
uint8_t button_get_repeat_count(Button *handle);

// 重置按钮状态
void button_reset(Button *handle);

// 检查按钮是否按下
int button_is_pressed(Button *handle);

// 获取按钮 ID
uint8_t button_get_id(Button *handle);

// 获取按钮状态
ButtonState button_get_state(Button *handle);
```

---

## 5. 使用示例

### 5.1 基本使用

```c
#include "JMutliBtn.h"

// 定义按钮句柄
Button power_btn;
Button mode_btn;

// GPIO 读取函数
uint8_t read_power_btn(uint8_t id) {
    return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
}

uint8_t read_mode_btn(uint8_t id) {
    return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1);
}

// 按钮事件回调
void power_btn_callback(Button *btn, uint8_t event) {
    switch (event) {
        case BTN_SINGLE_CLICK:
            // 单击：开关机
            toggle_power();
            break;
        case BTN_LONG_PRESS_START:
            // 长按：进入设置模式
            enter_setup_mode();
            break;
        default:
            break;
    }
}

void mode_btn_callback(Button *btn, uint8_t event) {
    switch (event) {
        case BTN_SINGLE_CLICK:
            // 单击：切换模式
            switch_mode();
            break;
        case BTN_DOUBLE_CLICK:
            // 双击：快速模式
            fast_mode();
            break;
        case BTN_LONG_PRESS_HOLD:
            // 长按保持：连续调节
            adjust_parameter();
            break;
        default:
            break;
    }
}

// 系统初始化
void system_init(void) {
    // 初始化按钮
    button_init(&power_btn, read_power_btn, 0, 0, power_btn_callback);
    button_init(&mode_btn, read_mode_btn, 0, 1, mode_btn_callback);

    // 启动按钮
    button_start(&power_btn);
    button_start(&mode_btn);
}

// 定时器中断（20ms）
void TIM_IRQHandler(void) {
    if (TIM_GetITStatus(TIM2, TIM_IT_Update)) {
        button_ticks();  // 调用按钮 tick 处理
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    }
}

// 主循环
int main(void) {
    system_init();

    while (1) {
        // 主循环处理其他任务
        // 按钮事件通过回调自动处理
    }
}
```

### 5.2 轮询方式获取事件

```c
// 如果不使用回调，可以轮询获取事件
void main_loop(void) {
    while (1) {
        ButtonEvent event = button_get_event(&power_btn);

        if (event != BTN_NONE_PRESS) {
            switch (event) {
                case BTN_SINGLE_CLICK:
                    handle_single_click();
                    break;
                case BTN_DOUBLE_CLICK:
                    handle_double_click();
                    break;
                case BTN_LONG_PRESS_START:
                    handle_long_press();
                    break;
                default:
                    break;
            }
        }

        // 其他处理...
    }
}
```

### 5.3 动态添加/移除按钮

```c
Button temp_btn;

// 运行时添加按钮
void add_temp_button(void) {
    button_init(&temp_btn, read_temp_btn, 0, 2, temp_btn_callback);
    button_start(&temp_btn);
}

// 运行时移除按钮
void remove_temp_button(void) {
    button_stop(&temp_btn);
}
```

---

## 6. 配置说明

### 6.1 编译时配置

在编译前可以通过宏定义修改配置参数：

```c
// 在编译选项中定义，或在 JMutliBtn.h 之前定义
#define TICKS_INTERVAL 10          // 改为 10ms 中断间隔
#define DEBOUNCE_TICKS 3           // 增加消抖深度
#define SHORT_TICKS 15             // 短按阈值改为 15 ticks
#define LONG_TICKS 100             // 长按阈值改为 100 ticks
#define LONG_REPEAT_TICKS 5        // 长按重复间隔
#define PRESS_REPEAT_MAX_NUM 10    // 最大重复计数
```

### 6.2 配置参数说明

| 宏定义 | 默认值 | 范围 | 说明 |
|--------|--------|------|------|
| TICKS_INTERVAL | 20ms | 5-50ms | 定时器中断间隔，影响响应速度 |
| DEBOUNCE_TICKS | 1 | 0-7 | 消抖深度，越大抗干扰越强但响应越慢 |
| SHORT_TICKS | 10 | 5-50 | 短按判定阈值（ticks） |
| LONG_TICKS | 50 | 20-200 | 长按判定阈值（ticks） |
| LONG_REPEAT_TICKS | 3 | 1-20 | 长按重复触发间隔（ticks） |
| PRESS_REPEAT_MAX_NUM | 15 | 5-30 | 最大连击计数 |

### 6.3 时间计算示例

假设 `TICKS_INTERVAL = 20ms`：

- `SHORT_TICKS = 10` → 200ms（单击最大持续时间）
- `LONG_TICKS = 50` → 1000ms（长按触发时间）
- `LONG_REPEAT_TICKS = 3` → 60ms（长按重复间隔）

---

## 7. 状态机设计

### 7.1 状态转换图

```mermaid
stateDiagram-v2
    [*] --> IDLE

    state IDLE <<idle>>
    note right of IDLE
        空闲状态
        等待按钮按下
    end note

    IDLE --> PRESS : 检测到按下
    note right of PRESS
        按下状态
        计时等待长按
    end note

    PRESS --> RELEASE : 按钮释放
    PRESS --> LONG_HOLD : 超过长按阈值

    state RELEASE <<release>>
    note right of RELEASE
        释放等待状态
        判断单击/双击
    end note

    RELEASE --> REPEAT : 再次按下
    RELEASE --> IDLE : 超时（单击）

    state REPEAT <<repeat>>
    note right of REPEAT
        重复按下状态
        等待更多点击
    end note

    REPEAT --> RELEASE : 按钮释放
    REPEAT --> PRESS : 按下超时

    state LONG_HOLD <<long_hold>>
    note right of LONG_HOLD
        长按保持状态
        周期性触发
    end note

    LONG_HOLD --> IDLE : 按钮释放

    note bottom of IDLE
        状态说明:
        IDLE - 空闲
        PRESS - 按下
        RELEASE - 释放等待
        REPEAT - 重复按下
        LONG_HOLD - 长按保持
    end note
```

### 7.2 详细状态转换表

| 当前状态 | 条件 | 下一状态 | 触发事件 |
|----------|------|----------|----------|
| IDLE | 按钮按下 | PRESS | BTN_PRESS_DOWN |
| PRESS | 按钮释放 | RELEASE | BTN_PRESS_UP |
| PRESS | 超时（>LONG_TICKS） | LONG_HOLD | BTN_LONG_PRESS_START |
| RELEASE | 按钮按下 | REPEAT | BTN_PRESS_DOWN, BTN_PRESS_REPEAT |
| RELEASE | 超时（>SHORT_TICKS）且 repeat=1 | IDLE | BTN_SINGLE_CLICK |
| RELEASE | 超时（>SHORT_TICKS）且 repeat=2 | IDLE | BTN_DOUBLE_CLICK |
| REPEAT | 按钮释放且 ticks<SHORT_TICKS | RELEASE | BTN_PRESS_UP |
| REPEAT | 按钮释放且 ticks>=SHORT_TICKS | IDLE | - |
| REPEAT | 超时（>SHORT_TICKS） | PRESS | - |
| LONG_HOLD | 按钮释放 | IDLE | BTN_PRESS_UP |
| LONG_HOLD | 超时（>LONG_REPEAT_TICKS） | LONG_HOLD | BTN_LONG_PRESS_HOLD |

### 7.3 消抖算法流程

```mermaid
flowchart TD
    A[读取 GPIO 电平] --> B{电平变化?}
    B -->|否| C[清零消抖计数器]
    B -->|是| D[消抖计数器+1]
    D --> E{计数器>=阈值?}
    E -->|否| F[等待下次采样]
    E -->|是| G[确认电平变化]
    G --> H[更新 button_level]
    H --> I[清零消抖计数器]
    C --> F
    I --> J[进入状态机处理]

    style A fill:#ffe1e1
    style G fill:#fff4e1
    style J fill:#e1f5ff
```

### 7.4 事件时序图

```mermaid
sequenceDiagram
    participant HW as 硬件按钮
    participant DRV as 驱动层
    participant SM as 状态机
    participant CB as 回调函数
    participant APP as 应用层

    Note over HW,APP: 单击事件时序
    HW->>DRV: 按钮按下（电平变化）
    DRV->>DRV: 消抖处理
    DRV->>SM: 确认按下
    SM->>SM: 状态: IDLE→PRESS
    SM->>CB: BTN_PRESS_DOWN
    CB->>APP: 通知按下事件

    HW->>DRV: 按钮释放
    DRV->>DRV: 消抖处理
    DRV->>SM: 确认释放
    SM->>SM: 状态: PRESS→RELEASE
    SM->>CB: BTN_PRESS_UP
    CB->>APP: 通知释放事件

    SM->>SM: 等待超时（SHORT_TICKS）
    SM->>SM: 状态: RELEASE→IDLE
    SM->>CB: BTN_SINGLE_CLICK
    CB->>APP: 通知单击完成

    Note over HW,APP: 长按事件时序
    HW->>DRV: 按钮按下
    DRV->>SM: 确认按下
    SM->>SM: 状态: IDLE→PRESS
    SM->>CB: BTN_PRESS_DOWN

    SM->>SM: 计时（LONG_TICKS）
    SM->>SM: 状态: PRESS→LONG_HOLD
    SM->>CB: BTN_LONG_PRESS_START
    CB->>APP: 通知长按开始

    loop 长按保持
        SM->>SM: 计时（LONG_REPEAT_TICKS）
        SM->>CB: BTN_LONG_PRESS_HOLD
        CB->>APP: 通知长按保持
    end

    HW->>DRV: 按钮释放
    DRV->>SM: 确认释放
    SM->>SM: 状态: LONG_HOLD→IDLE
    SM->>CB: BTN_PRESS_UP
    CB->>APP: 通知释放事件
```

---

## 8. 内存占用

### 8.1 单个按钮内存占用

| 成员 | 大小（字节） | 说明 |
|------|-------------|------|
| ticks | 2 | 16位计数器 |
| repeat + event + state + debounce_cnt + active_level + button_level + button_id | 3 | 位域打包 |
| hal_button_level | 2/4/8 | 函数指针（取决于平台） |
| callback | 2/4/8 | 函数指针 |
| next | 2/4/8 | 指针 |
| **总计** | **9-25** | 取决于平台字长 |

**典型占用**:
- 8位 MCU: ~9 字节
- 16位 MCU: ~13 字节
- 32位 MCU: ~21 字节

### 8.2 代码空间占用

| 模块 | 大小（字节） |
|------|-------------|
| 核心代码 | ~1.5 KB |
| 工具函数 | ~0.3 KB |
| **总计** | **~1.8 KB** |

---

## 9. 常见问题

### Q1: 如何调整消抖时间？

修改 `DEBOUNCE_TICKS` 宏定义。每个 tick 为 `TICKS_INTERVAL`，例如：
- `DEBOUNCE_TICKS = 1`, `TICKS_INTERVAL = 20ms` → 消抖时间 20ms
- `DEBOUNCE_TICKS = 3`, `TICKS_INTERVAL = 10ms` → 消抖时间 30ms

### Q2: 如何支持更多按钮？

只需创建更多 `Button` 结构体实例并调用 `button_start()` 即可，库使用链表管理，无数量限制（仅受内存限制）。

### Q3: 回调函数中可以执行耗时操作吗？

不建议。回调在中上下文中执行，应尽量简短。如需耗时操作，建议在回调中设置标志位，在主循环中处理。

### Q4: 如何实现三击、四击等多击检测？

当前版本支持最多 15 次连击。可以通过 `button_get_repeat_count()` 获取连击次数，在 `BTN_SINGLE_CLICK` 或 `BTN_DOUBLE_CLICK` 事件中判断。

---

## 10. 版本历史

| 版本 | 日期 | 变更说明 |
|------|------|----------|
| v1.0 | 2026-05-07 | 初始版本 |

---

## 11. 许可证

本项目采用 MIT 许可证。

---

**文档结束**
