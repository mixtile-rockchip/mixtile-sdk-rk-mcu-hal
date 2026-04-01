/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2023 Rockchip Electronics Co., Ltd.
 */

#include "hal_bsp.h"
#include "hal_base.h"
//#include "unity_runner.h"
#include <stdlib.h>

/********************* Private MACRO Definition ******************************/
//#define GPIO_VIRTUAL_MODEL_TEST
//#define PERF_TEST
//#define SOFTIRQ_TEST
//#define SYSTICK_TEST
//#define TIMER_TEST
//#define TIMER_INTMUX_TEST
//#define RPMSG_LINUX_TEST
//#define PWM_TEST

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/************************************************/
/*                                              */
/*                 HW Borad config              */
/*                                              */
/************************************************/

/* TODO: Set Module IOMUX Function Here */

/************************************************/
/*                                              */
/*          GPIO_VIRTUAL_MODEL_TEST             */
/*                                              */
/************************************************/
#ifdef GPIO_VIRTUAL_MODEL_TEST
static void gpio0_exp3_isr(uint32_t irq, void *args)
{
    HAL_GPIO_IRQHandler(GPIO0_EXP3, GPIO_BANK0_EXP3);
}

static HAL_Status c3_call_back(eGPIO_bankId bank, uint32_t pin, void *args)
{
    printf("GPIO0C3 exp callback!\n");

    return HAL_OK;
}

static void gpio_virtual_model_test(void)
{
    uint32_t level;

    /* set pinctrl function */
    HAL_PINCTRL_SetParam(GPIO_BANK0,
                         GPIO_PIN_C3,
                         PIN_CONFIG_MUX_FUNC0);

    /* set pin group configuration */
    HAL_GPIO_EnableVirtualModel(GPIO0);
    HAL_GPIO_SetVirtualModel(GPIO0,
                             GPIO_PIN_A0 | GPIO_PIN_A1 | GPIO_PIN_A2 | GPIO_PIN_A3 |
                             GPIO_PIN_A4 | GPIO_PIN_A5 | GPIO_PIN_A6 | GPIO_PIN_A7 |
                             GPIO_PIN_B0 | GPIO_PIN_B1 | GPIO_PIN_B2 | GPIO_PIN_B3 |
                             GPIO_PIN_B4 | GPIO_PIN_B5 | GPIO_PIN_B6 | GPIO_PIN_B7 |
                             GPIO_PIN_C0 | GPIO_PIN_C1 | GPIO_PIN_C2 |
                             GPIO_PIN_C4 | GPIO_PIN_C5 | GPIO_PIN_C6 | GPIO_PIN_C7 |
                             GPIO_PIN_D0 | GPIO_PIN_D1 | GPIO_PIN_D2 | GPIO_PIN_D3 |
                             GPIO_PIN_D4 | GPIO_PIN_D5 | GPIO_PIN_D6 | GPIO_PIN_D7,
                             GPIO_VIRTUAL_MODEL_OS_A);
    HAL_GPIO_SetVirtualModel(GPIO0,
                             GPIO_PIN_C3,
                             GPIO_VIRTUAL_MODEL_OS_D);

    /* Test GPIO output */
    HAL_GPIO_SetPinDirection(GPIO0_EXP3, GPIO_PIN_C3, GPIO_OUT);
    level = HAL_GPIO_GetPinLevel(GPIO0_EXP3, GPIO_PIN_C3);
    printf("test gpio 0c3 level = %" PRId32 "\n", level);
    HAL_DelayMs(3000);
    HAL_GPIO_SetPinLevel(GPIO0_EXP3, GPIO_PIN_C3, GPIO_HIGH);
    level = HAL_GPIO_GetPinLevel(GPIO0_EXP3, GPIO_PIN_C3);
    printf("test_gpio 0c3 output high level = %" PRId32 "\n", level);
    HAL_DelayMs(3000);
    HAL_GPIO_SetPinLevel(GPIO0_EXP3, GPIO_PIN_C3, GPIO_LOW);
    level = HAL_GPIO_GetPinLevel(GPIO0_EXP3, GPIO_PIN_C3);
    printf("test_gpio 0c3 output low level = %" PRId32 "\n", level);
    HAL_DelayMs(3000);

    /* Test GPIO interrupt */
    HAL_GPIO_SetPinDirection(GPIO0_EXP3, GPIO_PIN_C3, GPIO_IN);
    HAL_NVIC_SetIRQHandler(GPIO0_EXP3_IRQn, gpio0_exp3_isr);
    HAL_IRQ_HANDLER_SetGpioIRQHandler(GPIO_BANK0_EXP3, GPIO_PIN_C3, c3_call_back, NULL);
    HAL_NVIC_EnableIRQ(GPIO0_EXP3_IRQn);
    HAL_GPIO_SetIntType(GPIO0_EXP3, GPIO_PIN_C3, GPIO_INT_TYPE_EDGE_BOTH);
    HAL_GPIO_EnableIRQ(GPIO0_EXP3, GPIO_PIN_C3);
    printf("test gpio exp interrupt ready\n");
}
#endif

