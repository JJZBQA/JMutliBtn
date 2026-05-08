#ifndef _JMutliBtn_H_
#define _JMutliBtn_H_

#include <stdint.h>
#include <string.h>

// 配置常量 - 可根据需要修改
#ifndef TICKS_INTERVAL
#define TICKS_INTERVAL 20 // ms - 定时器中断间隔
#endif

#ifndef DEBOUNCE_TICKS
#define DEBOUNCE_TICKS 1 // MAX 7 (0 ~ 7) - 消抖滤波深度
#endif

#ifndef SHORT_TICKS
#define SHORT_TICKS (200 / TICKS_INTERVAL) // 短按阈值
#endif

#ifndef LONG_TICKS
#define LONG_TICKS (1000 / TICKS_INTERVAL) // 长按阈值
#endif

#ifndef LONG_REPEAT_TICKS
#define LONG_REPEAT_TICKS (60 / TICKS_INTERVAL) // 长按重复时间60ms
#endif

#ifndef PRESS_REPEAT_MAX_NUM
#define PRESS_REPEAT_MAX_NUM 15 // 最大重复计数
#endif

// 前向声明
typedef struct Button Button;

// 按钮回调函数类型
typedef void (*BtnCallback)(Button *btn, uint8_t event);

// 按钮事件类型
typedef enum
{
	BTN_PRESS_DOWN = 0,	  // 按钮按下
	BTN_PRESS_UP,		  // 按钮释放
	BTN_PRESS_REPEAT,	  // 重复按下检测
	BTN_SINGLE_CLICK,	  // 单击完成
	BTN_DOUBLE_CLICK,	  // 双击完成
	BTN_LONG_PRESS_START, // 长按开始
	BTN_LONG_PRESS_HOLD,  // 长按保持
	BTN_EVENT_COUNT,	  // 事件总数
	BTN_NONE_PRESS		  // 无事件
} ButtonEvent;

// 按钮状态机状态
typedef enum
{
	BTN_STATE_IDLE = 0, // 空闲状态
	BTN_STATE_PRESS,	// 按下状态
	BTN_STATE_RELEASE,	// 释放状态等待超时
	BTN_STATE_REPEAT,	// 重复按下状态
	BTN_STATE_LONG_HOLD // 长按保持状态
} ButtonState;

// 按钮结构体
struct Button
{
	uint16_t ticks;						  // 滴答计数器
	uint8_t repeat : 4;					  // 重复计数器 (0-15)
	uint8_t event : 4;					  // 当前事件 (0-15)
	uint8_t state : 3;					  // 状态机状态 (0-7)
	uint8_t debounce_cnt : 3;			  // 消抖计数器 (0-7)
	uint8_t active_level : 1;			  // 有效电平 (0 或 1)
	uint8_t button_level : 1;			  // 当前按钮电平
	uint8_t button_id;					  // 按钮标识符
	uint8_t (*hal_button_level)(uint8_t); // HAL 函数读取 GPIO
	BtnCallback callback;				  // 单个回调函数
	Button *next;						  // 链表中的下一个按钮
};

#ifdef __cplusplus
extern "C"
{
#endif
	// 公共 API 函数
	void button_init(Button *handle, uint8_t (*pin_level)(uint8_t),
					 uint8_t active_level, uint8_t button_id, BtnCallback callback);
	ButtonEvent button_get_event(Button *handle);
	int button_start(Button *handle);
	void button_stop(Button *handle);
	void button_ticks(void);
	void btn_start_simple(Button *handle);

	// 工具函数
	uint8_t button_get_repeat_count(Button *handle);
	void button_reset(Button *handle);
	int button_is_pressed(Button *handle);
	uint8_t button_get_id(Button *handle);
	ButtonState button_get_state(Button *handle);

#ifdef __cplusplus
}
#endif

#endif