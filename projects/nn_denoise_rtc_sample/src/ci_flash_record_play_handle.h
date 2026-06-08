#ifndef __CI_FLASH_RECORD_PLAY_HANDLE_H__
#define __CI_FLASH_RECORD_PLAY_HANDLE_H__

#include <stdio.h>
#include <malloc.h>
#include "FreeRTOS.h"
#include "task.h"
#include "sdk_default_config.h"
#include "user_config.h"
#include "queue.h"
#include "ci_log.h"

#define RECORD_INFO_MAX                   20
#define ERASE_4K                          (4 * 1024)
#define RECORD_HEAD_INFO_PAGE             10
#define RECORD_HEAD_INFO_ADDR             0x1F0000
typedef enum 
{
    KEY_STATE_IDLE,
    KEY_STATE_PRESSED,
    KEY_STATE_WAIT_DOUBLE,
    KEY_STATE_WAIT_RELEASE,
} KeyState;

typedef struct 
{
    KeyState state;
    uint32_t press_time;
    uint32_t release_time;
    bool key_pressed;
} KeyDetector;


typedef enum
{
    FLASH_IDLE = 0,           //空闲状态
    FLASH_START_RECORD,       //开始录音
    FLASH_END_RECORD,         //结束录音
    FLASH_START_PLAY_RECORD,  //开始播放录音
    FLASH_END_START_RECORD,   //结束播放录音
} rtc_flash_state_t;

#pragma pack(1)
typedef struct
{                               //录音数据：[record_start_addr,record_end_addr)
    uint8_t available;        //是否存在录音信息
    uint32_t start_addr; //录音数据开始地址(包含该录音数据)
    uint32_t end_addr;   //录音数据结束地址(不包含该录音数据)
} record_info_t;

typedef struct
{
    uint8_t write_index;     //记录写的id
    uint8_t play_index;      //记录播放录音ID
    uint32_t write_addr;     //当前写flash地址
    record_info_t info[RECORD_INFO_MAX];      //录音开始和结束flash地址信息
    uint16_t crc;
} rtc_flash_record_play_info_t;
#pragma pack()
extern rtc_flash_state_t rtc_flash_state;        //Flash状态

#endif  //__CI_FLASH_RECORD_PLAY_HANDLE_H__