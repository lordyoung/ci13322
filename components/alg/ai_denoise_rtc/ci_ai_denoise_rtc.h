#ifndef CI_AI_DENOISE_RTC_H
#define CI_AI_DENOISE_RTC_H
#endif

#include <stdio.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct 
{
    void* handle;
    float* fft_in;
    float* fft_out;
}ci_denoise_nn_cmpt_info_t;

#define PRINT_MODEL_DP  0
//模型层数索引
typedef enum 
{
    LAYER_ALG_INPUT = 1,
	LAYER_ALG_CONV1,
	LAYER_ALG_CONV2,
	LAYER_ALG_CONV3,
	LAYER_ALG_CONV4,
	LAYER_ALG_CONV5,
	LAYER_ALG_BIG_RU_FW,
	LAYER_ALG_BIG_RU_BW,
	LAYER_ALG_DENSE1,
    LAYER_ALG_SILSTM, 
    LAYER_ALG_DENSE2, 
    LAYER_ALG_DCONV1, 
    LAYER_ALG_DCONV2, 
    LAYER_ALG_DCONV3, 
    LAYER_ALG_DCONV4, 
    LAYER_ALG_DCONV5, 
    LAYER_ALG_DCONV6, 
	LAYER_ALG_BN_AF,  
    //LAYER_ALG_ILNE,   
    LAYER_ALG_PRELUE1,
    LAYER_ALG_PRELUE2,
    LAYER_ALG_PRELUE3,
    LAYER_ALG_PRELUE4,
    LAYER_ALG_PRELUE5,
    LAYER_ALG_DPRNN_ILN1,
    LAYER_ALG_DPRNN_ILN2,
    LAYER_ALG_PRELUE6,
    LAYER_ALG_PRELUE7,
    LAYER_ALG_PRELUE8,
    LAYER_ALG_PRELUE9,
}ci_layer_alg_index;

//可以进行GPU加速参数从flash读取模型参数大小和地址
#define ALG_INPUTBN_SIZE   6168 
#define ALG_CONV1_SIZE     448
#define ALG_CONV2_SIZE     3200
#define ALG_CONV3_SIZE     3584
#define ALG_CONV4_SIZE     3584
#define ALG_CONV5_SIZE     5376  
#define ALG_BIG_RU_FW_SIZE 5760
#define ALG_BIG_RU_BW_SIZE 5760
#define ALG_DENSE1_SIZE    2688
#define ALG_SILSTM_SIZE    15552
#define ALG_DENSE2_SIZE    2688
#define ALG_DCONV1_SIZE    9728
#define ALG_DCONV2_SIZE    6656
#define ALG_DCONV3_SIZE    6656
#define ALG_DCONV4_SIZE    3328
#define ALG_DCONV5_SIZE    368
#define ALG_DCONV6_SIZE    2240

#define ALG_DNN_IMAGE_BASE_ADDR     0x50000000 + g_nn_model_addr + 1296     //g_nn_model_addr该变量一定要定义，模型的起始地址
#define ALG_CONV1_BASE_ADDR         ALG_DNN_IMAGE_BASE_ADDR + ALG_INPUTBN_SIZE
#define ALG_CONV2_BASE_ADDR         ALG_CONV1_BASE_ADDR  + ALG_CONV1_SIZE
#define ALG_CONV3_BASE_ADDR         ALG_CONV2_BASE_ADDR  + ALG_CONV2_SIZE
#define ALG_CONV4_BASE_ADDR         ALG_CONV3_BASE_ADDR  + ALG_CONV3_SIZE  
#define ALG_CONV5_BASE_ADDR         ALG_CONV4_BASE_ADDR  + ALG_CONV4_SIZE  
#define ALG_BIG_RU_FW_BASE_ADDR     ALG_CONV5_BASE_ADDR  + ALG_CONV5_SIZE
#define ALG_BIG_RU_BW_BASE_ADDR     ALG_BIG_RU_FW_BASE_ADDR  +  ALG_BIG_RU_FW_SIZE
#define ALG_DENSE1_BASE_ADDR        ALG_BIG_RU_BW_BASE_ADDR  +  ALG_BIG_RU_BW_SIZE
#define ALG_SILSTM_BASE_ADDR        ALG_DENSE1_BASE_ADDR  +  ALG_DENSE1_SIZE
#define ALG_DENSE2_BASE_ADDR        ALG_SILSTM_BASE_ADDR  +  ALG_SILSTM_SIZE
#define ALG_DCONV1_BASE_ADDR        ALG_DENSE2_BASE_ADDR  +  ALG_DENSE2_SIZE
#define ALG_DCONV2_BASE_ADDR        ALG_DCONV1_BASE_ADDR  +  ALG_DCONV1_SIZE
#define ALG_DCONV3_BASE_ADDR        ALG_DCONV2_BASE_ADDR  +  ALG_DCONV2_SIZE
#define ALG_DCONV4_BASE_ADDR        ALG_DCONV3_BASE_ADDR  +  ALG_DCONV3_SIZE
#define ALG_DCONV5_BASE_ADDR        ALG_DCONV4_BASE_ADDR  +  ALG_DCONV4_SIZE
#define ALG_DCONV6_BASE_ADDR        ALG_DCONV5_BASE_ADDR  +  ALG_DCONV5_SIZE
//不能进行GPU加速参数从falsh读取大小+地址
#define ALG_BN_AF_SIZE         12336/2
//#define ALG_ILNE_SIZE          12336/2
#define ALG_PRELUE1_SIZE       32
#define ALG_PRELUE2_SIZE       32
#define ALG_PRELUE3_SIZE       32
#define ALG_PRELUE4_SIZE       64
#define ALG_PRELUE5_SIZE       64
#define ALG_DPRNN_ILN1_SIZE    136
#define ALG_DPRNN_ILN2_SIZE    136
#define ALG_PRELUE6_SIZE       64
#define ALG_PRELUE7_SIZE       32
#define ALG_PRELUE8_SIZE       32
#define ALG_PRELUE9_SIZE       32

