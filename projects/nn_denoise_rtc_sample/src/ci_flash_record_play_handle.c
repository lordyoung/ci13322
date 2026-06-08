
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
#include "ci_flash_record_play_handle.h"
#include "ci_flash_data_info.h"
#include "ci_uart_audio_data_handle.h"
#include "stream_buffer.h"
#include "ci_nvdata_manage.h"
#include "ci13lc_dpmu.h"
#include "voice_module_uart_protocol.h"
#include "ci13lc_gpio.h"
#include "user_msg_deal.h"

// 按键参数配置
#define SINGLE_PRESS_VALID_MIN_TIME_MS 100               //短按最小触发时间-消抖 防毛刺
#define LONG_PRESS_VALID_MIN_TIME_MS  1300               //长按最小触发时间
#define LONG_PRESS_VALID_MAX_TIME_MS  10000              //长按最大触发时间-超过该时间，长按无效(异常处理)
#define DOUBLE_CLICK_TIME_MS 500                         //双击有效的间隔时间
#define UART_SPEEX_FRAME_LEN 43                          //speex编码后每帧长度-----不可修改
#define WRITE_FLASH_SPEEX_SIZE 512                       //读/写Flash一次的字节数(大于43字节的2N次方长度:64 128 256 512....)
#define WRITE_FLASH_SPEEX_NUM (WRITE_FLASH_SPEEX_SIZE / UART_SPEEX_FRAME_LEN)   //读/写Flash一次包含speex压缩包个数-----不可修改
#define WRITE_FLASH_SPEEX_ENCODE_STREAN_SIZE WRITE_FLASH_SPEEX_NUM * UART_SPEEX_FRAME_LEN   //读/写Flash一次包含speex编码数据字节数-----不可修改

uint8_t rtc_flash_record_key_func_status = 1;            //录音功能按键功能状态，如果是下拉，默认配置为0
uint8_t rtc_audio_out_switch_key_func_status = 1;        //音频输出模式切换按键功能状态，如果是下拉，默认配置为0
StreamBufferHandle_t gSpeexEncodeStreamBuffer = NULL;    //Flash接收音频speex编码数据队列
rtc_flash_state_t rtc_flash_state = FLASH_IDLE;          //Flash初始状态 
QueueHandle_t rtc_protocol_msg_recv_queue = NULL;        //电控协议消息接收队列
uint32_t flash_available_offset;
extern bool request_play_flag;                           //解码任务数据请求标志
extern QueueHandle_t gUartRcvSpeexDataQueue;             //解码队列
extern StreamBufferHandle_t gSpeexPlayStreamBuffer;      //hpout播放流

static rtc_flash_record_play_info_t rtc_record_info = {0};
static uint32_t rtc_flash_record_play_info_addr = 0;  //录音播放信息的flash存放地址

//打印当前录音信息
_XIF_ void print_rtc_flash_record_play_info()
{
    mprintf("录音信息：write_index %d, play_index %d, write_addr %x, crc %x\r\n", rtc_record_info.write_index, rtc_record_info.play_index, rtc_record_info.write_addr, rtc_record_info.crc);
    for (int i = 0; i < RECORD_INFO_MAX; i++)
    {
        mprintf("  %d:%d, [%x, %x];", i, rtc_record_info.info[i].available, rtc_record_info.info[i].start_addr, rtc_record_info.info[i].end_addr);
    }
    mprintf("\r\n");
}

//更新录音信息到flash
uint32_t head_cover_addr = 0;
uint32_t head_cover_end_addr = 0;
_XIF_ static void updata_rtc_record_info()
{
    //post_erase_flash(rtc_flash_record_play_info_addr, ERASE_4K);
    uint16_t crc = crc16_ccitt(0, &rtc_record_info, sizeof(rtc_flash_record_play_info_t)-2);
    rtc_record_info.crc = crc;
    post_write_flash(&rtc_record_info, head_cover_addr, sizeof(rtc_flash_record_play_info_t));
    head_cover_addr += sizeof(rtc_flash_record_play_info_t);
    mprintf("record_info updata %x\r\n", head_cover_addr);
    if(head_cover_addr >= head_cover_end_addr-sizeof(rtc_flash_record_play_info_t))
    {
        mprintf(">>>>>>>updata record info end........\r\n");
        head_cover_addr = RECORD_HEAD_INFO_ADDR;
        post_erase_flash(head_cover_addr, ERASE_4K*RECORD_HEAD_INFO_PAGE);
        post_write_flash(&rtc_record_info, head_cover_addr, sizeof(rtc_flash_record_play_info_t));
        head_cover_addr += sizeof(rtc_flash_record_play_info_t);
        mprintf("success %x\r\n", head_cover_addr);
    }
    print_rtc_flash_record_play_info();
}

