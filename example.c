/**
 * @file    example.c
 * @brief   JMutliBtn library usage example / JMutliBtn库使用示例
 * @author  SD_05 Project
 * @date    2026-05-07
 *
 * This example demonstrates how to use the JMutliBtn library for button event detection.
 * 此示例演示如何使用 JMutliBtn 库进行按钮事件检测。
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "JMutliBtn.h"

/* ============================================================================
   Hardware Simulation / 硬件模拟
   ============================================================================ */

// Simulated GPIO states for buttons / 模拟按钮的 GPIO 状态
static uint8_t simulated_gpio_states[4] = {1, 1, 1, 1}; // 1 = released, 0 = pressed

/**
 * @brief   Simulated GPIO read function / 模拟 GPIO 读取函数
 * @param   id: Button ID / 按钮ID
 * @return  GPIO level (0 or 1) / GPIO电平（0或1）
 */
uint8_t hal_button_read(uint8_t id)
{
    if (id < 4)
    {
        return simulated_gpio_states[id];
    }
    return 1;
}

/**
 * @brief   Simulate button press for testing / 模拟按钮按下用于测试
 * @param   id: Button ID / 按钮ID
 * @note    Call this function to simulate user pressing a button
 *          调用此函数模拟用户按下按钮
 */
void simulate_button_press(uint8_t id)
{
    if (id < 4)
    {
        simulated_gpio_states[id] = 0; // Active low / 低电平有效
        printf("[SIM] Button %d pressed\n", id);
    }
}

/**
 * @brief   Simulate button release for testing / 模拟按钮释放用于测试
 * @param   id: Button ID / 按钮ID
 * @note    Call this function to simulate user releasing a button
 *          调用此函数模拟用户释放按钮
 */
void simulate_button_release(uint8_t id)
{
    if (id < 4)
    {
        simulated_gpio_states[id] = 1;
        printf("[SIM] Button %d released\n", id);
    }
}

/* ============================================================================
   Button Callbacks / 按钮回调函数
   ============================================================================ */

/**
 * @brief   Callback for power button / 电源按钮回调函数
 * @param   btn: Pointer to button structure / 指向按钮结构体的指针
 * @param   event: Button event type / 按钮事件类型
 */
void power_button_callback(Button *btn, uint8_t event)
{
    if (!btn)
        return;

    switch (event)
    {
    case BTN_PRESS_DOWN:
        // Button pressed down / 按钮按下
        printf("[POWER] Button pressed down\n");
        break;

    case BTN_PRESS_UP:
        // Button released / 按钮释放
        printf("[POWER] Button released\n");
        break;

    case BTN_SINGLE_CLICK:
        // Single click detected / 检测到单击
        printf("[POWER] Single click - Toggle power\n");
        // TODO: Add your power toggle logic here
        // TODO: 在此添加电源切换逻辑
        break;

    case BTN_DOUBLE_CLICK:
        // Double click detected / 检测到双击
        printf("[POWER] Double click - Emergency shutdown\n");
        // TODO: Add emergency shutdown logic
        // TODO: 添加紧急关机逻辑
        break;

    case BTN_LONG_PRESS_START:
        // Long press started / 长按开始
        printf("[POWER] Long press start - Enter setup mode\n");
        // TODO: Enter setup/configuration mode
        // TODO: 进入设置/配置模式
        break;

    case BTN_LONG_PRESS_HOLD:
        // Long press holding / 长按保持
        printf("[POWER] Long press hold - Repeating...\n");
        // TODO: Handle continuous long press (e.g., volume control)
        // TODO: 处理连续长按（例如音量控制）
        break;

    default:
        break;
    }
}

/**
 * @brief   Callback for mode button / 模式按钮回调函数
 * @param   btn: Pointer to button structure / 指向按钮结构体的指针
 * @param   event: Button event type / 按钮事件类型
 */