/************************************************/
/*                                              */
/*                  PERF_TEST                   */
/*                                              */
/************************************************/
#ifdef PERF_TEST
#include "benchmark.h"

uint32_t g_sum = 0;

static void perf_test(void)
{
    uint32_t loop = 1000, size = 64 * 1024;
    uint32_t *ptr;
    uint32_t time_start, time_end, time_ms;

    printf("Perftest Start:\n");
    benchmark_main();

    printf("memset test start:\n");
    ptr = (uint32_t *)malloc(size);
    if (ptr) {
        time_start = HAL_GetTick();
        for (int i = 0; i < loop; i++) {
            memset(ptr, i, size);
        }
        time_end = HAL_GetTick();
        time_ms = time_end - time_start;
        printf("memset bw=%" PRId32 "KB/s, time_ms=%d\n",
               1000 * (size * loop / 1024) / time_ms, time_ms);

        /* prevent optimization */
        for (int i = 0; i < size / sizeof(uint32_t); i++) {
            g_sum += ptr[i];
        }
        printf("sum=%d\n", g_sum);
        free(ptr);
    }
    printf("memset test end\n");

    printf("Perftest End:\n");
}
#endif

/************************************************/
/*                                              */
/*                SOFTIRQ_TEST                  */
/*                                              */
/************************************************/
#ifdef SOFTIRQ_TEST
static void soft_isr(void)
{
    printf("softirq_test: enter isr\n");
}

static void softirq_test(void)
{
    printf("softirq_test start\n");
    HAL_NVIC_SetIRQHandler(31, soft_isr);
    HAL_NVIC_EnableIRQ(31);

    HAL_DelayMs(4000);
    HAL_NVIC_SetPendingIRQ(31);
}
#endif

/************************************************/
/*                                              */
/*                SYSTICK_TEST                  */
/*                                              */
/************************************************/
#ifdef SYSTICK_TEST

#define SYSTICK_CORE_RATE 396000000 /* BUS M0 396MHz */

static int systick_int_count = 0;
static uint32_t systick_latency_sum = 0;
static uint32_t systick_latency_max = 0;

static void systick_isr(void)
{
    uint32_t count_reload, count;
    uint32_t latency;

    count_reload = SysTick->VAL;
    count = SYSTICK_CORE_RATE / 100 - 1 - count_reload;
    latency = 1000 * count / (SYSTICK_CORE_RATE / 1000000);
    systick_int_count++;
    systick_latency_sum += latency;
    systick_latency_max = systick_latency_max > latency ? systick_latency_max : latency;
    if (systick_int_count == 100) {
        printf("systick_test: latency=%" PRId32 "ns(count=%" PRId32 ")\n", latency, count);
        printf("systick_test: latency avg=%dns,max=%dns\n", systick_latency_sum / systick_int_count, systick_latency_max);
        systick_int_count = 0;
        systick_latency_sum = 0;
        systick_latency_max = 0;
        HAL_SYSTICK_Disable();
    }
}