#define ALG_BN_AF_DCONV6_BASE_ADDR  ALG_DCONV6_BASE_ADDR  +  ALG_DCONV6_SIZE
//#define ALG_ILN_BASE_ADDR           ALG_BN_AF_DCONV6_BASE_ADDR  + ALG_BN_AF_SIZE 
#define ALG_PRELUE1_BASE_ADDR       ALG_BN_AF_DCONV6_BASE_ADDR  +   ALG_BN_AF_SIZE
#define ALG_PRELUE2_BASE_ADDR       ALG_PRELUE1_BASE_ADDR  +  ALG_PRELUE1_SIZE
#define ALG_PRELUE3_BASE_ADDR       ALG_PRELUE2_BASE_ADDR  +  ALG_PRELUE2_SIZE
#define ALG_PRELUE4_BASE_ADDR       ALG_PRELUE3_BASE_ADDR  +  ALG_PRELUE3_SIZE
#define ALG_PRELUE5_BASE_ADDR       ALG_PRELUE4_BASE_ADDR  +  ALG_PRELUE4_SIZE
#define ALG_DPRNN_ILN1_BASE_ADDR    ALG_PRELUE5_BASE_ADDR  +  ALG_PRELUE5_SIZE 
#define ALG_DPRNN_ILN2_BASE_ADDR    ALG_DPRNN_ILN1_BASE_ADDR  +  ALG_DPRNN_ILN1_SIZE 
#define ALG_PRELUE6_BASE_ADDR       ALG_DPRNN_ILN2_BASE_ADDR  +  ALG_DPRNN_ILN2_SIZE 
#define ALG_PRELUE7_BASE_ADDR       ALG_PRELUE6_BASE_ADDR  +  ALG_PRELUE6_SIZE 
#define ALG_PRELUE8_BASE_ADDR       ALG_PRELUE7_BASE_ADDR  +  ALG_PRELUE7_SIZE 
#define ALG_PRELUE9_BASE_ADDR       ALG_PRELUE8_BASE_ADDR  +  ALG_PRELUE8_SIZE    


#define IN_CHANNEL_MULTI_CONV_KERNEL_MIN_LEN  20      //输入通道x卷积核最小长度为20，固定

typedef struct InstantNormLayer{
   int8_t* gamma;
   int8_t* beta;
   float* gamma_dqt;
   float* beta_dqt;
}InstantNormLayer;

typedef struct InputnormLayer{
   float* w;
   float* b;
}InputnormLayer;
typedef struct ConvLayer{
	int inchannel;    //输入通道
	int outchannel;   //输出通道
	int indime;
	int outdime;
	int kernel;
	int strid;
	int padding;
}ConvLayer;
typedef struct PreluLayer{
	float* alpha;
	int channels;
}PreluLayer;

typedef struct DeConvLayer {
	int inch;
	int outch;
	int dckernel;
	int dcstrid;
	int indime;  
}DeConvLayer;

typedef struct
{
    uint8_t buffer_num;
    uint8_t layer_num_of_model;
    unsigned short size;
}ci_rtc_model_load_info;

typedef struct
{
    int16_t* conv_out1;
    int16_t* conv_out2;
    int16_t* conv_out3;
    int16_t* conv_out4;
    int16_t* h_state;
    float* conv_out5;
    float* deconv_out;
    float* intra_out;
    uint32_t denoise_nn_model_w;
}rtc_para;


void denoise_nn_model_load_done_cb(void);
int ci_ai_denoise_processing(void *handle, void *wrapfft_audio_t);
#ifdef __cplusplus
}
#endif