void mode_button_callback(Button *btn, uint8_t event)
{
    if (!btn)
        return;

    switch (event)
    {
    case BTN_SINGLE_CLICK:
        printf("[MODE] Single click - Switch mode\n");
        // TODO: Cycle through modes (Red -> NIR -> Red+NIR)
        // TODO: 循环切换模式（红光 -> 红外 -> 红光+红外）
        break;

    case BTN_DOUBLE_CLICK:
        printf("[MODE] Double click - Fast mode\n");
        // TODO: Enable fast mode
        // TODO: 启用快速模式
        break;

    case BTN_LONG_PRESS_START:
        printf("[MODE] Long press - Start adjustment\n");
        // TODO: Start parameter adjustment
        // TODO: 开始参数调节
        break;

    case BTN_LONG_PRESS_HOLD:
        printf("[MODE] Long press hold - Adjusting...\n");
        // TODO: Continuously adjust parameter
        // TODO: 连续调节参数
        break;

    default:
        break;
    }
}

/**
 * @brief   Callback for brightness up button / 亮度增加按钮回调函数
 * @param   btn: Pointer to button structure / 指向按钮结构体的指针
 * @param   event: Button event type / 按钮事件类型
 */
void brightness_up_callback(Button *btn, uint8_t event)
{
    if (!btn)
        return;

    if (event == BTN_SINGLE_CLICK)
    {
        printf("[BRIGHT+] Single click - Increase brightness by 5%%\n");
        // TODO: Increase brightness
        // TODO: 增加亮度
    }
    else if (event == BTN_LONG_PRESS_HOLD)
    {
        printf("[BRIGHT+] Long hold - Continuously increasing brightness\n");
        // TODO: Continuously increase brightness
        // TODO: 连续增加亮度
    }
}

/**
 * @brief   Callback for brightness down button / 亮度减少按钮回调函数
 * @param   btn: Pointer to button structure / 指向按钮结构体的指针
 * @param   event: Button event type / 按钮事件类型
 */
void brightness_down_callback(Button *btn, uint8_t event)
{
    if (!btn)
        return;

    if (event == BTN_SINGLE_CLICK)
    {
        printf("[BRIGHT-] Single click - Decrease brightness by 5%%\n");
        // TODO: Decrease brightness
        // TODO: 减少亮度
    }
    else if (event == BTN_LONG_PRESS_HOLD)
    {
        printf("[BRIGHT-] Long hold - Continuously decreasing brightness\n");
        // TODO: Continuously decrease brightness
        // TODO: 连续减少亮度
    }
}

/* ============================================================================
   Global Button Instances / 全局按钮实例
   ============================================================================ */

// Define button handles / 定义按钮句柄
Button power_btn;     // Power button / 电源按钮
Button mode_btn;      // Mode button / 模式按钮
Button bright_up_btn; // Brightness up button / 亮度增加按钮
Button bright_down_btn; // Brightness down button / 亮度减少按钮

/* ============================================================================
   System Initialization / 系统初始化
   ============================================================================ */

/**
 * @brief   Initialize all buttons / 初始化所有按钮
 * @note    Call this function during system startup
 *          在系统启动期间调用此函数
 */
void button_system_init(void)
{
    printf("=== Initializing Button System ===\n");

    // Initialize power button (active low, ID=0)
    // 初始化电源按钮（低电平有效，ID=0）
    button_init(&power_btn,
                hal_button_read,
                0,              // Active low / 低电平有效
                0,              // Button ID / 按钮ID
                power_button_callback);

    // Initialize mode button (active low, ID=1)
    // 初始化模式按钮（低电平有效，ID=1）
    button_init(&mode_btn,
                hal_button_read,
                0,
                1,
                mode_button_callback);

    // Initialize brightness up button (active low, ID=2)
    // 初始化亮度增加按钮（低电平有效，ID=2）
    button_init(&bright_up_btn,
                hal_button_read,
                0,
                2,
                brightness_up_callback);

    // Initialize brightness down button (active low, ID=3)
    // 初始化亮度减少按钮（低电平有效，ID=3）
    button_init(&bright_down_btn,
                hal_button_read,
                0,
                3,
                brightness_down_callback);

    // Start all buttons / 启动所有按钮
    button_start(&power_btn);
    button_start(&mode_btn);
    button_start(&bright_up_btn);
    button_start(&bright_down_btn);

    printf("=== Button System Initialized ===\n\n");
}