static void systick_test(void)
{
    printf("softirq_test start\n");
    HAL_NVIC_SetIRQHandler(SysTick_IRQn, systick_isr);
    HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);
    HAL_SYSTICK_CLKSourceConfig(HAL_SYSTICK_CLKSRC_CORE);
    HAL_SYSTICK_Config((SYSTICK_CORE_RATE / 100) - 1);
    HAL_SYSTICK_Enable();
}
#endif

/************************************************/
/*                                              */
/*                  TIMER_TEST                  */
/*                                              */
/************************************************/
#ifdef TIMER_TEST
static int timer_int_count = 0;
static uint32_t latency_sum = 0;
static uint32_t latency_max = 0;
struct TIMER_REG *test_timer = TIMER10;

static void timer_isr(void)
{
    uint32_t count;
    uint32_t latency;

    count = (uint32_t)HAL_TIMER_GetCount(test_timer);
    if (count < 1000000) {
        /* 24M timer: 41.67ns per count */
        latency = count * 41;
        timer_int_count++;
        printf("timer_test: latency=%" PRId32 "ns(count=%" PRId32 ")\n", latency, count);
        latency_sum += latency;
        latency_max = latency_max > latency ? latency_max : latency;
    }

    if (timer_int_count == 100) {
        printf("timer_test: latency avg=%dns,max=%dns\n", latency_sum / timer_int_count, latency_max);
        timer_int_count = 0;
        latency_sum = 0;
        latency_max = 0;
        HAL_TIMER_ClrInt(test_timer);
        HAL_TIMER_Stop_IT(test_timer);
    }

    HAL_TIMER_ClrInt(test_timer);
}

static void timer_test(void)
{
    uint64_t start, end;
    uint32_t count;

    printf("timer_test start\n");
    start = HAL_GetSysTimerCount();
    HAL_DelayUs(1000000);
    end = HAL_GetSysTimerCount();
    count = (uint32_t)(end - start);
    printf("sys_timer 1s count: %" PRId32 "(%lld, %lld)\n", count, start, end);

    HAL_TIMER_Init(test_timer, TIMER_FREE_RUNNING);
    HAL_TIMER_SetCount(test_timer, 2000000000);
    HAL_TIMER_Start(test_timer);
    start = HAL_TIMER_GetCount(test_timer);
    HAL_DelayUs(1000000);
    end = HAL_TIMER_GetCount(test_timer);
    count = (uint32_t)(end - start);
    printf("test_timer 1s count: %" PRId32 "(%lld, %lld)\n", count, start, end);
    HAL_TIMER_Stop(test_timer);

    HAL_NVIC_SetIRQHandler(TIMER10_IRQn, timer_isr);
    HAL_NVIC_EnableIRQ(TIMER10_IRQn);
    printf("timer_test: 1s interrupt start\n");
    HAL_TIMER_Init(test_timer, TIMER_FREE_RUNNING);
    HAL_TIMER_SetCount(test_timer, 24000000);
    HAL_TIMER_Start_IT(test_timer);
}
#endif

/************************************************/
/*                                              */
/*              TIMER_INTMUX_TEST               */
/*                                              */
/************************************************/
#ifdef TIMER_INTMUX_TEST
static int timer_int_count = 0;
static uint32_t latency_sum = 0;
static uint32_t latency_max = 0;
struct TIMER_REG *test_timer = TIMER8;

static void timer_isr(uint32_t irq, void *args)
{
    uint32_t count;
    uint32_t latency;

    count = (uint32_t)HAL_TIMER_GetCount(test_timer);
    /* 24M timer: 41.67ns per count */
    latency = count * 41;
    printf("timer_test: latency=%" PRId32 "ns(count=%" PRId32 ")\n", latency, count);
    timer_int_count++;
    latency_sum += latency;
    latency_max = latency_max > latency ? latency_max : latency;
    if (timer_int_count == 100) {
        printf("timer_test: latency avg=%dns,max=%dns\n", latency_sum / timer_int_count, latency_max);
        timer_int_count = 0;
        latency_sum = 0;
        latency_max = 0;
        HAL_TIMER_ClrInt(test_timer);
        HAL_TIMER_Stop_IT(test_timer);
    }

    HAL_TIMER_ClrInt(test_timer);
}

