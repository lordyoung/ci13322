#include <string.h>
#include "ci_alg_malloc.h"
#include "ci_assert.h"
#include "FreeRTOS.h"


#define DENOISE_MP3_SHARE_BUF_SIZE 34*1024 
static void *denoise_mp3_buffer_basic = NULL;
static void *denoise_buffer_temp = NULL;
static void *mp3_buffer_temp = NULL;

//nn denoise/mp3
void denoise_mp3_share_buffer_init(void)
{
    mprintf("denoise_mp3_share_buffer_init ...\r\n");
#if USE_DENOISE_NN_RTC || AUDIO_PLAYER_ENABLE
    if (denoise_mp3_buffer_basic == NULL)
    {
        denoise_mp3_buffer_basic = ci_algbuf_calloc(DENOISE_MP3_SHARE_BUF_SIZE, 1);
    }
    CI_ASSERT(denoise_mp3_buffer_basic,"\n");
    denoise_buffer_temp = denoise_mp3_buffer_basic;
    mp3_buffer_temp = denoise_mp3_buffer_basic;
    memset(denoise_mp3_buffer_basic, 0, DENOISE_MP3_SHARE_BUF_SIZE);
#endif
}
void denoise_mp3_share_buffer_memset(void)
{
#if USE_DENOISE_NN_RTC || AUDIO_PLAYER_ENABLE
    CI_ASSERT(denoise_mp3_buffer_basic,"\n");
    memset(denoise_mp3_buffer_basic, 0, DENOISE_MP3_SHARE_BUF_SIZE);
#endif

}
void *denoise_buffer_malloc(size_t size_of_byte)
{
    void *pv = NULL;
    CI_ASSERT(size_of_byte,"\n");
    if(size_of_byte % 4)
    {
        size_of_byte = (size_of_byte/4 + 1) * 4;
    }
#if USE_DENOISE_NN_RTC
    mprintf("denoise_buffer_malloc ...\r\n");
    pv = denoise_buffer_temp;
    denoise_buffer_temp  = (void*)((uint32_t)denoise_buffer_temp + (uint32_t)size_of_byte);
    uint32_t buffer_end_addr = denoise_mp3_buffer_basic + DENOISE_MP3_SHARE_BUF_SIZE;
    CI_ASSERT((denoise_buffer_temp < buffer_end_addr),"\n");
    mprintf("denoise_buffer_malloc : %x %d\n",denoise_buffer_temp, size_of_byte);
#else
    pv=  ci_algbuf_malloc(size_of_byte);
#endif
    return pv;
}
void *denoise_buffer_calloc(size_t size_in_byte, size_t size_of_byte)
{
    int calloc_size = size_in_byte * size_of_byte;
    CI_ASSERT(calloc_size,"\n");
    if(calloc_size % 4)
    {
        calloc_size = (calloc_size/4 + 1) * 4;
    }
    void *pv = NULL;
#if USE_DENOISE_NN_RTC
    mprintf("denoise_buffer_calloc ...\r\n");
    pv = denoise_buffer_temp;
    denoise_buffer_temp  = (void*)((uint32_t)denoise_buffer_temp + (uint32_t)calloc_size);
    uint32_t buffer_end_addr = denoise_mp3_buffer_basic + DENOISE_MP3_SHARE_BUF_SIZE;
    CI_ASSERT((denoise_buffer_temp < buffer_end_addr),"\n");
    mprintf("denoise_buffer_calloc : %x  %d\n",denoise_buffer_temp, calloc_size);
    memset(pv, 0, calloc_size);
#else
    pv=  ci_algbuf_calloc(calloc_size, 1);
#endif
    return pv;
}

void denoise_buffer_free(void *buf)
{
#if USE_DENOISE_NN_RTC
    denoise_buffer_temp = denoise_mp3_buffer_basic;
#else
    if(buf)
    {
        ci_algbuf_free(buf);
        buf = NULL;
    }     
#endif
}
//mp3
void *mp3_buffer_malloc(size_t size_of_byte)
{
    void *pv = NULL;
    mprintf("mp3_buffer_malloc ...\r\n");
    pv = mp3_buffer_temp;
    CI_ASSERT(size_of_byte,"\n");
    if(size_of_byte % 4)
    {
        size_of_byte = (size_of_byte/4 + 1) * 4;
    }
#if AUDIO_PLAYER_ENABLE
    mp3_buffer_temp  = (void*)((uint32_t)mp3_buffer_temp + (uint32_t)size_of_byte);
    uint32_t buffer_end_addr = denoise_mp3_buffer_basic + DENOISE_MP3_SHARE_BUF_SIZE;
    CI_ASSERT((mp3_buffer_temp < buffer_end_addr),"\n");
    mprintf("mp3_buffer_temp : %x  %d\n",mp3_buffer_temp, size_of_byte);
#else
    pv=  ci_algbuf_malloc(size_of_byte);    
#endif
    return pv;
}
void *mp3_buffer_calloc(size_t size_in_byte, size_t size_of_byte)
{
    int calloc_size = size_in_byte * size_of_byte;
    mprintf("mp3_buffer_calloc ...\r\n");
    CI_ASSERT(calloc_size,"\n");
    if(calloc_size % 4)
    {
        calloc_size = (calloc_size/4 + 1) * 4;
    }
    void *pv = NULL;
#if AUDIO_PLAYER_ENABLE
    pv = mp3_buffer_temp;
    mp3_buffer_temp  = (void*)((uint32_t)mp3_buffer_temp + (uint32_t)calloc_size);
    uint32_t buffer_end_addr = denoise_mp3_buffer_basic + DENOISE_MP3_SHARE_BUF_SIZE;
    CI_ASSERT((mp3_buffer_temp < buffer_end_addr),"\n");
    mprintf("mp3_buffer_calloc : %x  %d\n",mp3_buffer_temp, calloc_size);
    memset(pv, 0, calloc_size);
#else
    pv=  ci_algbuf_calloc(calloc_size, 1);
#endif
    return pv;
}

void mp3_buffer_free(void *buf)
{
#if AUDIO_PLAYER_ENABLE
    mp3_buffer_temp = denoise_mp3_buffer_basic;
#else
    if(buf)
    {
        ci_algbuf_free(buf);
        buf = NULL;
    }
#endif
}




static uint32_t alg_calloc_size = 0;
uint32_t get_alg_calloc_size(void)
{
    return alg_calloc_size;
}

void *ci_algbuf_calloc(size_t size_in_byte, size_t size_of_byte)
{
    void *addr;
    alg_calloc_size += size_in_byte * size_of_byte;
    
    //addr = pvPortCalloc(size_in_byte, size_of_byte);
    #if 1
    addr = (void *)pvPortMalloc(size_in_byte * size_of_byte);
    #else
    addr = (void *)malloc(size_in_byte * size_of_byte);
    #endif

    CI_ASSERT(addr,"\n");
    
    memset(addr, 0, size_in_byte * size_of_byte);
    return addr;
}

static uint32_t alg_malloc_size = 0;
uint32_t get_alg_malloc_size(void)
{
    return alg_malloc_size;
}

void *ci_algbuf_malloc(size_t size_in_byte)
{
    void *addr;
    alg_malloc_size += size_in_byte;
    #if 1
    addr = (void *)pvPortMalloc(size_in_byte);
    #else
    addr = (void *)malloc(size_in_byte);
    #endif

    CI_ASSERT(addr,"\n");
    return addr;
}

void ci_algbuf_free(void *buf)
{
    CI_ASSERT(buf,"\n");
    #if 1
    vPortFree(buf);
    #else
    free( buf );
    #endif
}