/* ============================================================================
   Timer Interrupt Simulation / 定时器中断模拟
   ============================================================================ */

// Simulated tick counter / 模拟tick计数器
static uint32_t tick_counter = 0;

/**
 * @brief   Simulated timer interrupt handler / 模拟定时器中断处理函数
 * @note    This should be called every TICKS_INTERVAL (default 20ms)
 *          应该每 TICKS_INTERVAL（默认20ms）调用一次
 */
void timer_interrupt_handler(void)
{
    tick_counter++;
    button_ticks(); // Process button states / 处理按钮状态
}

/* ============================================================================
   Test Scenarios / 测试场景
   ============================================================================ */

/**
 * @brief   Test single click / 测试单击
 */
void test_single_click(void)
{
    printf("\n--- Test: Single Click ---\n");

    // Press button / 按下按钮
    simulate_button_press(0);

    // Simulate 2 ticks (40ms) for debounce / 模拟2个tick（40ms）用于消抖
    for (int i = 0; i < 2; i++)
    {
        timer_interrupt_handler();
    }

    // Release button / 释放按钮
    simulate_button_release(0);

    // Simulate more ticks to trigger single click / 模拟更多tick以触发单击
    for (int i = 0; i < 15; i++)
    {
        timer_interrupt_handler();
    }

    printf("--- Test Complete ---\n\n");
}

/**
 * @brief   Test double click / 测试双击
 */
void test_double_click(void)
{
    printf("\n--- Test: Double Click ---\n");

    // First click / 第一次点击
    simulate_button_press(0);
    for (int i = 0; i < 2; i++)
        timer_interrupt_handler();
    simulate_button_release(0);
    for (int i = 0; i < 5; i++)
        timer_interrupt_handler();

    // Second click / 第二次点击
    simulate_button_press(0);
    for (int i = 0; i < 2; i++)
        timer_interrupt_handler();
    simulate_button_release(0);

    // Wait for double click detection / 等待双击检测
    for (int i = 0; i < 15; i++)
    {
        timer_interrupt_handler();
    }

    printf("--- Test Complete ---\n\n");
}

/**
 * @brief   Test long press / 测试长按
 */
void test_long_press(void)
{
    printf("\n--- Test: Long Press ---\n");

    // Press and hold / 按下并保持
    simulate_button_press(0);

    // Simulate ticks to trigger long press (>50 ticks = >1000ms)
    // 模拟tick以触发长按（>50 ticks = >1000ms）
    for (int i = 0; i < 60; i++)
    {
        timer_interrupt_handler();
    }

    // Release / 释放
    simulate_button_release(0);
    for (int i = 0; i < 2; i++)
        timer_interrupt_handler();

    printf("--- Test Complete ---\n\n");
}

/**
 * @brief   Test long press with repeat / 测试长按重复
 */
void test_long_press_repeat(void)
{
    printf("\n--- Test: Long Press with Repeat ---\n");

    // Press and hold / 按下并保持
    simulate_button_press(0);

    // Simulate many ticks to trigger multiple long press repeats
    // 模拟大量tick以触发多次长按重复
    for (int i = 0; i < 100; i++)
    {
        timer_interrupt_handler();
    }

    // Release / 释放
    simulate_button_release(0);
    for (int i = 0; i < 2; i++)
        timer_interrupt_handler();

    printf("--- Test Complete ---\n\n");
}

/**
 * @brief   Demonstrate polling method / 演示轮询方法
 */
void test_polling_method(void)
{
    printf("\n--- Test: Polling Method ---\n");

    // Press button / 按下按钮
    simulate_button_press(1);
    for (int i = 0; i < 2; i++)
        timer_interrupt_handler();

    // Poll for events / 轮询事件
    ButtonEvent event = button_get_event(&mode_btn);
    if (event != BTN_NONE_PRESS)
    {
        printf("[POLL] Event detected: %d\n", event);
    }

    // Release button / 释放按钮
    simulate_button_release(1);
    for (int i = 0; i < 2; i++)
        timer_interrupt_handler();

    printf("--- Test Complete ---\n\n");
}

/**
 * @brief   Demonstrate utility functions / 演示工具函数
 */