static void timer_test(void)
{
    uint64_t start, end;
    uint32_t count;

    printf("timer_test start\n");
    start = HAL_GetSysTimerCount();
    HAL_DelayUs(1000000);
    end = HAL_GetSysTimerCount();
    count = (uint32_t)(end - start);
    printf("sys_timer 1s count: %" PRId32 "(%lld, %lld)\n", count, start, end);

    HAL_TIMER_Init(test_timer, TIMER_FREE_RUNNING);
    HAL_TIMER_SetCount(test_timer, 2000000000);
    HAL_TIMER_Start(test_timer);
    start = HAL_TIMER_GetCount(test_timer);
    HAL_DelayUs(1000000);
    end = HAL_TIMER_GetCount(test_timer);
    count = (uint32_t)(end - start);
    printf("test_timer 1s count: %" PRId32 "(%lld, %lld)\n", count, start, end);
    HAL_TIMER_Stop(test_timer);

    HAL_INTMUX_SetIRQHandler(TIMER8_IRQn, timer_isr, NULL);
    HAL_INTMUX_EnableIRQ(TIMER8_IRQn);
    printf("timer_test: 1s interrupt start\n");
    HAL_TIMER_Init(test_timer, TIMER_FREE_RUNNING);
    HAL_TIMER_SetCount(test_timer, 24000000);
    HAL_TIMER_Start_IT(test_timer);
}
#endif

/************************************************/
/*                                              */
/*              RPMSG_LINUX_TEST                */
/*                                              */
/************************************************/
#ifdef RPMSG_LINUX_TEST
#include "rpmsg_lite.h"
#include "rpmsg_ns.h"

// test is CPU0 as master and CPU3 as remote.
#define MASTER_ID   ((uint32_t)0)
#define REMOTE_ID_3 ((uint32_t)3)

// define remote endpoint id for test
#define RPMSG_HAL_REMOTE_TEST3_EPT      0x3003U
#define RPMSG_HAL_REMOTE_TEST_EPT3_NAME "rpmsg-ap3-ch0"

#define RPMSG_HAL_TEST_MSG "Rockchip rpmsg linux test!"

struct rpmsg_block_t {
    uint32_t len;
    uint8_t buffer[496 - 4];
};

struct rpmsg_info_t {
    struct rpmsg_lite_instance *instance;
    struct rpmsg_lite_endpoint *ept;
    uint32_t cb_sta;    // callback status flags
    void * private;
    uint32_t m_ept_id;
};

static void rpmsg_share_mem_check(void)
{
    if ((RPMSG_LINUX_MEM_BASE + RPMSG_LINUX_MEM_SIZE) > RPMSG_LINUX_MEM_END) {
        printf("shared memory size error!\n");
        while (1) {
            ;
        }
    }
}

rpmsg_ns_new_ept_cb rpmsg_ns_cb(uint32_t new_ept, const char *new_ept_name, uint32_t flags, void *user_data)
{
    uint32_t cpu_id;
    char ept_name[RL_NS_NAME_SIZE];

    cpu_id = 3;
    strncpy(ept_name, new_ept_name, RL_NS_NAME_SIZE);
    printf("rpmsg remote: new_ept-0x%" PRIx32 " name-%s\n", new_ept, ept_name);
}

static int32_t remote_ept_cb(void *payload, uint32_t payload_len, uint32_t src, void *priv)
{
    int ret;
    uint32_t cpu_id;
    struct rpmsg_info_t *info = (struct rpmsg_info_t *)priv;
    struct rpmsg_block_t *block = (struct rpmsg_block_t *)info->private;

    cpu_id = 3;
    info->m_ept_id = src;
    block->len = payload_len;
    memcpy(block->buffer, payload, payload_len);
    info->cb_sta = 1;
    printf("rpmsg remote: msg: %s \n", block->buffer);

    return RL_RELEASE;
}