//每存够4k判断一次是否需要把前一个index存储的录音信息覆盖掉
_XIF_ static void updata_rtc_record_index()
{
    uint8_t next_index;
    if((rtc_record_info.write_index + 1) == RECORD_INFO_MAX)
    {
        for(int i = 0; i < rtc_record_info.write_index; i++)
        {
            if(rtc_record_info.info[i].available == true)
            {
                if(rtc_record_info.write_addr == rtc_record_info.info[i].start_addr)
                {
                    rtc_record_info.info[i].available = false;
                    updata_rtc_record_info();
                    return;
                }
            }
        }
    }
    else
    {
        next_index = rtc_record_info.write_index + 1;
        for(int i = next_index; i < RECORD_INFO_MAX; i++)
        {
            if(rtc_record_info.info[i].available == true)
            {
                if(rtc_record_info.write_addr == rtc_record_info.info[i].start_addr)
                {
                    rtc_record_info.info[i].available = false;
                    updata_rtc_record_info();
                    return;
                }
            }
        }
        for(int i = 0; i < rtc_record_info.write_index; i++)
        {
            if(rtc_record_info.info[i].available == true)
            {
                if(rtc_record_info.write_addr == rtc_record_info.info[i].start_addr)
                {
                    rtc_record_info.info[i].available = false;
                    updata_rtc_record_info();
                    return;
                }
            }
        }
    }
}

static bool record_play_force_stop = false;
static bool pause_record_play = false;
/* 开始录音 */ 
_XIF_ void rtc_key_record_start(void)
{
    mprintf("开始录音 %d...%x\r\n", rtc_record_info.write_index, rtc_record_info.write_addr);
    rtc_record_info.info[rtc_record_info.write_index].available = true; 
    rtc_record_info.info[rtc_record_info.write_index].start_addr = rtc_record_info.write_addr;
    post_erase_flash(rtc_record_info.write_addr, ERASE_4K);    //开始录音4k擦除
    rtc_flash_state = FLASH_START_RECORD;
    pause_record_play = false;
    // play_local_voice_by_id(1000);
}

/* 结束录音 */ 
_XIF_ void rtc_key_record_end(void)
{
    rtc_flash_state = FLASH_IDLE;
    xStreamBufferReset(gSpeexEncodeStreamBuffer);   //清除录音剩余不足一包数据，防止合并进下个录音
    rtc_record_info.info[rtc_record_info.write_index].end_addr = rtc_record_info.write_addr;
    rtc_record_info.write_index ++;
    if(rtc_record_info.write_index == RECORD_INFO_MAX)
        rtc_record_info.write_index = 0;
    if(rtc_record_info.write_addr % ERASE_4K != 0)
        rtc_record_info.write_addr = rtc_record_info.write_addr - (rtc_record_info.write_addr % ERASE_4K) + ERASE_4K;   //结束地址,4k对齐
    updata_rtc_record_info();
    // play_local_voice_by_id(1000);
}

//暂停录音
_XIF_ void rtc_key_record_pause()
{
    mprintf("暂停录音\r\n");
    pause_record_play = true;
}

_XIF_ void rtc_key_record_resume()
{
    mprintf("恢复录音\r\n");
    pause_record_play =- false;
}
_XIF_ void rtc_key_record_play_stop(void)
{
    record_play_force_stop = true;
    //vTaskDelay(pdMS_TO_TICKS(200));
}

