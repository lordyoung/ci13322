/**/
#ifndef __USER_CONFIG_H__
#define __USER_CONFIG_H__

#define CI_CHIP_TYPE                13322

#define BOARD_CONFIG_FILE           "CI-F32XGT01D-V10.h" 

//**系统主时钟频率配置
#define MAIN_FREQUENCY              215000000            // 主频率配置



#define CONFIG_CI_LOG_UART          HAL_UART0_BASE        //配置log输出使用的串口。

#define MSG_COM_USE_UART_EN         0//20240430 1    //0,关闭语音模块通信协议。1,开启语音模块通信协议。
#define UART_PROTOCOL_NUMBER        HAL_UART1_BASE       // 语音模块协议使用的串口HAL_UART0_BASE ~ HAL_UART2_BASE
#define UART_PROTOCOL_BAUDRATE      UART_BaudRate9600    // 语音模块协议使用的串口波特率。
#define UART_PROTOCOL_VER           255   //串口协议版本号，1：一代协议，2：二代协议，255：平台生成协议(只有发送没有接收)

#define RTC_EQ_UART_PORT            UART_PROTOCOL_NUMBER     //通话降噪EQ等参数配置使用的串口-默认使用PA7(TX1) PB0(RX1)，如需修改，请改板级配置

//**语音识别配置
#define USE_SEPARATE_WAKEUP_EN      1 //是否使用独立的唤醒词模型。1:是 0:否。
#define DEFAULT_MODEL_GROUP_ID      1 //模型ID,用于指定上电启动时,默认进入的语言模型。通常0为
                                      //命令词模型，1为唤醒词模型。

#if (!USE_SEPARATE_WAKEUP_EN)
#undef DEFAULT_MODEL_GROUP_ID
#define DEFAULT_MODEL_GROUP_ID      0
#endif


//**语音播报配置
#define PLAY_WELCOME_EN             1   //是否在启动时播放开机提示音。1:是 0:否。
#define PLAY_ENTER_WAKEUP_EN        1   //是否在唤醒时播放提示音。1:是 0:否。
#define PLAY_EXIT_WAKEUP_EN         1   //是否在切换到只监听唤词状态时播放提示音。1:是 0:否。
#define PLAY_OTHER_CMD_EN           1   //是否在识别到命令词时播放提示音。1:是 0:否。
#define ADAPTIVE_THRESHOLD          0
#define ASR_SKIP_FRAME_CONFIG       0
#define EXIT_WAKEUP_TIME            15000 //*退出唤醒超时时间,单位毫秒。超过此配置指定的时间长度
                                          //内没有识别到任何命令词，就会切换到只监听唤词状态。*/

//**播放器配置
#define AUDIO_PLAYER_ENABLE         0   //是否使用音频播放器。0:不启用,1:启用。不需要播放功能时，关闭此功能可以节省空间。
#define PLAYER_CONTROL_PA           0   //是否由播放器控制音频功放开关。0:功放常开，1:在需要播放时才打开功放，但每次播放可能增加一点延迟。

#define VOLUME_MAX                  7   //设置音量调节的上限值，对应硬件支持的最大音量。
#define VOLUME_MIN                  1   //设置音量调节的下限值，对应最小音量。
#define VOLUME_DEFAULT              5   //设置音量调节的默认值。

#if AUDIO_PLAYER_ENABLE
#define USE_PROMPT_DECODER          1   //播放器是否支持prompt解码器
#define USE_MP3_DECODER             0   //为1时加入mp3解码器
#define AUDIO_PLAY_SUPPT_MP3_PROMPT 1   //播放器是否开启mp3提示音，1:是 0:否。
#endif  // AUDIO_PLAYER_ENABLE

#define USE_DENOISE_MODULE          0   //使用降噪模块:1开启，0关闭


//通话降噪相关
#define NO_ASR_FLOW                1             //不可修改
#define USE_DENOISE_NN_RTC                  1    //不可修改
#define INNER_CODEC_AUDIO_IN_USE_RESAMPLE   0    //不可修改
#define USE_AHS_MODULE             0        //使用啸叫抑制模块:1开启，0关闭
#define VOX_0_AGC_1                0        //关闭声音触发检测、使用自动增益控制
#define VOX_1_AGC_0                0        //使用声音触发检测、关闭自动增益控制
#define VOX_1_AGC_1                1        //使用声音触发检测、自动增益控制
#if VOX_0_AGC_1 || VOX_1_AGC_0 || VOX_1_AGC_1
#define USE_AGC_MODULE             1        //不可修改
#endif

#define USE_DRC_MODULE             1//20260514 0        //使用动态范围压缩模块:1开启，0关闭
#define USE_EQ_MODULE              1         //使用均衡器算法模块:1开启，0关闭


#define USE_IIS0_OUT_PRE_RSLT_AUDIO 	      1//20240430 0   //通话降噪的结果通过IIS0输出-采音
#define USE_IIS0_AUDIO_IN_SPEAKER_OUT         0   //IIS0采音通过SPEAKER输出,和USE_HP_OUT_PRE_RSLT_AUDIO互斥
#define USE_IIS0_AUDIO_IN_SPEAKER_OUT_MODE    0   //1-slave   0-master,语音芯片默认做主
#define USE_HP_OUT_PRE_RSLT_AUDIO             0//20240430 1   //通话降噪的结果通过HPOUT输出
#define SYS_BOOT_AUDIO_DATA_PREPROCESS        0   //开机音频数据预处理-通话降噪工程专用
#define SYS_BOOT_READ_EQ_DRC_FROM_NV          1   //开机自动从nv读数据，如果NV中没有存数据，则默认加载代码中固定写入的参数
#define USE_RECORD_IIS_HPOUT_FREQ_INDEX       1   //录音/iis采音/HPOUT 频率设置 0:8K 1:16K
#define USE_UART_SEND_PRE_RSLT_AUDIO          0//20240430 1    //是否使用UART将语音数据送出
#define USE_FLASH_RECORD_PLAY_ENABLE          0//20240430 1   //是否使用FLASH录音播放功能