static void rpmsg_linux_test(void)
{
    uint32_t master_id, remote_id, i;
    struct rpmsg_info_t *info;
    struct rpmsg_block_t *block;
    uint32_t ept_flags;
    void *ns_cb_data;

    rpmsg_share_mem_check();
    master_id = MASTER_ID;
    remote_id = 3;
    printf("rpmsg remote: remote core cpu_id-%" PRId32 "\n", remote_id);
    printf("rpmsg remote: shmem_base-0x%" PRIx32 " shmem_end-%" PRIx32 "\n", RPMSG_LINUX_MEM_BASE, RPMSG_LINUX_MEM_END);

    info = malloc(sizeof(struct rpmsg_info_t));
    if (info == NULL) {
        printf("info malloc error!\n");
        while (1) {
            ;
        }
    }
    info->private = malloc(sizeof(struct rpmsg_block_t));
    if (info->private == NULL) {
        printf("info malloc error!\n");
        while (1) {
            ;
        }
    }

    info->instance = rpmsg_lite_remote_init((void *)RPMSG_LINUX_MEM_BASE, RL_PLATFORM_SET_LINK_ID(master_id, remote_id), RL_NO_FLAGS);
    rpmsg_lite_wait_for_link_up(info->instance);
    printf("rpmsg remote: link up! link_id-0x%" PRIx32 "\n", info->instance->link_id);
    rpmsg_ns_bind(info->instance, rpmsg_ns_cb, &ns_cb_data);
    info->cb_sta = 0;
    info->ept = rpmsg_lite_create_ept(info->instance, RPMSG_HAL_REMOTE_TEST3_EPT, remote_ept_cb, info);
    ept_flags = RL_NS_CREATE;
    rpmsg_ns_announce(info->instance, info->ept, RPMSG_HAL_REMOTE_TEST_EPT3_NAME, ept_flags);
    for (i = 0; i < 10; i++) {
        while (1) {
            if (info->cb_sta == 1) {
                info->cb_sta = 0;
                rpmsg_lite_send(info->instance, info->ept, info->m_ept_id, RPMSG_HAL_TEST_MSG, sizeof(RPMSG_HAL_TEST_MSG), RL_BLOCK);
                break;
            }
            __NOP();
        }
    }
}
#endif

/************************************************/
/*                                              */
/*                  PWM_TEST                    */
/*                                              */
/************************************************/
#ifdef PWM_TEST
/* 400k pwm_dclk src */
#define PWM_TABLE_MAX  256
#define PWM_WIDTH_MODE HAL_PWM_WAVE_TABLE_8BITS_WIDTH
/* in nanoseconds */
#define PWM_WAVE_STEP 2500
#define PWM_WAVE_RPT  30

static uint64_t table[256] = {};

static uint32_t hal_pwm1_clk = 24000000;
static uint32_t hal_pwm2_clk = 24000000;
static struct PWM_HANDLE hal_pwm1_handle;
static struct PWM_HANDLE hal_pwm2_handle;
static uint32_t counter_time = 0;

struct HAL_PWM_CONFIG hal_pwm1_ch0_config = {
    .channel = 0,
    .periodNS = 100000,
    .dutyNS = 40000,
    .polarity = true,
    .alignedMode = HAL_PWM_UNALIGNED,
};

struct HAL_PWM_CONFIG hal_pwm1_ch1_config = {
    .channel = 1,
};

struct HAL_PWM_CONFIG hal_pwm1_ch2_config = {
    .channel = 2,
    .periodNS = 100000,
    .dutyNS = 40000,
    .polarity = false,
    .alignedMode = HAL_PWM_LEFT_ALIGNED,
};

struct HAL_PWM_CONFIG hal_pwm1_ch3_config = {
    .channel = 3,
    .periodNS = 100000,
    .dutyNS = 40000,
    .polarity = false,
    .alignedMode = HAL_PWM_LEFT_ALIGNED,
};