void test_utility_functions(void)
{
    printf("\n--- Test: Utility Functions ---\n");

    // Get button ID / 获取按钮ID
    uint8_t id = button_get_id(&power_btn);
    printf("Power button ID: %d\n", id);

    // Check if button is pressed / 检查按钮是否按下
    int is_pressed = button_is_pressed(&power_btn);
    printf("Power button pressed: %d\n", is_pressed);

    // Get button state / 获取按钮状态
    ButtonState state = button_get_state(&power_btn);
    printf("Power button state: %d\n", state);

    // Get repeat count / 获取重复计数
    uint8_t repeat = button_get_repeat_count(&power_btn);
    printf("Power button repeat count: %d\n", repeat);

    printf("--- Test Complete ---\n\n");
}

/**
 * @brief   Test dynamic button add/remove / 测试动态添加/移除按钮
 */
void test_dynamic_button(void)
{
    printf("\n--- Test: Dynamic Button Management ---\n");

    Button temp_btn;

    // Initialize temporary button / 初始化临时按钮
    button_init(&temp_btn, hal_button_read, 0, 99, NULL);
    printf("Temporary button initialized\n");

    // Start button / 启动按钮
    int result = button_start(&temp_btn);
    printf("Button start result: %d\n", result);

    // Stop button / 停止按钮
    button_stop(&temp_btn);
    printf("Temporary button stopped\n");

    printf("--- Test Complete ---\n\n");
}

/* ============================================================================
   Main Function / 主函数
   ============================================================================ */

/**
 * @brief   Main entry point / 主入口点
 * @return  Exit code / 退出码
 */
int main(void)
{
    printf("========================================\n");
    printf("  JMutliBtn Library Example\n");
    printf("  Version: 1.0\n");
    printf("========================================\n\n");

    // Initialize button system / 初始化按钮系统
    button_system_init();

    // Run test scenarios / 运行测试场景
    printf("Starting tests...\n\n");

    test_single_click();
    test_double_click();
    test_long_press();
    test_long_press_repeat();
    test_polling_method();
    test_utility_functions();
    test_dynamic_button();

    printf("========================================\n");
    printf("  All tests completed!\n");
    printf("========================================\n");

    return 0;
}

/* ============================================================================
   Alternative: Real Embedded System Example
   备选：真实嵌入式系统示例
   ============================================================================ */

#if 0 // Set to 1 to enable / 设置为1以启用

/**
 * @brief   STM32 HAL GPIO read wrapper / STM32 HAL GPIO读取包装函数
 * @note    Example for STM32 platform / STM32平台示例
 */
uint8_t stm32_button_read(uint8_t id)
{
    GPIO_TypeDef* ports[] = {GPIOA, GPIOA, GPIOB, GPIOB};
    uint16_t pins[] = {GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_0, GPIO_PIN_1};

    if (id < 4)
    {
        return HAL_GPIO_ReadPin(ports[id], pins[id]);
    }
    return GPIO_PIN_SET;
}

/**
 * @brief   Timer interrupt handler for STM32 / STM32定时器中断处理函数
 * @note    Configure TIM2 to generate interrupt every 20ms
 *          配置TIM2每20ms产生中断
 */
void TIM2_IRQHandler(void)
{
    if (__HAL_TIM_GET_FLAG(&htim2, TIM_FLAG_UPDATE) != RESET)
    {
        __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);
        button_ticks(); // Call JMutliBtn tick handler / 调用JMutliBtn tick处理函数
    }
}

/**
 * @brief   System initialization for STM32 / STM32系统初始化
 */
void stm32_system_init(void)
{
    // Initialize HAL / 初始化HAL
    HAL_Init();

    // Initialize system clock / 初始化系统时钟
    SystemClock_Config();

    // Initialize GPIO / 初始化GPIO
    MX_GPIO_Init();

    // Initialize TIM2 for 20ms interrupt / 初始化TIM2用于20ms中断
    MX_TIM2_Init();
    HAL_TIM_Base_Start_IT(&htim2);

    // Initialize buttons / 初始化按钮
    button_init(&power_btn, stm32_button_read, GPIO_PIN_RESET, 0, power_button_callback);
    button_start(&power_btn);
}

#endif