/* 播放下一录音 */ 
_XIF_ void rtc_key_record_play_next(void)
{
    //rtc_key_record_play_stop();
    bool get_play_index_success = false;
    rtc_record_info.play_index ++;
    if(rtc_record_info.play_index==RECORD_INFO_MAX)
    {
        rtc_record_info.play_index = 0;
        if(rtc_record_info.info[0].available == true)
        {
            get_play_index_success = true;
        }
        else
            rtc_record_info.play_index ++;
    }
    if(!get_play_index_success)
    {
        for(int i = rtc_record_info.play_index; i < RECORD_INFO_MAX; i++)
        {
            if(rtc_record_info.info[i].available == true)
            {
                rtc_record_info.play_index = i;
                get_play_index_success = true;
                break;
            }
        }
    }
    if(!get_play_index_success)
    {
        for(int i = 0; i < rtc_record_info.play_index; i++)
        {
            if(rtc_record_info.info[i].available == true)
            {
                rtc_record_info.play_index = i;
                get_play_index_success = true;
                break;
            }
        }
    }
    if(!get_play_index_success)
    {
        rtc_record_info.play_index = 0;
        mprintf("当前没有录音可供播放...\r\n");
        return;
    }
    rtc_flash_state = FLASH_START_PLAY_RECORD;
    updata_rtc_record_info();
}

/* 播放上一录音 */ 
_XIF_ void rtc_key_record_play_previous(void)
{
    //rtc_key_record_play_stop();
    bool get_play_index_success = false;
    if(rtc_record_info.play_index==0)
    {
        rtc_record_info.play_index = RECORD_INFO_MAX-1;
        if(rtc_record_info.info[rtc_record_info.play_index].available == true)
        {
            get_play_index_success = true;
        }
        else
            rtc_record_info.play_index --;
    }
    else
        rtc_record_info.play_index --;
    if(!get_play_index_success)
    {
        for(int i = rtc_record_info.play_index; i >= 0; i--)
        {
            if(rtc_record_info.info[i].available == true)
            {
                rtc_record_info.play_index = i;
                get_play_index_success = true;
                break;
            }
        }
    }
    if(!get_play_index_success)
    {
        for(int i = RECORD_INFO_MAX; i > rtc_record_info.play_index; i--)
        {
            if(rtc_record_info.info[i].available == true)
            {
                rtc_record_info.play_index = i;
                get_play_index_success = true;
                break;
            }
        }
    }
    if(!get_play_index_success)
    {
        rtc_record_info.play_index = 0;
        mprintf("当前没有录音可供播放...\r\n");
        return;
    }
    rtc_flash_state = FLASH_START_PLAY_RECORD;
    updata_rtc_record_info();
}

bool rtc_play_local_flag = false;
uint16_t local_play_id;
uint32_t flash_addr_start;
uint32_t flash_addr_end;
//播放内置speex压缩后的提示音
_XIF_ void rtc_play_local_voice_by_id(uint16_t id)
{
    rtc_play_local_flag = true;
    partition_table_t * partition_table = get_partition_table();
    uint32_t offset = partition_table->voice_offset;
    uint16_t toatl_local_play_number = 0;
    post_read_flash((char *)&toatl_local_play_number, offset, sizeof(uint16_t));
    mprintf("toatl_local_play_number %x %d\r\n",offset, toatl_local_play_number);
    offset += sizeof(uint16_t);
    for(int i = 0; i < toatl_local_play_number; i++)
    {
        post_read_flash((char *)&local_play_id, offset, sizeof(uint16_t));
        offset += sizeof(uint16_t);
        if(local_play_id == id)
        {
            post_read_flash((char *)&flash_addr_start, offset, sizeof(uint32_t));
            flash_addr_start += partition_table->voice_offset;
            offset += sizeof(uint32_t);
            post_read_flash(&flash_addr_end, offset, sizeof(uint32_t));
            flash_addr_end += flash_addr_start;
            flash_addr_start += 12;
            break;
        }
        else
            offset += 2*sizeof(uint32_t);
    }
    mprintf("find local play id %d, %x %x....",local_play_id, flash_addr_start, flash_addr_end);
    rtc_flash_state = FLASH_START_PLAY_RECORD;
}

_XIF_ void rtc_record_cmd_deal(uint8_t cmd)
{
    switch (cmd)
    {
    case 1:     //开始录音
        rtc_key_record_start();
        break;
    case 2:     //结束录音
        rtc_key_record_end();
        break;
    case 3:     //播放下一个录音
        rtc_key_record_play_next();
        break;
    case 4:     //播放上一个录音
        rtc_key_record_play_previous();
        break;
    case 5:     //
        rtc_key_record_play_next();
        break;
    case 6:     //结束播放
        rtc_key_record_play_stop();
        break;
    case 7:     //暂停录音
        rtc_key_record_pause();
        break;
    case 8:     //结束暂停录音
        rtc_key_record_resume();
        break;
    case 0x60 ... 0xDF:
        rtc_play_local_voice_by_id(cmd);
        break;
    default:
        break;
    }
}