struct HAL_PWM_CONFIG hal_pwm1_ch4_config = {
    .channel = 4,
    .periodNS = 640000,
    .dutyNS = 320000,
    .polarity = false,
    .alignedMode = HAL_PWM_UNALIGNED,
};

struct HAL_PWM_CONFIG hal_pwm2_ch0_config = {
    .channel = 0,
};

struct HAL_PWM_CONFIG hal_pwm2_ch1_config = {
    .channel = 1,
    .periodNS = 100000,
    .dutyNS = 20000,
    .polarity = false,
    .alignedMode = HAL_PWM_UNALIGNED,
};

static void pwm1_iomux_config(void)
{
    /* PWM1 chanel0-0B4 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK0, GPIO_PIN_B4, PIN_CONFIG_MUX_FUNC12);

    /* PWM1 chanel1-0B5 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK0, GPIO_PIN_B5, PIN_CONFIG_MUX_FUNC12);

    /* PWM1 chanel2-0B6 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK0, GPIO_PIN_B6, PIN_CONFIG_MUX_FUNC12);

    /* PWM1 chanel3-0C0 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK0, GPIO_PIN_C0, PIN_CONFIG_MUX_FUNC12);

    /* PWM1 chanel4-0B7 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK0, GPIO_PIN_B7, PIN_CONFIG_MUX_FUNC12);
}

static void pwm2_iomux_config(void)
{
    /* PWM2 chanel0-0D3 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK0, GPIO_PIN_D3, PIN_CONFIG_MUX_FUNC12);

    /* PWM2 chanel1-1B3 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK1, GPIO_PIN_B3, PIN_CONFIG_MUX_FUNC12);

    /* PWM2 chanel2-2A0 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK2, GPIO_PIN_A0, PIN_CONFIG_MUX_FUNC14);

    /* PWM2 chanel3-2A1 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK2, GPIO_PIN_A1, PIN_CONFIG_MUX_FUNC14);
}

static HAL_Status pwm_isr(long unsigned int irq, void *args)
{
    struct PWM_HANDLE *pPWM = (struct PWM_HANDLE *)args;
    uint32_t i;

    for (i = 0; i < pPWM->channelNum; i++) {
        HAL_PWM_ChannelIRQHandler(pPWM, i);
        if (pPWM->pChHandle[i].mode == HAL_PWM_CAPTURE) {
            printf("[pwm_test]chanel%d pos cycles = %d and neg cycles = %d\n",
                   i, pPWM->pChHandle[i].result.posCycles, pPWM->pChHandle[i].result.negCycles);
            counter_time++;
            if (counter_time == 20) {
                HAL_PWM_Disable(pPWM, i);
                HAL_PWM_DisableCaptureInt(pPWM, i);
                counter_time = 0;
            }
        }
    }

    return HAL_OK;
}

static void pwm_oneshot_handler(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    printf("[pwm_test]channel%d oneshot mode end\n", channel);
}

static void pwm_wave_config_init(struct PWM_WAVE_CONFIG *wave_config,
                                 struct PWM_WAVE_TABLE *duty_table, uint8_t channel)
{
    int i = 0;

    for (i = 0; i < PWM_TABLE_MAX; i++) {
        table[i] = i * PWM_WAVE_STEP;
    }
    duty_table->data = table;
    duty_table->offset = (channel % 3) * PWM_TABLE_MAX;
    duty_table->len = PWM_TABLE_MAX;

    wave_config->rpt = PWM_WAVE_RPT;

    /* select the 400k clk src */
    wave_config->clkRate = 400000;
    wave_config->dutyTable = duty_table;
    wave_config->periodTable = NULL;
    wave_config->enable = true;
    wave_config->dutyEnable = true;
    wave_config->periodEnable = false;
    wave_config->widthMode = PWM_WIDTH_MODE;
    wave_config->updateMode = HAL_PWM_WAVE_INCREASING_THEN_DECREASING;
    wave_config->dutyMax = (channel % 3 + 1) * PWM_TABLE_MAX - 1;
    wave_config->dutyMin = (channel % 3) * PWM_TABLE_MAX;
    wave_config->periodMax = 0;
    wave_config->periodMin = 0;
    wave_config->offset = 0;
    wave_config->middle = PWM_TABLE_MAX / 2;
    wave_config->maxHold = 3;
    wave_config->minHold = 0;
    wave_config->middleHold = 2;
}