#if USE_FLASH_RECORD_PLAY_ENABLE
#define USE_HP_OUT_PRE_RSLT_AUDIO             0 //20240430 1   //通话降噪的结果通过HPOUT输出
#define IF_16K_DOWNSAMPLE_TO_8K               1   //音频16K降8K输出-录音使用
#define USE_UART_SEND_SPEEX_ENABLE            1   //串口发送数据经过speex压缩使能
#define USE_UART_RCV_PLAY_SPEEX_ENABLE        1   //串口接收数据经过speex解压并播放使能
#define USE_PRE_RSLT_AUDIO_SWITCH_KEY_ENABLE  0   //音频喇叭/串口两种输出方式切换按键使能
#endif

#if USE_UART_SEND_PRE_RSLT_AUDIO || USE_PRE_RSLT_AUDIO_SWITCH_KEY_ENABLE
#define UART_PRE_RSLT_AUDIO_TX_NUMBER         HAL_UART2_BASE         //通过串口输出音频数据串口号
#define UART_PRE_RSLT_AUDIO_TX_BAUDRATE       (UART_BaudRate1M)       //通过串口输出音频数据波特率

#define UART_PRE_RSLT_AUDIO_RX_NUMBER         (HAL_UART1_BASE)        //通过串口输入音频数据串口号
#define UART_PRE_RSLT_AUDIO_RX_BAUDRATE       (UART_BaudRate1M)       //通过串口输入音频数据波特率
#endif

//内部codec ALC的最大增益
#define INNER_CODEC_ALC_MAX_GAIN            INNER_CODEC_ALC_PGA_MAX_GAIN_28_5dB//20260516 restore max for 1m far-field, ALC auto-levels close range
//通话降噪hp输出音量调节
#define RTC_HPOUT_DEFAULT_VOL               80

/*通话降噪输出降噪前，还是降噪后的数据*/
#define RTC_OUT_IS_VIA_DENOISE              1// 0：降噪之前的数据，1：降噪之后的数据

#define RTC_MIC_LEFT_RIGHT_CHOOSE           0//1：可以选择声音来自左MIC，还是右MIC 0：数据只来自于左MIC
#if USE_AEC_MODULE
#define RTC_MIC_LEFT_RIGHT_CHOOSE           0
#endif

#if RTC_MIC_LEFT_RIGHT_CHOOSE
#define HOST_CODEC_CHA_NUM  2
#endif


/*上下行通道的选择，默认PA5，高电平左声道输出，低电平右声道输出*/
/*注意 RTC_MIC_LEFT_RIGHT_CHOOSE  改为1*/
#define RTC_UPLINK_SWITCH_GPIO_DEFAULT      0 //1 ENABLE，0 DISABLE
#define RTC_UPLINK_SWITCH_GPIO_BASE         PA
#define RTC_UPLINK_SWITCH_GPIO              PA5
#define RTC_UPLINK_SWITCH_GPIO_PIN          pin_5
#define RTC_UPLINK_SWITCH_GPIO_IRQ          PA_IRQn

///tag7-insert-denoise_switch-start
//denoise_switch
/*降噪功能开关，默认PA6，高电平开降噪，低电平关降噪*/ 
#define RTC_DENOISE_FUNC_GPIO_DEFAULT       1 //1 ENABLE，0 DISABLE
#define RTC_DENOISE_FUNC_GPIO_BASE          PA
#define RTC_DENOISE_FUNC_GPIO               PA6
#define RTC_DENOISE_FUNC_GPIO_PIN           pin_6
#define RTC_DENOISE_FUNC_GPIO_IRQ           PA_IRQn


/* VOX功能按键：有声音PB1输出低，没声音输出高 */
// #define RTC_FLASH_VOX_FUNC_GPIO_DEFAULT      0  //1 ENABLE，0 DISABLE   
#define RTC_FLASH_VOX_FUNC_GPIO_BASE         PB
#define RTC_FLASH_VOX_FUNC_GPIO              PB1
#define RTC_FLASH_VOX_FUNC_GPIO_PIN          pin_1
#define RTC_FLASH_VOX_FUNC_GPIO_IRQ          PB_IRQn

#if USE_AHS_MODULE && USE_AEC_MODULE
#error "AHS AEC can't use togher\n"
#endif
#if USE_IIS0_AUDIO_IN_SPEAKER_OUT&&USE_HP_OUT_PRE_RSLT_AUDIO
#error "iis0 out hp out can't use togher\n"
#endif

#if MSG_COM_USE_UART_EN
// 通过串口播报制定音频开关，1：开启；0：关闭
#define RTC_PLAY_VOICE_BY_UART_ENABLE       1
// 录音及录音播报功能开关，1：开启；0：关闭
#define RTC_RECORD_PLAY_VOICE_ENABLE        1
// 语音检测功能开关，1：开启；0：关闭
#define RTC_VOX_ENABLE                      1
#endif
//1500000：低灵敏度  100000：中灵敏度  50000：高灵敏度
#define RTC_VOX_SENSITIVITY                 100000


#endif /* _USER_CONFIG_H_ */