_XIF_ void vox_deal_by_protocol(char *p_data)
{
    bool vox_flag = 0;
    int vox_id = 0;
    vox_voice_by_recv_protocol(p_data,&vox_id);
    // mprintf("vox_id = %x..\r\n",vox_id);
    if(vox_id >= 0)
    {
        extern short ci_agc_get_vox_val();
        vox_flag = ci_agc_get_vox_val();
        if(vox_flag)
        {
            vox_id = 1;
        }
        else{
            vox_id = 0;
        }
        //发送协议
        vox_voice_send_protocol(vox_id);
    }
}
_XIF_ void vox_deal(void)
{
    extern short ci_agc_get_vox_val();
    static bool vox_flag = 0;
    if(vox_flag != ci_agc_get_vox_val())
    {
        vox_flag = !vox_flag;
        if(vox_flag == 1)
        {
            mprintf("vox 开...\r\n");
        }
        else
        {
            mprintf("vox 关...\r\n");
        }
        gpio_set_output_level_single(RTC_FLASH_VOX_FUNC_GPIO_BASE, RTC_FLASH_VOX_FUNC_GPIO_PIN, !vox_flag);           // 输出电平
        //发送协议
        #if MSG_COM_USE_UART_EN
        vmup_send_agc_vox_val(vox_flag);
        #endif
    }
}

_XIF_ void vox_set(uint8_t type, uint16_t data)
{
    switch (type)
    {
    case 1:     
        mprintf("设置vox唤醒阈值： %d\r\n", data);
        break;
    case 2:     
        mprintf("设置vox启动延迟： %d\r\n", data);
        break;
    case 3:     
        mprintf("设置vox休眠延迟： %d\r\n", data);
        break;
    }
}