static void pwm_test(void)
{
    struct PWM_WAVE_CONFIG wave_config;
    struct PWM_WAVE_TABLE duty_table;
    uint64_t result;
    uint32_t res;
    uint8_t channel_mask;

    printf("[pwm_test]start:\n");

    HAL_PWM_Init(&hal_pwm1_handle, g_pwm1Dev.pReg, hal_pwm1_clk);
    HAL_PWM_Init(&hal_pwm2_handle, g_pwm2Dev.pReg, hal_pwm2_clk);

    pwm1_iomux_config();
    pwm2_iomux_config();

    /* continous mode */
    HAL_PWM_SetConfig(&hal_pwm1_handle, hal_pwm1_ch0_config.channel, &hal_pwm1_ch0_config);
    HAL_PWM_Enable(&hal_pwm1_handle, hal_pwm1_ch0_config.channel, HAL_PWM_CONTINUOUS);

    HAL_PWM_SetConfig(&hal_pwm2_handle, hal_pwm2_ch1_config.channel, &hal_pwm2_ch1_config);
    HAL_PWM_Enable(&hal_pwm2_handle, hal_pwm2_ch1_config.channel, HAL_PWM_CONTINUOUS);

    /* oneshot mode with global control and channel offset */
    // optional IRQ
    HAL_INTMUX_SetIRQHandler(g_pwm1Dev.irqNum[hal_pwm1_ch2_config.channel], pwm_isr,
                             &hal_pwm1_handle);
    HAL_INTMUX_SetIRQHandler(g_pwm1Dev.irqNum[hal_pwm1_ch3_config.channel], pwm_isr,
                             &hal_pwm1_handle);
    HAL_INTMUX_EnableIRQ(g_pwm1Dev.irqNum[hal_pwm1_ch2_config.channel]);
    HAL_INTMUX_EnableIRQ(g_pwm1Dev.irqNum[hal_pwm1_ch3_config.channel]);

    channel_mask = HAL_BIT(hal_pwm1_ch2_config.channel) |
                   HAL_BIT(hal_pwm1_ch3_config.channel);
    HAL_PWM_GlobalLock(&hal_pwm1_handle, channel_mask);

    HAL_PWM_SetConfig(&hal_pwm1_handle, hal_pwm1_ch2_config.channel, &hal_pwm1_ch2_config);
    HAL_PWM_SetConfig(&hal_pwm1_handle, hal_pwm1_ch3_config.channel, &hal_pwm1_ch3_config);

    HAL_PWM_SetOutputOffset(&hal_pwm1_handle, hal_pwm1_ch2_config.channel, 20000);
    HAL_PWM_SetOutputOffset(&hal_pwm1_handle, hal_pwm1_ch3_config.channel, 40000);

    HAL_PWM_SetOneshot(&hal_pwm1_handle, hal_pwm1_ch2_config.channel, 20);
    HAL_PWM_SetOneshot(&hal_pwm1_handle, hal_pwm1_ch3_config.channel, 20);

    HAL_PWM_SetOneshotIntHandler(&hal_pwm1_handle, hal_pwm1_ch2_config.channel, pwm_oneshot_handler);
    HAL_PWM_SetOneshotIntHandler(&hal_pwm1_handle, hal_pwm1_ch3_config.channel, pwm_oneshot_handler);

    HAL_PWM_Enable(&hal_pwm1_handle, hal_pwm1_ch2_config.channel, HAL_PWM_ONE_SHOT);
    HAL_PWM_Enable(&hal_pwm1_handle, hal_pwm1_ch3_config.channel, HAL_PWM_ONE_SHOT);

    HAL_PWM_GlobalUnlock(&hal_pwm1_handle, channel_mask);

    /* capture mode */
    // optional IRQ
    HAL_INTMUX_SetIRQHandler(g_pwm2Dev.irqNum[hal_pwm2_ch0_config.channel], pwm_isr,
                             &hal_pwm2_handle);
    HAL_INTMUX_EnableIRQ(g_pwm2Dev.irqNum[hal_pwm2_ch0_config.channel]);

    HAL_PWM_EnableCaptureInt(&hal_pwm2_handle, hal_pwm2_ch0_config.channel,
                             HAL_PWM_CAP_LPR_INT | HAL_PWM_CAP_HPR_INT);

    HAL_PWM_Enable(&hal_pwm2_handle, hal_pwm2_ch0_config.channel, HAL_PWM_CAPTURE);

    /* counter */
    HAL_PWM_EnableCounter(&hal_pwm1_handle, hal_pwm1_ch1_config.channel);
    HAL_PWM_Enable(&hal_pwm1_handle, hal_pwm1_ch1_config.channel, HAL_PWM_CAPTURE);
    HAL_DelayMs(100);
    HAL_PWM_DisableCounter(&hal_pwm1_handle, hal_pwm1_ch1_config.channel);
    HAL_PWM_GetCounterRes(&hal_pwm1_handle, hal_pwm1_ch1_config.channel, &result);
    HAL_PWM_ClearCounterRes(&hal_pwm1_handle, hal_pwm1_ch1_config.channel);
    printf("[pwm_test]counter result = %ld\n", result);

    /* frequency meter */
    HAL_PWM_EnableFreqMeter(&hal_pwm1_handle, hal_pwm1_ch1_config.channel, 100);
    HAL_DelayMs(100);
    HAL_PWM_GetFreqMeterRes(&hal_pwm1_handle, hal_pwm1_ch1_config.channel, &res);
    printf("[pwm_test]frequency meter result = %d\n", res);

    /* biphasic counter */
    HAL_PWM_EnableBiphasicCounter(&hal_pwm1_handle, hal_pwm1_ch1_config.channel,
                                  PWM_BIPHASIC_COUNTER_SINGLE_PHASE_INCREASE, 0);
    HAL_DelayMs(100);
    HAL_PWM_GetBiphasicCounterResSync(&hal_pwm1_handle, hal_pwm1_ch1_config.channel, &res);
    HAL_PWM_DisableBiphasicCounter(&hal_pwm1_handle, hal_pwm1_ch1_config.channel);
    printf("[pwm_test]biphasic counter result = %d\n", res);

    /* wave */
    printf("[pwm_test]wave generator breathing light demo enable\n", res);
    pwm_wave_config_init(&wave_config, &duty_table, hal_pwm1_ch4_config.channel);
    HAL_PWM_SetWaveTable(&hal_pwm1_handle, hal_pwm1_ch4_config.channel, wave_config.dutyTable,
                         wave_config.widthMode, wave_config.clkRate);
    HAL_PWM_SetWave(&hal_pwm1_handle, hal_pwm1_ch4_config.channel, &wave_config);
    HAL_PWM_SetConfig(&hal_pwm1_handle, hal_pwm1_ch4_config.channel, &hal_pwm1_ch4_config);
    HAL_PWM_Enable(&hal_pwm1_handle, hal_pwm1_ch4_config.channel, HAL_PWM_CONTINUOUS);

    printf("[pwm_test]end.\n");
}
#endif

void test_demo(void)
{
#ifdef GPIO_VIRTUAL_MODEL_TEST
    gpio_virtual_model_test();
#endif

#ifdef PERF_TEST
    perf_test();
#endif

#ifdef SOFTIRQ_TEST
    softirq_test();
#endif

#ifdef SYSTICK_TEST
    systick_test();
#endif

#ifdef TIMER_TEST
    timer_test();
#endif

#ifdef TIMER_INTMUX_TEST
    timer_test();
#endif

#if defined(RPMSG_LINUX_TEST)
    rpmsg_linux_test();
#endif

#ifdef PWM_TEST
    pwm_test();
#endif
}