_XIF_ void rtc_test_task(void)
{
    vTaskDelay(pdMS_TO_TICKS(5000));
    com_msg_data_t send_packet;
    send_packet.msg_type = 0;
    send_packet.msg_cmd = 2;
    while(1)
    {
        //rtc_key_record_start();
        send_packet.msg_data[1] = 1;
        if (xQueueSend(rtc_protocol_msg_recv_queue, &send_packet, 0) == pdFALSE)
            mprintf("----rtc_protocol_msg_recv_queue send err------\n");
        vTaskDelay(pdMS_TO_TICKS(25000));
        send_packet.msg_data[1] = 2;
        if (xQueueSend(rtc_protocol_msg_recv_queue, &send_packet, 0) == pdFALSE)
            mprintf("----rtc_protocol_msg_recv_queue send err------\n");
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
//录音数据读写flash
_XIF_ void rtc_flash_task(void)
{
    int32_t stream_aviable_len = 0;
    int8_t speex_encode_buf[WRITE_FLASH_SPEEX_SIZE] = {0};
    int8_t speex_tmp[UART_SPEEX_FRAME_LEN] = {0};
    gSpeexEncodeStreamBuffer = xStreamBufferCreate(WRITE_FLASH_SPEEX_ENCODE_STREAN_SIZE * 2, WRITE_FLASH_SPEEX_ENCODE_STREAN_SIZE);
    if (gSpeexEncodeStreamBuffer == NULL)
    {
        mprintf("gSpeexEncodeStreamBuffer create error...-%s %d\r\n",__FUNCTION__, __LINE__);
        // 处理错误情况
    }

    
    #if CUSTOMER_PROTOCOL_CLK_GPIO_DEFAULT  //引脚电平协议
    uint8_t rtc_protocol_com_msg_data = 0;
    rtc_protocol_msg_recv_queue = xQueueCreate(5, sizeof(uint8_t));
    #else
    #if MSG_COM_USE_UART_EN     //串口协议
    com_msg_data_t rtc_protocol_com_msg_data = {0};
    rtc_protocol_msg_recv_queue = xQueueCreate(5, sizeof(com_msg_data_t));
    #endif
    #endif
    if (rtc_protocol_msg_recv_queue == NULL)
    {
        mprintf("rtc_protocol_msg_recv_queue create fail\r\n");
    }

    #if VOX_1_AGC_0 || VOX_1_AGC_1      //vox检测到人声 输出高电平
     scu_set_device_gate((unsigned int)PA, ENABLE);        // 开启PB时钟
    dpmu_set_io_reuse(RTC_FLASH_VOX_FUNC_GPIO, FIRST_FUNCTION);               // 设置引脚功能复用为GPIO
    dpmu_set_io_direction(RTC_FLASH_VOX_FUNC_GPIO, DPMU_IO_DIRECTION_OUTPUT); // 设置引脚功能为输出模式
    dpmu_set_io_pull(RTC_FLASH_VOX_FUNC_GPIO, DPMU_IO_PULL_DISABLE);          // 设置关闭上下拉
    gpio_set_output_mode(RTC_FLASH_VOX_FUNC_GPIO_BASE, RTC_FLASH_VOX_FUNC_GPIO_PIN);                      // GPIO的pin脚配置成输出模式 
    gpio_set_output_level_single(RTC_FLASH_VOX_FUNC_GPIO_BASE, RTC_FLASH_VOX_FUNC_GPIO_PIN, 1); 
    
    #endif
    while (1)
    {
        switch (rtc_flash_state)
        {
            case FLASH_IDLE:
            break;

            case FLASH_START_RECORD:    //开始录音
                stream_aviable_len = xStreamBufferBytesAvailable(gSpeexEncodeStreamBuffer);
                if (stream_aviable_len >= WRITE_FLASH_SPEEX_ENCODE_STREAN_SIZE)
                {                    
                    memset(speex_encode_buf, 0, sizeof(speex_encode_buf));
                    int rx_size = xStreamBufferReceive(gSpeexEncodeStreamBuffer, speex_encode_buf, WRITE_FLASH_SPEEX_ENCODE_STREAN_SIZE, portMAX_DELAY);
                    if (rx_size != WRITE_FLASH_SPEEX_ENCODE_STREAN_SIZE)
                    {
                        mprintf("gSpeexEncodeStreamBuffer rcv error...-%s %d\r\n",__FUNCTION__, __LINE__);
                    }
                    else
                    {
                        if(pause_record_play)
                            break;
                        // mprintf("flash_write_addr=%x...\r\n",rtc_flash_record_play_info.cur_flash_write_addr);
                        if(RETURN_ERR == post_write_flash(speex_encode_buf, rtc_record_info.write_addr, WRITE_FLASH_SPEEX_SIZE))
                            mprintf("gSpeexEncodeStreamBuffer flash写入失败-%s %d\r\n",__FUNCTION__, __LINE__);
                        rtc_record_info.write_addr += WRITE_FLASH_SPEEX_SIZE;  //指向下包数据写入地址
                        if(rtc_record_info.write_addr % ERASE_4K == 0)
                        {
                            if(rtc_record_info.write_addr == RECORD_HEAD_INFO_ADDR)
                            {
                                mprintf("录音到了flash结尾,自动结束录音...\r\n");
                                rtc_key_record_end();
                                rtc_record_info.write_addr = flash_available_offset;
                                updata_rtc_record_info();
                                rtc_key_record_start();
                            }
                            else
                            {
                                updata_rtc_record_index();
                                if(RETURN_OK != post_erase_flash(rtc_record_info.write_addr, ERASE_4K))
                                    mprintf("4k flash erase fail...-%s %d\r\n",__FUNCTION__, __LINE__);
                            }
                            
                            
                        }
                    }
                }

                break;

            case FLASH_START_PLAY_RECORD:       //开始播放音频
                request_play_flag = true;
                record_play_force_stop = false;
                uint8_t record_play_index;
                uint32_t record_play_out_addr, record_play_out_end_addr;
                if(rtc_play_local_flag == true)
                {
                    record_play_out_addr = flash_addr_start;
                    record_play_out_end_addr = flash_addr_end;
                    mprintf("播放本地提示音 %d :%x, %x\r\n",local_play_id, record_play_out_addr, record_play_out_end_addr);
                    while (record_play_out_addr < record_play_out_end_addr)  //一直拿去数据
                    {
                        while (1)
                        {
                            if(request_play_flag)
                            {  
                                if(RETURN_ERR == post_read_flash(speex_tmp, record_play_out_addr, UART_SPEEX_FRAME_LEN))
                                    mprintf("gSpeexEncodeStreamBuffer flash读取失败...-%s %d\r\n",__FUNCTION__, __LINE__);
                                if (xQueueSend(gUartRcvSpeexDataQueue, speex_tmp, 10) == pdFALSE)
                                    mprintf("----gUartRcvSpeexDataQueue send err------\n");
                                vTaskDelay(pdMS_TO_TICKS(15));     //防丢数据
                                break;
                            }
                            else
                            {
                                vTaskDelay(pdMS_TO_TICKS(1));     //防丢数据
                            }
                        }
                        //mprintf("flash_out_offset=%x\r\n",record_play_out_addr);
                        record_play_out_addr += UART_SPEEX_FRAME_LEN;     //指向下包数据读取地址
                        if(record_play_force_stop == true)
                            break;
                    }
                    //mprintf("play get falsh data end %x %x....\r\n", record_play_out_addr, record_play_out_end_addr);
                    
/*                     post_read_flash(speex_encode_buf, record_play_out_addr,UART_SPEEX_FRAME_LEN*10);
                    for(int i = 0; i < (record_play_out_end_addr-record_play_out_addr); i++)
                        mprintf(" %x", speex_encode_buf[i]); */
                }
                else
                {
                    record_play_index = rtc_record_info.play_index;
                    record_play_out_addr = rtc_record_info.info[record_play_index].start_addr;
                    record_play_out_end_addr = rtc_record_info.info[record_play_index].end_addr;
                    mprintf("播放录音 %d :%x, %x\r\n", record_play_index, record_play_out_addr, record_play_out_end_addr);
                    while (record_play_out_addr <= record_play_out_end_addr)  //一直拿去数据
                    {
                        if(RETURN_ERR == post_read_flash(speex_encode_buf, record_play_out_addr, WRITE_FLASH_SPEEX_SIZE))
                            mprintf("gSpeexEncodeStreamBuffer flash读取失败...-%s %d\r\n",__FUNCTION__, __LINE__);
                        for(size_t j = 0; j < WRITE_FLASH_SPEEX_NUM; j++)
                        {
                            while (1)
                            {
                                if(request_play_flag)
                                {
                                    memcpy(&speex_tmp, &speex_encode_buf[UART_SPEEX_FRAME_LEN * j], UART_SPEEX_FRAME_LEN);
                                    if(speex_tmp[0] == 0x2a)    //有效数据,编码后有效音频数据长度为42字节
                                    {
                                        if (xQueueSend(gUartRcvSpeexDataQueue, speex_tmp, 10) == pdFALSE)
                                            mprintf("----gUartRcvSpeexDataQueue send err------\n");
                                        vTaskDelay(pdMS_TO_TICKS(15));     //防丢数据
                                    }
                                    break;
                                }
                                else
                                {
                                    vTaskDelay(pdMS_TO_TICKS(1));     //防丢数据
                                }
                            }
                            if(record_play_force_stop == true)
                                break;
                        }
                        //mprintf("flash_out_offset=%x\r\n",record_play_out_addr);
                        record_play_out_addr += WRITE_FLASH_SPEEX_SIZE;     //指向下包数据读取地址
                        if(record_play_force_stop == true)
                            break;
                    }
                }
                
                while (1)
                {
                    #if USE_PRE_RSLT_AUDIO_SWITCH_KEY_ENABLE
                    extern uint8_t rtc_audio_out_switch_key_func_status;
                    if(!rtc_audio_out_switch_key_func_status)   //按键按下语音串口输出
                    {
                        if(uxQueueSpacesAvailable(gUartRcvSpeexDataQueue) >= RCV_SPEEX_DECODE_LEN)  //解码队列长度
                        {
                            rtc_flash_state = FLASH_IDLE;
                            mprintf("播放 结束\r\n");
                            break;
                        }
                    }
                    else
                    #endif
                    {       //语音喇叭输出
                        if(rtc_play_local_flag == true)
                        {
                            if(xStreamBufferBytesAvailable(gSpeexPlayStreamBuffer) <= ORIGIN_PCM_FRAME_LEN)  //16k单通道录音，数据小于128，则播放完成
                            {
                                vTaskDelay(pdMS_TO_TICKS(15));     //延时等待播放结束
                                xStreamBufferReset(gSpeexPlayStreamBuffer);     //清除不足一帧未播放的音频数据
                                rtc_flash_state = FLASH_IDLE;
                                mprintf("播放提示音结束\r\n");
                                break;
                            }
                            //mprintf("xStreamBufferBytesAvailable %d\r\n", xStreamBufferBytesAvailable(gSpeexPlayStreamBuffer));
                        }
                        else 
                        {
                            if(xStreamBufferBytesAvailable(gSpeexPlayStreamBuffer) <= ORIGIN_PCM_FRAME_LEN / 4)  //8k单通道录音，数据小于128，则播放完成
                            {
                                xStreamBufferReset(gSpeexPlayStreamBuffer);     //清除不足一帧未播放的音频数据
                                rtc_flash_state = FLASH_IDLE;
                                mprintf("播放录音结束\r\n");
                                break;
                            }
                        }
                       
                    }
                    vTaskDelay(pdMS_TO_TICKS(1));     //延时等待播放结束
                }
                rtc_play_local_flag = false;
                break;

            case FLASH_END_START_RECORD:
                break;

            default:
                mprintf("rtc flash 状态错误-%s %d\r\n",__FUNCTION__, __LINE__);
                break;
        }

        #if MSG_COM_USE_UART_EN || CUSTOMER_PROTOCOL_CLK_GPIO_DEFAULT
        if(pdPASS == xQueueReceive(rtc_protocol_msg_recv_queue, &rtc_protocol_com_msg_data, 0))
        {
            # if 0
            #if CUSTOMER_PROTOCOL_CLK_GPIO_DEFAULT
            mprintf("协议数据 = %x..\r\n",rtc_protocol_com_msg_data);
            rtc_record_cmd_deal(rtc_protocol_com_msg_data);
            #else
            if(rtc_protocol_com_msg_data.msg_cmd == 1)      //播报本地提示音接口
            {
                uint16_t play_id = (rtc_protocol_com_msg_data.msg_data[0]<<8) + rtc_protocol_com_msg_data.msg_data[1];
                play_id += 127;
                mprintf("play_id = %x..\r\n",play_id);
                rtc_play_local_voice_by_id(play_id);
            }
            else if(rtc_protocol_com_msg_data.msg_cmd == 2)    //录音接口
            {
                rtc_record_cmd_deal(rtc_protocol_com_msg_data.msg_data[1]);
            }
            else if(rtc_protocol_com_msg_data.msg_cmd == 3)    //vox设置接口
            {
                vox_set(rtc_protocol_com_msg_data.msg_seq, (rtc_protocol_com_msg_data.msg_data[0]<<8) + rtc_protocol_com_msg_data.msg_data[1]);
            }
            #endif
            #else
            // 录音及录音播报功能
            #if RTC_PLAY_VOICE_BY_UART_ENABLE
                int play_id = -1;
                play_voice_by_recv_protocol(rtc_protocol_com_msg_data.msg_data, &play_id);
                if(play_id >= 0)rtc_play_local_voice_by_id(play_id);
            #endif
            // 录音及录音播报功能
            #if RTC_RECORD_PLAY_VOICE_ENABLE
                int voc_id = 0;
                record_play_by_recv_protocol(rtc_protocol_com_msg_data.msg_data, &voc_id);
                rtc_record_cmd_deal(voc_id);
            #endif
             // 语音检测功能协议处理
            #if RTC_VOX_ENABLE
            vox_deal_by_protocol(rtc_protocol_com_msg_data.msg_data);
            #endif
            #endif
        }
        #endif

        #if VOX_1_AGC_0 || VOX_1_AGC_1
        // vox_deal();
        #endif

        vTaskDelay(pdMS_TO_TICKS(10));

    }
}

_XIF_ void rtc_record_data_init(uint32_t addr)
{
    rtc_record_info.play_index = 0;
    rtc_record_info.write_index = 0;
    rtc_record_info.write_addr = addr;
    for(int i = 0; i < RECORD_INFO_MAX; i++)
    {
        rtc_record_info.info[i].available = false;
    }
}

_XIF_ void rtc_record_task_init(void)
{
    //获取可用flash起始地址及大小
    partition_table_t * partition_table = get_partition_table();
    flash_available_offset = ((partition_table->user_file_size + ERASE_4K - 1) / ERASE_4K) * ERASE_4K + partition_table->user_file_offset;
    mprintf("flash_available_offset=%x \r\n",flash_available_offset);
    uint32_t tmp = partition_table->nv_data_offset - ERASE_4K*RECORD_HEAD_INFO_PAGE;
    CI_ASSERT(tmp > RECORD_HEAD_INFO_ADDR, "\n");
    head_cover_end_addr = RECORD_HEAD_INFO_ADDR + ERASE_4K*RECORD_HEAD_INFO_PAGE;
    //nv data记录该设备是否第一次使用
    if (CINV_OPER_SUCCESS != cinv_item_read(NVDATA_ID_RTC_FLASH_EFUSE_INFO, sizeof(int8_t), NULL, NULL))
    {
        cinv_item_ret_t cinv_item_ret = cinv_item_init(NVDATA_ID_RTC_FLASH_EFUSE_INFO, sizeof(record_info_t),NULL);
        mprintf("RTC_FLASH_EFUSE_INFO cinv_item_read failed \r\n");
        vTaskDelay(pdMS_TO_TICKS(AUDIO_IN_BUFFER_NUM * 16));    //等待rtc_voice_tmp_buffer播报缓冲
        post_erase_flash(RECORD_HEAD_INFO_ADDR, ERASE_4K*RECORD_HEAD_INFO_PAGE);
        rtc_record_data_init(flash_available_offset);
        head_cover_addr = RECORD_HEAD_INFO_ADDR;
        updata_rtc_record_info(); 
        print_rtc_flash_record_play_info();
    }else
    {
        mprintf("RTC_FLASH_EFUSE_INFO cinv_item_read success \r\n");
        uint32_t total_record_number = ERASE_4K*RECORD_HEAD_INFO_PAGE/sizeof(rtc_flash_record_play_info_t);
        mprintf("start find recnet record number %d\r\n", total_record_number);
        for(int i = 0; i < total_record_number; i++)
        {
            post_read_flash(&rtc_record_info, RECORD_HEAD_INFO_ADDR+i*sizeof(rtc_flash_record_play_info_t), sizeof(rtc_flash_record_play_info_t));
            if(rtc_record_info.write_addr == 0xffffffff) //没有信息了
            {
                post_read_flash(&rtc_record_info, RECORD_HEAD_INFO_ADDR+(i-1)*sizeof(rtc_flash_record_play_info_t), sizeof(rtc_flash_record_play_info_t));
                head_cover_addr = RECORD_HEAD_INFO_ADDR + i*sizeof(rtc_flash_record_play_info_t);
                mprintf("find recnet record number %d  %x\r\n", i, head_cover_addr);
                break;
            }
            uint16_t crc = crc16_ccitt(0, &rtc_record_info, sizeof(rtc_flash_record_play_info_t)-2);
            if(rtc_record_info.crc != crc)
            {
                post_erase_flash(RECORD_HEAD_INFO_ADDR, ERASE_4K*RECORD_HEAD_INFO_PAGE);
                if(i == 0)
                    rtc_record_data_init(flash_available_offset);
                else
                    post_read_flash(&rtc_record_info, RECORD_HEAD_INFO_ADDR+(i-1)*sizeof(rtc_flash_record_play_info_t), sizeof(rtc_flash_record_play_info_t));
                head_cover_addr = RECORD_HEAD_INFO_ADDR;
                mprintf("crc error ,find recnet record number %d  %x\r\n", i, head_cover_addr);
                updata_rtc_record_info(); 
                break;
            }
        }
        print_rtc_flash_record_play_info();
    }

    //mprintf("init rtc_record_info write_index %d ,addr %x\r\n", rtc_record_info.write_index, rtc_record_info.write_addr);
/*     if(rtc_flash_record_play_info.cur_flash_write_addr % ERASE_4K != 0) //处理当前写地址未4k对齐的异常情况
    {
        uint32_t fix_addr = (rtc_flash_record_play_info.cur_flash_write_addr / ERASE_4K) * ERASE_4K;
        mprintf("cur_flash_write_addr地址未4k对齐异常处理...%x ,%x\r\n", rtc_flash_record_play_info.cur_flash_write_addr, fix_addr);
        rtc_flash_record_play_info.cur_flash_write_addr = fix_addr;
    } */

    //读写flash与检测按键任务
    xTaskCreate(rtc_flash_task,"rtc_flash_task", 512 + (WRITE_FLASH_SPEEX_NUM*UART_SPEEX_FRAME_LEN) / 4 , NULL, 4, NULL);
    #if TEST_RECORD
    xTaskCreate(rtc_test_task,"rtc_test_task", 256, NULL, 4, NULL);
    #endif
    // xTaskCreate(rtc_key_task,"rtc_key_task", 250, NULL, 4, NULL);
}








