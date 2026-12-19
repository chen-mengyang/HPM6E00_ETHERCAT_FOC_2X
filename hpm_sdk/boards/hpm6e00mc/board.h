/*
 * Copyright (c) 2024 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef _HPM_BOARD_H
#define _HPM_BOARD_H
#include <stdio.h>
#include "hpm_common.h"
#include "hpm_soc.h"
#include "hpm_soc_feature.h"
#include "hpm_clock_drv.h"
#include "hpm_lobs_drv.h"
#include "hpm_trgm_drv.h"
#include "pinmux.h"
#if !defined(CONFIG_NDEBUG_CONSOLE) || !CONFIG_NDEBUG_CONSOLE
#include "hpm_debug_console.h"
#endif

#define BOARD_NAME          "hpm6e00mc"
#define BOARD_UF2_SIGNATURE (0x0A4D5048UL)
#define BOARD_CPU_FREQ      (600000000UL)

#define SEC_CORE_IMG_START CORE1_ILM_LOCAL_BASE

#ifndef BOARD_RUNNING_CORE
#define BOARD_RUNNING_CORE HPM_CORE0
#endif


/* nor flash section */
#define BOARD_FLASH_BASE_ADDRESS (0x80000000UL)
#define BOARD_FLASH_SIZE         (16 * SIZE_1MB)

/* dma section */
#define BOARD_APP_XDMA      HPM_XDMA
#define BOARD_APP_HDMA      HPM_HDMA
#define BOARD_APP_XDMA_IRQ  IRQn_XDMA
#define BOARD_APP_HDMA_IRQ  IRQn_HDMA
#define BOARD_APP_DMAMUX    HPM_DMAMUX
#define TEST_DMA_CONTROLLER HPM_XDMA
#define TEST_DMA_IRQ        IRQn_XDMA

/* Flash section */
#define BOARD_APP_XPI_NOR_XPI_BASE     (HPM_XPI0)
#define BOARD_APP_XPI_NOR_CFG_OPT_HDR  (0xfcf90001U)
#define BOARD_APP_XPI_NOR_CFG_OPT_OPT0 (0x00000005U)
#define BOARD_APP_XPI_NOR_CFG_OPT_OPT1 (0x00001000U)


/* CAN section */
#define BOARD_APP_CAN_BASE HPM_MCAN0
#define BOARD_APP_CAN_IRQn IRQn_MCAN0

/*
 * timer for board delay
 */
#define BOARD_DELAY_TIMER          (HPM_GPTMR3)
#define BOARD_DELAY_TIMER_CH       0
#define BOARD_DELAY_TIMER_CLK_NAME (clock_gptmr3)

#define BOARD_CALLBACK_TIMER          (HPM_GPTMR3)
#define BOARD_CALLBACK_TIMER_CH       1
#define BOARD_CALLBACK_TIMER_IRQ      IRQn_GPTMR3
#define BOARD_CALLBACK_TIMER_CLK_NAME (clock_gptmr3)

/* LED */
#define BOARD_LED_M0_GPIO_CTRL  HPM_GPIO0
#define BOARD_LED_M0_GPIO_INDEX GPIO_DI_GPIOB
#define BOARD_LED_M0_GPIO_PIN   8

#define BOARD_LED_M1_GPIO_CTRL  HPM_GPIO0
#define BOARD_LED_M1_GPIO_INDEX GPIO_DI_GPIOC
#define BOARD_LED_M1_GPIO_PIN   27

#define BOARD_LED_ERR_GPIO_CTRL  HPM_GPIO0
#define BOARD_LED_ERR_GPIO_INDEX GPIO_DI_GPIOB
#define BOARD_LED_ERR_GPIO_PIN   24

#define BOARD_LED_RUN_GPIO_CTRL  HPM_GPIO0
#define BOARD_LED_RUN_GPIO_INDEX GPIO_DI_GPIOE
#define BOARD_LED_RUN_GPIO_PIN   0

#define BOARD_LED_SYS_GPIO_CTRL  HPM_GPIO0
#define BOARD_LED_SYS_GPIO_INDEX GPIO_DI_GPIOC
#define BOARD_LED_SYS_GPIO_PIN   28

#define BOARD_LED_LINK_M0_GPIO_CTRL  HPM_GPIO0
#define BOARD_LED_LINK_M0_GPIO_INDEX GPIO_DI_GPIOB
#define BOARD_LED_LINK_M0_GPIO_PIN   25

#define BOARD_LED_LINK_M1_GPIO_CTRL  HPM_GPIO0
#define BOARD_LED_LINK_M1_GPIO_INDEX GPIO_DI_GPIOE
#define BOARD_LED_LINK_M1_GPIO_PIN   1

#define BOARD_LED_OFF_LEVEL  0
#define BOARD_LED_ON_LEVEL   1

///* MOTOR */
//#define BOARD_MOTOR0_CLK_NAME clock_mot0
//#define BOARD_MOTOR1_CLK_NAME clock_mot1

/*BLDC PWM */
#define BOARD_BLDC0_PWM_CLOCK_NAME   clock_pwm0
#define BOARD_BLDC0_PWM              HPM_PWM0
#define BOARD_BLDC0_UH_PWM_OUTPIN   (pwm_channel_0)
#define BOARD_BLDC0_UL_PWM_OUTPIN   (pwm_channel_1)
#define BOARD_BLDC0_VH_PWM_OUTPIN   (pwm_channel_2)
#define BOARD_BLDC0_VL_PWM_OUTPIN   (pwm_channel_3)
#define BOARD_BLDC0_WH_PWM_OUTPIN   (pwm_channel_4)
#define BOARD_BLDC0_WL_PWM_OUTPIN   (pwm_channel_5)
#define BOARD_BLDC0_PWM_TRGM         HPM_TRGM0
#define BOARD_BLDC0_APP_PWM_IRQ      IRQn_PWM0
#define BOARD_BLDC0_PWM_CMP_INDEX_0  (0U)
#define BOARD_BLDC0_PWM_CMP_INDEX_1  (1U)
#define BOARD_BLDC0_PWM_CMP_INDEX_2  (2U)
#define BOARD_BLDC0_PWM_CMP_INDEX_3  (3U)
#define BOARD_BLDC0_PWM_CMP_INDEX_4  (4U)
#define BOARD_BLDC0_PWM_CMP_INDEX_5  (5U)
#define BOARD_BLDC0_PWM_CMP_INDEX_6  (6U)
#define BOARD_BLDC0_PWM_CMP_INDEX_7  (7U)
#define BOARD_BLDC0_PWM_CMP_TRIG_CMP (16U)

#define BOARD_BLDC1_PWM_CLOCK_NAME   clock_pwm1
#define BOARD_BLDC1_PWM              HPM_PWM1
#define BOARD_BLDC1_UH_PWM_OUTPIN   (pwm_channel_0)
#define BOARD_BLDC1_UL_PWM_OUTPIN   (pwm_channel_1)
#define BOARD_BLDC1_VH_PWM_OUTPIN   (pwm_channel_2)
#define BOARD_BLDC1_VL_PWM_OUTPIN   (pwm_channel_3)
#define BOARD_BLDC1_WH_PWM_OUTPIN   (pwm_channel_4)
#define BOARD_BLDC1_WL_PWM_OUTPIN   (pwm_channel_5)
#define BOARD_BLDC1_PWM_TRGM         HPM_TRGM0
#define BOARD_BLDC1_APP_PWM_IRQ      IRQn_PWM1
#define BOARD_BLDC1_PWM_CMP_INDEX_0  (0U)
#define BOARD_BLDC1_PWM_CMP_INDEX_1  (1U)
#define BOARD_BLDC1_PWM_CMP_INDEX_2  (2U)
#define BOARD_BLDC1_PWM_CMP_INDEX_3  (3U)
#define BOARD_BLDC1_PWM_CMP_INDEX_4  (4U)
#define BOARD_BLDC1_PWM_CMP_INDEX_5  (5U)
#define BOARD_BLDC1_PWM_CMP_INDEX_6  (6U)
#define BOARD_BLDC1_PWM_CMP_INDEX_7  (7U)
#define BOARD_BLDC1_PWM_CMP_TRIG_CMP (16U)

/* BLDC ADC
 * 电流采样按本板网表（U2 球号 -> HPM6E00DSV08 BGA289 表），每个 PF pin 同时
 * 支持 ADC0_INxx 与 ADC1_INxx，由 ADC 实例选择。硬件 FOC 的 VSC 固定
 * a_sel=adc0 / b_sel=adc1，且 TRGM 矩阵把 from_adc0->VSC_ADC0、
 * from_adc1->VSC_ADC1，故 U 相必须接 ADC0、V 相必须接 ADC1（仅通道号不同）：
 *   M0: PF09(IU)=ADC0_IN09, PF10(IV)=ADC1_IN01, PF08(IBUS)=ADC0_IN10
 *   M1: PF12(IU)=ADC0_IN05, PF13(IV)=ADC1_IN04, PF11(IBUS)=ADC0_IN00
 * W 相无采样电阻，由软件重构，CH_W 不参与采样。
 */
#define BOARD_BLDC0_ADC_MODULE    ADCX_MODULE_ADC16
#define BOARD_BLDC0_ADC_U_BASE    HPM_ADC0
#define BOARD_BLDC0_ADC_V_BASE    HPM_ADC1
#define BOARD_BLDC0_ADC_W_BASE    HPM_ADC2
#define BOARD_BLDC0_ADC_TRIG_FLAG adc16_event_trig_complete

#define BOARD_BLDC0_ADC_CH_U                   (9U)
#define BOARD_BLDC0_ADC_CH_V                   (1U)
#define BOARD_BLDC0_ADC_CH_W                   (11U)
#define BOARD_BLDC0_ADC_IRQn                   IRQn_ADC0
#define BOARD_BLDC0_ADC_PMT_DMA_SIZE_IN_4BYTES (ADC_SOC_PMT_MAX_DMA_BUFF_LEN_IN_4BYTES)
#define BOARD_BLDC0_ADC_TRG                    ADC16_CONFIG_TRG0A
#define BOARD_BLDC0_ADC_PREEMPT_TRIG_LEN       (1U)
#define BOARD_BLDC0_PWM_TRIG_OUT_CHN           (0U)
#define BOARD_BLDC0_DMA_MUX_SRC                HPM_DMA_SRC_MOT_0
#define BOARD_BLDC0_DMA_CHN                    (0U)
#define BOARD_BLDC0_DMA_TRG_DST                TRGM_TRGOCFG_TRGM_DMA0
#define BOARD_BLDC0_DMA_TRG_SRC                HPM_TRGM0_DMA_SRC_TRGM0
#define BOARD_BLDC0_DMA_TRG_INDEX              TRGM_DMACFG_0
#define BOARD_BLDC0_DMA_TRG_CMP_INDEX          (9U)
#define BOARD_BLDC0_DMA_TRG_IN                 HPM_TRGM0_INPUT_SRC_PWM0_CH9REF


#define BOARD_BLDC1_ADC_MODULE    ADCX_MODULE_ADC16
#define BOARD_BLDC1_ADC_U_BASE    HPM_ADC0
#define BOARD_BLDC1_ADC_V_BASE    HPM_ADC1
#define BOARD_BLDC1_ADC_W_BASE    HPM_ADC2
#define BOARD_BLDC1_ADC_TRIG_FLAG adc16_event_trig_complete

#define BOARD_BLDC1_ADC_CH_U                   (5U)
#define BOARD_BLDC1_ADC_CH_V                   (4U)
#define BOARD_BLDC1_ADC_CH_W                   (11U)
#define BOARD_BLDC1_ADC_IRQn                   IRQn_ADC0
#define BOARD_BLDC1_ADC_PMT_DMA_SIZE_IN_4BYTES (ADC_SOC_PMT_MAX_DMA_BUFF_LEN_IN_4BYTES)
#define BOARD_BLDC1_ADC_TRG                    ADC16_CONFIG_TRG0A
#define BOARD_BLDC1_ADC_PREEMPT_TRIG_LEN       (1U)
#define BOARD_BLDC1_PWM_TRIG_OUT_CHN           (0U)
#define BOARD_BLDC1_DMA_MUX_SRC                HPM_DMA_SRC_MOT_0
#define BOARD_BLDC1_DMA_CHN                    (0U)
#define BOARD_BLDC1_DMA_TRG_DST                TRGM_TRGOCFG_TRGM_DMA0
#define BOARD_BLDC1_DMA_TRG_SRC                HPM_TRGM0_DMA_SRC_TRGM0
#define BOARD_BLDC1_DMA_TRG_INDEX              TRGM_DMACFG_0
#define BOARD_BLDC1_DMA_TRG_CMP_INDEX          (9U)
#define BOARD_BLDC1_DMA_TRG_IN                 HPM_TRGM0_INPUT_SRC_PWM0_CH9REF

/* BLDC TRGM */
#define BOARD_BLDC0_PWM_TRG_ADC         HPM_TRGM0_INPUT_SRC_PWM1_TRGO_0
#define BOARD_BLDC0_TRG_ADC             HPM_TRGM0_OUTPUT_SRC_ADCX_PTRGI0A
#define BOARD_BLDC0_TRG_VSC             HPM_TRGM0_OUTPUT_SRC_VSC0_TRIG_IN0

#define BOARD_BLDC0_TRGM_ADC_MATRIX_TO_VSC_ADC0 trgm_adc_matrix_output_to_vsc0_adc0
#define BOARD_BLDC0_TRGM_ADC_MATRIX_TO_VSC_ADC1 trgm_adc_matrix_output_to_vsc0_adc1
#define BOARD_BLDC0_TRGM_ADC_MATRIX_TO_VSC_ADC2 trgm_adc_matrix_output_to_vsc0_adc2
#define BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_ADC_U  trgm_adc_matrix_in_from_adc0
#define BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_ADC_V  trgm_adc_matrix_in_from_adc1
#define BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_ADC_W  trgm_adc_matrix_in_from_adc2

#define BOARD_BLDC0_TRGM_ADC_MATRIX_TO_CLC_ID_ADC   trgm_adc_matrix_output_to_clc0_id_adc
#define BOARD_BLDC0_TRGM_ADC_MATRIX_TO_CLC_IQ_ADC   trgm_adc_matrix_output_to_clc0_iq_adc
#define BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_VSC_ID_ADC trgm_adc_matrix_in_from_vsc0_id_adc
#define BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_VSC_IQ_ADC trgm_adc_matrix_in_from_vsc0_iq_adc

#define BOARD_BLDC0_TRGM_DAC_MATRIX_TO_QEO_VD_DAC   trgm_dac_matrix_output_to_qeo0_vd_dac
#define BOARD_BLDC0_TRGM_DAC_MATRIX_TO_QEO_VQ_DAC   trgm_dac_matrix_output_to_qeo0_vq_dac
#define BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_CLC_VD_DAC trgm_dac_matrix_in_from_clc0_vd_dac
#define BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_CLC_VQ_DAC trgm_dac_matrix_in_from_clc0_vq_dac

#define BOARD_BLDC0_TRGM_DAC_MATRIX_TO_PWM_DAC0   trgm_dac_matrix_output_to_pwm1_dac0
#define BOARD_BLDC0_TRGM_DAC_MATRIX_TO_PWM_DAC1   trgm_dac_matrix_output_to_pwm1_dac1
#define BOARD_BLDC0_TRGM_DAC_MATRIX_TO_PWM_DAC2   trgm_dac_matrix_output_to_pwm1_dac2
#define BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_QEO_DAC0 trgm_dac_matrix_in_from_qeo0_dac0
#define BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_QEO_DAC1 trgm_dac_matrix_in_from_qeo0_dac1
#define BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_QEO_DAC2 trgm_dac_matrix_in_from_qeo0_dac2

#define BOARD_BLDC0_QEO                      HPM_QEO0
#define BOARD_BLDC0_TRGM_POS_MATRIX_TO_VSC   trgm_pos_matrix_output_to_vsc0
#define BOARD_BLDC0_TRGM_POS_MATRIX_TO_QEO   trgm_pos_matrix_output_to_qeo0
#define BOARD_BLDC0_TRGM_POS_MATRIX_FROM_QEI trgm_pos_matrix_in_from_qei0


#define BOARD_BLDC1_PWM_TRG_ADC         HPM_TRGM0_INPUT_SRC_PWM1_TRGO_0
#define BOARD_BLDC1_TRG_ADC             HPM_TRGM0_OUTPUT_SRC_ADCX_PTRGI0A
#define BOARD_BLDC1_TRG_VSC             HPM_TRGM0_OUTPUT_SRC_VSC0_TRIG_IN0

#define BOARD_BLDC1_TRGM_ADC_MATRIX_TO_VSC_ADC0 trgm_adc_matrix_output_to_vsc0_adc0
#define BOARD_BLDC1_TRGM_ADC_MATRIX_TO_VSC_ADC1 trgm_adc_matrix_output_to_vsc0_adc1
#define BOARD_BLDC1_TRGM_ADC_MATRIX_TO_VSC_ADC2 trgm_adc_matrix_output_to_vsc0_adc2
#define BOARD_BLDC1_TRGM_ADC_MATRIX_FROM_ADC_U  trgm_adc_matrix_in_from_adc0
#define BOARD_BLDC1_TRGM_ADC_MATRIX_FROM_ADC_V  trgm_adc_matrix_in_from_adc1
#define BOARD_BLDC1_TRGM_ADC_MATRIX_FROM_ADC_W  trgm_adc_matrix_in_from_adc2

#define BOARD_BLDC1_TRGM_ADC_MATRIX_TO_CLC_ID_ADC   trgm_adc_matrix_output_to_clc0_id_adc
#define BOARD_BLDC1_TRGM_ADC_MATRIX_TO_CLC_IQ_ADC   trgm_adc_matrix_output_to_clc0_iq_adc
#define BOARD_BLDC1_TRGM_ADC_MATRIX_FROM_VSC_ID_ADC trgm_adc_matrix_in_from_vsc0_id_adc
#define BOARD_BLDC1_TRGM_ADC_MATRIX_FROM_VSC_IQ_ADC trgm_adc_matrix_in_from_vsc0_iq_adc

#define BOARD_BLDC1_TRGM_DAC_MATRIX_TO_QEO_VD_DAC   trgm_dac_matrix_output_to_qeo0_vd_dac
#define BOARD_BLDC1_TRGM_DAC_MATRIX_TO_QEO_VQ_DAC   trgm_dac_matrix_output_to_qeo0_vq_dac
#define BOARD_BLDC1_TRGM_DAC_MATRIX_FROM_CLC_VD_DAC trgm_dac_matrix_in_from_clc0_vd_dac
#define BOARD_BLDC1_TRGM_DAC_MATRIX_FROM_CLC_VQ_DAC trgm_dac_matrix_in_from_clc0_vq_dac

#define BOARD_BLDC1_TRGM_DAC_MATRIX_TO_PWM_DAC0   trgm_dac_matrix_output_to_pwm1_dac0
#define BOARD_BLDC1_TRGM_DAC_MATRIX_TO_PWM_DAC1   trgm_dac_matrix_output_to_pwm1_dac1
#define BOARD_BLDC1_TRGM_DAC_MATRIX_TO_PWM_DAC2   trgm_dac_matrix_output_to_pwm1_dac2
#define BOARD_BLDC1_TRGM_DAC_MATRIX_FROM_QEO_DAC0 trgm_dac_matrix_in_from_qeo0_dac0
#define BOARD_BLDC1_TRGM_DAC_MATRIX_FROM_QEO_DAC1 trgm_dac_matrix_in_from_qeo0_dac1
#define BOARD_BLDC1_TRGM_DAC_MATRIX_FROM_QEO_DAC2 trgm_dac_matrix_in_from_qeo0_dac2

#define BOARD_BLDC1_QEO                      HPM_QEO0
#define BOARD_BLDC1_TRGM_POS_MATRIX_TO_VSC   trgm_pos_matrix_output_to_vsc0
#define BOARD_BLDC1_TRGM_POS_MATRIX_TO_QEO   trgm_pos_matrix_output_to_qeo0
#define BOARD_BLDC1_TRGM_POS_MATRIX_FROM_QEI trgm_pos_matrix_in_from_qei0

/* BLDC TIMER */
#define BOARD_BLDC_TMR_1MS    HPM_GPTMR2
#define BOARD_BLDC_TMR_BASE   HPM_GPTMR2
#define BOARD_BLDC_TMR_CH     0
#define BOARD_BLDC_TMR_CMP    0
#define BOARD_BLDC_TMR_IRQ    IRQn_GPTMR2
#define BOARD_BLDC_TMR_CLOCK  clock_gptmr2
#define BOARD_BLDC_TMR_RELOAD (100000U)



/* BLDC PARAM */
//M0
#define BOARD_BLDC0_BLOCK_SPEED_KP (0.0005f)
#define BOARD_BLDC0_BLOCK_SPEED_KI (0.000009f)

#define BOARD_BLDC0_HW_FOC_SPEED_KP (0.01f)
#define BOARD_BLDC0_HW_FOC_SPEED_KI (0.001f)
#define BOARD_BLDC0_SW_FOC_SPEED_LOOP_SPEED_KP (0.0074f)
#define BOARD_BLDC0_SW_FOC_SPEED_LOOP_SPEED_KI (0.0001f)
#define BOARD_BLDC0_SW_FOC_POSITION_LOOP_SPEED_KP (0.05f)
#define BOARD_BLDC0_SW_FOC_POSITION_LOOP_SPEED_KI (0.001f)
#define BOARD_BLDC0_HW_FOC_POSITION_KP (34.7f)
#define BOARD_BLDC0_HW_FOC_POSITION_KI (0.113f)
#define BOARD_BLDC0_SW_FOC_POSITION_KP (154.7f)
#define BOARD_BLDC0_SW_FOC_POSITION_KI (0.113f)

#define BOARD_BLDC0_HFI_SPEED_LOOP_KP (40.0f)
#define BOARD_BLDC0_HFI_SPEED_LOOP_KI (0.015f)
#define BOARD_BLDC0_HFI_PLL_KP (10.0f)
#define BOARD_BLDC0_HFI_PLL_KI (1.0f)

//M1
#define BOARD_BLDC1_BLOCK_SPEED_KP (0.0005f)
#define BOARD_BLDC1_BLOCK_SPEED_KI (0.000009f)

#define BOARD_BLDC1_HW_FOC_SPEED_KP (0.01f)
#define BOARD_BLDC1_HW_FOC_SPEED_KI (0.001f)
#define BOARD_BLDC1_SW_FOC_SPEED_LOOP_SPEED_KP (0.0074f)
#define BOARD_BLDC1_SW_FOC_SPEED_LOOP_SPEED_KI (0.0001f)
#define BOARD_BLDC1_SW_FOC_POSITION_LOOP_SPEED_KP (0.05f)
#define BOARD_BLDC1_SW_FOC_POSITION_LOOP_SPEED_KI (0.001f)
#define BOARD_BLDC1_HW_FOC_POSITION_KP (34.7f)
#define BOARD_BLDC1_HW_FOC_POSITION_KI (0.113f)
#define BOARD_BLDC1_SW_FOC_POSITION_KP (154.7f)
#define BOARD_BLDC1_SW_FOC_POSITION_KI (0.113f)

#define BOARD_BLDC1_HFI_SPEED_LOOP_KP (40.0f)
#define BOARD_BLDC1_HFI_SPEED_LOOP_KI (0.015f)
#define BOARD_BLDC1_HFI_PLL_KP (10.0f)
#define BOARD_BLDC1_HFI_PLL_KI (1.0f)

/* HALL */

/* QEIV2 ok*/
//M0
#define BOARD_BLDC0_QEI_TRGM                      HPM_TRGM0
#define BOARD_BLDC0_QEIV2_BASE                    HPM_QEI0
#define BOARD_BLDC0_QEIV2_IRQ                     IRQn_QEI0
#define BOARD_BLDC0_QEI_MOTOR_PHASE_COUNT_PER_REV (16U)
#define BOARD_BLDC0_QEI_CLOCK_SOURCE              clock_qei0
//#define BOARD_BLDC0_QEI_FOC_PHASE_COUNT_PER_REV   (4000U)
#define BOARD_BLDC0_QEI_FOC_PHASE_COUNT_PER_REV   (2500U)
//M1
#define BOARD_BLDC1_QEI_TRGM                      HPM_TRGM0
#define BOARD_BLDC1_QEIV2_BASE                    HPM_QEI1
#define BOARD_BLDC1_QEIV2_IRQ                     IRQn_QEI1
#define BOARD_BLDC1_QEI_MOTOR_PHASE_COUNT_PER_REV (16U)
#define BOARD_BLDC1_QEI_CLOCK_SOURCE              clock_qei1
//#define BOARD_BLDC1_QEI_FOC_PHASE_COUNT_PER_REV   (4000U)
#define BOARD_BLDC1_QEI_FOC_PHASE_COUNT_PER_REV   (2500U)

/* =========================================================================
 * 通用 BLDC 宏别名（供 SDK 电机样例使用）
 * SDK 的 bldc_foc / bldc_hfi 等样例使用无编号的 BOARD_BLDC_* 宏；本板按
 * 每个电机提供 BOARD_BLDC0_* / BOARD_BLDC1_*。此处统一映射到 Motor0，
 * 与 readme「使用无编号通用宏，已映射到 Motor0」的约定一致。若要让样例
 * 默认控制 Motor1，把下面别名右侧的 BLDC0 全部替换为 BLDC1 即可。
 * ========================================================================= */
/* PWM */
#define BOARD_BLDCPWM                    BOARD_BLDC0_PWM
#define BOARD_BLDCPWM_TRGM               BOARD_BLDC0_PWM_TRGM
#define BOARD_BLDC_UH_PWM_OUTPIN         BOARD_BLDC0_UH_PWM_OUTPIN
#define BOARD_BLDC_UL_PWM_OUTPIN         BOARD_BLDC0_UL_PWM_OUTPIN
#define BOARD_BLDC_VH_PWM_OUTPIN         BOARD_BLDC0_VH_PWM_OUTPIN
#define BOARD_BLDC_VL_PWM_OUTPIN         BOARD_BLDC0_VL_PWM_OUTPIN
#define BOARD_BLDC_WH_PWM_OUTPIN         BOARD_BLDC0_WH_PWM_OUTPIN
#define BOARD_BLDC_WL_PWM_OUTPIN         BOARD_BLDC0_WL_PWM_OUTPIN
#define BOARD_BLDCPWM_CMP_INDEX_0        BOARD_BLDC0_PWM_CMP_INDEX_0
#define BOARD_BLDCPWM_CMP_INDEX_1        BOARD_BLDC0_PWM_CMP_INDEX_1
#define BOARD_BLDCPWM_CMP_INDEX_2        BOARD_BLDC0_PWM_CMP_INDEX_2
#define BOARD_BLDCPWM_CMP_INDEX_3        BOARD_BLDC0_PWM_CMP_INDEX_3
#define BOARD_BLDCPWM_CMP_INDEX_4        BOARD_BLDC0_PWM_CMP_INDEX_4
#define BOARD_BLDCPWM_CMP_INDEX_5        BOARD_BLDC0_PWM_CMP_INDEX_5
#define BOARD_BLDCPWM_CMP_INDEX_6        BOARD_BLDC0_PWM_CMP_INDEX_6
#define BOARD_BLDCPWM_CMP_INDEX_7        BOARD_BLDC0_PWM_CMP_INDEX_7
#define BOARD_BLDCPWM_CMP_TRIG_CMP       BOARD_BLDC0_PWM_CMP_TRIG_CMP
#define BOARD_BLDC_PWM_TRIG_OUT_CHN      BOARD_BLDC0_PWM_TRIG_OUT_CHN
#define BOARD_BLDC_PWM_TRIG_CMP_INDEX    (8U)

/* ADC */
#define BOARD_BLDC_ADC_U_BASE            BOARD_BLDC0_ADC_U_BASE
#define BOARD_BLDC_ADC_V_BASE            BOARD_BLDC0_ADC_V_BASE
#define BOARD_BLDC_ADC_W_BASE            BOARD_BLDC0_ADC_W_BASE
#define BOARD_BLDC_ADC_CH_U              BOARD_BLDC0_ADC_CH_U
#define BOARD_BLDC_ADC_CH_V              BOARD_BLDC0_ADC_CH_V
#define BOARD_BLDC_ADC_CH_W              BOARD_BLDC0_ADC_CH_W
#define BOARD_BLDC_ADC_IRQn              BOARD_BLDC0_ADC_IRQn
#define BOARD_BLDC_ADC_PMT_DMA_SIZE_IN_4BYTES BOARD_BLDC0_ADC_PMT_DMA_SIZE_IN_4BYTES
#define BOARD_BLDC_ADC_TRG               BOARD_BLDC0_ADC_TRG
#define BOARD_BLDC_ADC_PREEMPT_TRIG_LEN  BOARD_BLDC0_ADC_PREEMPT_TRIG_LEN
#define BOARD_BLDC_ADC_RES_BITS          (16U)
#define BOARD_BLDC_ADC_CLOCK_DIV         (4U)
#define BOARD_BLDC_ADC_CHANNEL_SAMPLE_CYCLE (20U)

/* TRGM / trigger matrix */
#define BOARD_BLDC_PWM_TRG_ADC           BOARD_BLDC0_PWM_TRG_ADC
#define BOARD_BLDC_TRG_ADC               BOARD_BLDC0_TRG_ADC
#define BOARD_BLDC_TRG_VSC               BOARD_BLDC0_TRG_VSC
#define BOARD_BLDC_TRGM_ADC_MATRIX_TO_VSC_ADC0   BOARD_BLDC0_TRGM_ADC_MATRIX_TO_VSC_ADC0
#define BOARD_BLDC_TRGM_ADC_MATRIX_TO_VSC_ADC1   BOARD_BLDC0_TRGM_ADC_MATRIX_TO_VSC_ADC1
#define BOARD_BLDC_TRGM_ADC_MATRIX_TO_VSC_ADC2   BOARD_BLDC0_TRGM_ADC_MATRIX_TO_VSC_ADC2
#define BOARD_BLDC_TRGM_ADC_MATRIX_FROM_ADC_U    BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_ADC_U
#define BOARD_BLDC_TRGM_ADC_MATRIX_FROM_ADC_V    BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_ADC_V
#define BOARD_BLDC_TRGM_ADC_MATRIX_FROM_ADC_W    BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_ADC_W
#define BOARD_BLDC_TRGM_ADC_MATRIX_TO_CLC_ID_ADC BOARD_BLDC0_TRGM_ADC_MATRIX_TO_CLC_ID_ADC
#define BOARD_BLDC_TRGM_ADC_MATRIX_TO_CLC_IQ_ADC BOARD_BLDC0_TRGM_ADC_MATRIX_TO_CLC_IQ_ADC
#define BOARD_BLDC_TRGM_ADC_MATRIX_FROM_VSC_ID_ADC BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_VSC_ID_ADC
#define BOARD_BLDC_TRGM_ADC_MATRIX_FROM_VSC_IQ_ADC BOARD_BLDC0_TRGM_ADC_MATRIX_FROM_VSC_IQ_ADC
#define BOARD_BLDC_TRGM_DAC_MATRIX_TO_QEO_VD_DAC  BOARD_BLDC0_TRGM_DAC_MATRIX_TO_QEO_VD_DAC
#define BOARD_BLDC_TRGM_DAC_MATRIX_TO_QEO_VQ_DAC  BOARD_BLDC0_TRGM_DAC_MATRIX_TO_QEO_VQ_DAC
#define BOARD_BLDC_TRGM_DAC_MATRIX_FROM_CLC_VD_DAC BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_CLC_VD_DAC
#define BOARD_BLDC_TRGM_DAC_MATRIX_FROM_CLC_VQ_DAC BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_CLC_VQ_DAC
#define BOARD_BLDC_TRGM_DAC_MATRIX_TO_PWM_DAC0    BOARD_BLDC0_TRGM_DAC_MATRIX_TO_PWM_DAC0
#define BOARD_BLDC_TRGM_DAC_MATRIX_TO_PWM_DAC1    BOARD_BLDC0_TRGM_DAC_MATRIX_TO_PWM_DAC1
#define BOARD_BLDC_TRGM_DAC_MATRIX_TO_PWM_DAC2    BOARD_BLDC0_TRGM_DAC_MATRIX_TO_PWM_DAC2
#define BOARD_BLDC_TRGM_DAC_MATRIX_FROM_QEO_DAC0  BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_QEO_DAC0
#define BOARD_BLDC_TRGM_DAC_MATRIX_FROM_QEO_DAC1  BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_QEO_DAC1
#define BOARD_BLDC_TRGM_DAC_MATRIX_FROM_QEO_DAC2  BOARD_BLDC0_TRGM_DAC_MATRIX_FROM_QEO_DAC2
#define BOARD_BLDC_TRGM_POS_MATRIX_TO_VSC   BOARD_BLDC0_TRGM_POS_MATRIX_TO_VSC
#define BOARD_BLDC_TRGM_POS_MATRIX_TO_QEO   BOARD_BLDC0_TRGM_POS_MATRIX_TO_QEO
#define BOARD_BLDC_TRGM_POS_MATRIX_FROM_QEI BOARD_BLDC0_TRGM_POS_MATRIX_FROM_QEI

/* Encoder / QEO / clock */
#define BOARD_BLDC_QEIV2_BASE            BOARD_BLDC0_QEIV2_BASE
#define BOARD_BLDC_QEI_FOC_PHASE_COUNT_PER_REV BOARD_BLDC0_QEI_FOC_PHASE_COUNT_PER_REV
#define BOARD_BLDC_QEI_TRGM              BOARD_BLDC0_QEI_TRGM
#define BOARD_BLDC_QEO                   BOARD_BLDC0_QEO
#define BOARD_BLDC_MOTOR_CLOCK_SOURCE    clock_qei0
/* 老 QEI 分支占位宏：HPM6E80 无独立 QEI 模块，仅 QEIV2，正常不会编译到 */
#define BOARD_BLDC_QEI_BASE              BOARD_BLDC0_QEIV2_BASE
#define BOARD_BLDC_QEI_TRGM_QEI_A_SRC    HPM_TRGM0_INPUT_SRC_TRGM0_P06
#define BOARD_BLDC_QEI_TRGM_QEI_B_SRC    HPM_TRGM0_INPUT_SRC_TRGM0_P07

#define BOARD_APP_QEIV2_BASE                  HPM_QEI3
#define BOARD_APP_QEIV2_IRQ                   IRQn_QEI3
#define BOARD_APP_QEI_CLOCK_SOURCE            clock_qei3
#define BOARD_APP_QEI_ADC_COS_BASE            HPM_ADC2
#define BOARD_APP_QEI_ADC_COS_CHN             (11U)
#define BOARD_APP_QEI_ADC_SIN_BASE            HPM_ADC0
#define BOARD_APP_QEI_ADC_SIN_CHN             (14U)
#define BOARD_APP_QEI_ADC_MATRIX_TO_ADC0      trgm_adc_matrix_output_to_qei3_adc0
#define BOARD_APP_QEI_ADC_MATRIX_TO_ADC1      trgm_adc_matrix_output_to_qei3_adc1
#define BOARD_APP_QEI_ADC_MATRIX_FROM_ADC_COS trgm_adc_matrix_in_from_adc2
#define BOARD_APP_QEI_ADC_MATRIX_FROM_ADC_SIN trgm_adc_matrix_in_from_adc0
#define BOARD_APP_QEI_TRG_ADC                 HPM_TRGM0_OUTPUT_SRC_ADCX_PTRGI0A

/* PLB */
#define BOARD_PLB_CLOCK_NAME           clock_plb0

#define BOARD_PLB_COUNTER              HPM_PLB
#define BOARD_PLB_PWM_BASE             HPM_PWM0
#define BOARD_PLB_PWM_CLOCK_NAME       clock_mot0
#define BOARD_PLB_TRGM                 HPM_TRGM0
#define BOARD_PLB_PWM_TRG              (HPM_TRGM0_INPUT_SRC_PWM0_TRGO_0)
#define BOARD_PLB_IN_PWM_TRG           (TRGM_TRGOCFG_PLB_IN_00)
#define BOARD_PLB_IN_PWM_PULSE_TRG     (TRGM_TRGOCFG_PLB_IN_02)
#define BOARD_PLB_CLR_SIGNAL_INPUT     (HPM_TRGM0_INPUT_SRC_PLB_OUT32)
#define BOARD_PLB_TO_TRG_IN            (HPM_TRGM0_INPUT_SRC_PLB_OUT00)
#define BOARD_PLB_TRG_OUT              (HPM_TRGM0_OUTPUT_SRC_TRGM0_P05)
#define BOARD_PLB_IO_TRG_SHIFT         (5)
#define BOARD_PLB_PWM_CMP              (8U)
#define BOARD_PLB_PWM_CHN              (8U)
#define BOARD_PLB_CHN                  plb_chn0

#define BOARD_PLB_PHASE_COUNT_DEFAULT   (4000)
#define BOARD_PLB_FILTER_LENGTH_DEFAULT (100)
#define BOARD_PLB_QEI_A_PIN_SOURCE      HPM_TRGM0_INPUT_SRC_TRGM0_P06
#define BOARD_PLB_QEI_B_PIN_SOURCE      HPM_TRGM0_INPUT_SRC_TRGM0_P07
#define BOARD_PLB_QEI_Z_PIN_SOURCE      HPM_TRGM0_INPUT_SRC_TRGM0_P05

#define BOARD_PLB_FILTER_SIG_INPUT_SOURCE  HPM_TRGM0_INPUT_SRC_TRGM0_P10
#define BOARD_PLB_FILTER_SIG_OUTUPT_SOURCE HPM_TRGM0_OUTPUT_SRC_TRGM0_P12
#define BOARD_PLB_FILTER_IO_TRG_SHIFT      (12)

/* QEO */
#define BOARD_QEO          HPM_QEO0
#define BOARD_QEO_TRGM_POS trgm_pos_matrix_output_to_qeo0

#define BOARD_QEO_PWM             HPM_QEO1 /*QEO instance should align with PWM instance, such as QEO1 -> PWM1 */
#define BOARD_QEO_TRGM_POS_PWM    trgm_pos_matrix_output_to_qeo1
#define BOARD_QEO_PWM_SAFETY_TRGM HPM_TRGM0_OUTPUT_SRC_QEO1_TRIG_IN1

/* SEI */
#define BOARD_SEI                 HPM_SEI
#define BOARD_SEI_CTRL            SEI_CTRL_1
#define BOARD_SEI_IRQn            IRQn_SEI0_1
#define BOARD_SEI_CLOCK_NAME      clock_sei0
#define BOARD_TRGM_POS_SOURCE_SEI trgm_pos_matrix_in_from_sei_pos1

/* MTG */
#define BOARD_TRGM_POS_DEST_MTG trgm_pos_matrix_output_to_mtg0

/* VSC */
#define BOARD_VSC      HPM_VSC0
#define BOARD_VSC_IRQn IRQn_VSC0

/* CLC */
#define BOARD_CLC      HPM_CLC0
#define BOARD_CLC_IRQn IRQn_CLC0_0

/* Tamper Section */
#define BOARD_TAMP_ACTIVE_CH    4
#define BOARD_TAMP_LOW_LEVEL_CH 3

/* sdm section */
#define BOARD_SDM                 HPM_SDM0
#define BOARD_SDM_IRQ             IRQn_SDM0
#define BOARD_SDM_CHANNEL         0
#define BOARD_SDM_TRGM            HPM_TRGM0
#define BOARD_SDM_TRGM_GPTMR      HPM_GPTMR3
#define BOARD_SDM_TRGM_GPTMR_CLK  clock_gptmr3
#define BOARD_SDM_TRGM_GPTMR_CH   2
#define BOARD_SDM_TRGM_INPUT_SRC  HPM_TRGM0_INPUT_SRC_GPTMR3_OUT2
#define BOARD_SDM_TRGM_OUTPUT_DST HPM_TRGM0_OUTPUT_SRC_SDM_PWM_SOC15
#define BOARD_SDM_TRGM_SYNC_SRC   (15)
/* need to provide clock to sdm sensor */
#define BOARD_SDM_SENSOR_REQUIRE_CLK true
#define BOARD_SDM_CLK_PWM            HPM_PWM2
#define BOARD_SDM_CLK_PWM_CLK_NAME   clock_pwm2
#define BOARD_SDM_CLK_PWM_OUT        (3)

/* EtherCAT definitions */
/* ECAT PORT0 must support */
#define BOARD_ECAT_SUPPORT_PORT1 (1)
#define BOARD_ECAT_SUPPORT_PORT2 (0)

/* LED_RUN=PE00 / LED_ERR=PB24 在 pinmux.c 中配为普通 GPIO（网表 U2.G17/A2），
 * 只能软件点灯；ESC 硬件 CTR 信号到不了这两个引脚，故关闭 ESC 硬件 LED 驱动。
 * 注：软件点灯逻辑需在 SSC Tool 生成的 ecatappl.c 中按 ESC 状态实现（当前 SSC/Src 为空）。
 */
#define BOARD_ECAT_SUPPORT_RUN_ERROR_LED (0) /* RUN/ERROR led driven by software, not ESC CTR */

/* invert esc port link signal, require low level for linkup */
#define BOARD_ECAT_PORT0_LINK_INVERT true    /* depend on hardware */
#define BOARD_ECAT_PORT1_LINK_INVERT true    /* depend on hardware */
#define BOARD_ECAT_PORT2_LINK_INVERT false   /* depend on hardware */

#define BOARD_ECAT_PHY0_RESET_GPIO            HPM_GPIO0
#define BOARD_ECAT_PHY0_RESET_GPIO_PORT_INDEX GPIO_DO_GPIOA
#define BOARD_ECAT_PHY0_RESET_PIN_INDEX       (10)

#define BOARD_ECAT_PHY1_RESET_GPIO            HPM_GPIO0
#define BOARD_ECAT_PHY1_RESET_GPIO_PORT_INDEX GPIO_DO_GPIOA
#define BOARD_ECAT_PHY1_RESET_PIN_INDEX       (10)
#define BOARD_ECAT_PHY_RESET_LEVEL            (0)

/* 过程数据 IO（U2 球号 -> HPM6E00DSV08 BGA289 表 / 网表）：
 *   IN0=PE25(U16), IN1=PE24(T16), IN2=PC20(A11), IN3=PC21(B11)
 *   OUT0=PE23(T17), OUT1=PE20(R17), OUT2=PC24(A13), OUT3=PC25(B13)
 * SDK ecat_io 样例用 2 入 2 出，映射到 IN0/IN1 与 OUT0/OUT1。
 */
#define BOARD_ECAT_IN1_GPIO            HPM_GPIO0
#define BOARD_ECAT_IN1_GPIO_PORT_INDEX GPIO_DO_GPIOE
#define BOARD_ECAT_IN1_GPIO_PIN_INDEX  (25U)

#define BOARD_ECAT_IN2_GPIO            HPM_GPIO0
#define BOARD_ECAT_IN2_GPIO_PORT_INDEX GPIO_DO_GPIOE
#define BOARD_ECAT_IN2_GPIO_PIN_INDEX  (24U)

#define BOARD_ECAT_OUT1_GPIO            HPM_GPIO0
#define BOARD_ECAT_OUT1_GPIO_PORT_INDEX GPIO_DO_GPIOE
#define BOARD_ECAT_OUT1_GPIO_PIN_INDEX  (23U)

#define BOARD_ECAT_OUT2_GPIO            HPM_GPIO0
#define BOARD_ECAT_OUT2_GPIO_PORT_INDEX GPIO_DO_GPIOE
#define BOARD_ECAT_OUT2_GPIO_PIN_INDEX  (20U)

#define BOARD_ECAT_OUT_ON_LEVEL (1) /* ECAT control LED on level */

#define BOARD_ECAT_NMII_LINK0_CTRL_INDEX 3
#define BOARD_ECAT_NMII_LINK1_CTRL_INDEX 0
#define BOARD_ECAT_LED_RUN_CTRL_INDEX    1
#define BOARD_ECAT_LED_ERROR_CTRL_INDEX  6

/* ECAT PHY address definition */
#define BOARD_ECAT_PHY_ADDR_OFFSET (0U)
#define BOARD_ECAT_PORT0_PHY_ADDR  (0U) /* actual PHY address = BOARD_ECAT_PHY_ADDR_OFFSET + BOARD_ECAT_PORT0_PHY_ADDR */
#define BOARD_ECAT_PORT1_PHY_ADDR  (1U) /* actual PHY address = BOARD_ECAT_PHY_ADDR_OFFSET + BOARD_ECAT_PORT1_PHY_ADDR */

/* I2C is required when ESC use actual eeprom devices, I2C use to init EEPROM content */
#define BOARD_ECAT_INIT_EEPROM_I2C HPM_I2C1
#define BOARD_ECAT_INIT_EEPROM_I2C_CLK clock_i2c1

/* the address of ecat flash emulate eeprom component in flash */
#define BOARD_ECAT_FLASH_EMULATE_EEPROM_ADDR (0x200000) /* offset 2M */

#ifndef BOARD_SHOW_CLOCK
#define BOARD_SHOW_CLOCK 0
#endif
 

/* FreeRTOS Definitions */
#define BOARD_FREERTOS_TIMER          HPM_GPTMR6
#define BOARD_FREERTOS_TIMER_CHANNEL  1
#define BOARD_FREERTOS_TIMER_IRQ      IRQn_GPTMR6
#define BOARD_FREERTOS_TIMER_CLK_NAME clock_gptmr6

#define BOARD_FREERTOS_LOWPOWER_TIMER          HPM_PTMR
#define BOARD_FREERTOS_LOWPOWER_TIMER_CHANNEL  1
#define BOARD_FREERTOS_LOWPOWER_TIMER_IRQ      IRQn_PTMR
#define BOARD_FREERTOS_LOWPOWER_TIMER_CLK_NAME clock_ptmr

/* Threadx Definitions */
#define BOARD_THREADX_TIMER          HPM_GPTMR6
#define BOARD_THREADX_TIMER_CHANNEL  1
#define BOARD_THREADX_TIMER_IRQ      IRQn_GPTMR6
#define BOARD_THREADX_TIMER_CLK_NAME clock_gptmr6

#define BOARD_THREADX_LOWPOWER_TIMER          HPM_PTMR
#define BOARD_THREADX_LOWPOWER_TIMER_CHANNEL  1
#define BOARD_THREADX_LOWPOWER_TIMER_IRQ      IRQn_PTMR
#define BOARD_THREADX_LOWPOWER_TIMER_CLK_NAME clock_ptmr

/* uC/OS-III Definitions */
#define BOARD_UCOS_TIMER          HPM_GPTMR6
#define BOARD_UCOS_TIMER_CHANNEL  1
#define BOARD_UCOS_TIMER_IRQ      IRQn_GPTMR6
#define BOARD_UCOS_TIMER_CLK_NAME clock_gptmr6

/* LOBS */
#define BOARD_LOBS_TRIG_GROUP lobs_signal_group_PF
#define BOARD_LOBS_TRIG_PIN_0 25
#define BOARD_LOBS_TRIG_PIN_1 26

/* i2s over spi Section*/
#define BOARD_I2S_SPI_CS_GPIO_CTRL  HPM_GPIO0
#define BOARD_I2S_SPI_CS_GPIO_INDEX GPIO_DI_GPIOE
#define BOARD_I2S_SPI_CS_GPIO_PIN   6
#define BOARD_I2S_SPI_CS_GPIO_PAD   IOC_PAD_PA06

#define BOARD_GPTMR_I2S_MCLK          HPM_GPTMR5
#define BOARD_GPTMR_I2S_MCLK_CHANNEL  2
#define BOARD_GPTMR_I2S_MCLK_CLK_NAME clock_gptmr5

#define BOARD_GPTMR_I2S_LRCK          HPM_GPTMR4
#define BOARD_GPTMR_I2S_LRCK_CHANNEL  0
#define BOARD_GPTMR_I2S_LRCK_CLK_NAME clock_gptmr4

#define BOARD_GPTMR_I2S_BCLK          HPM_GPTMR4
#define BOARD_GPTMR_I2S_BLCK_CHANNEL  3
#define BOARD_GPTMR_I2S_BLCK_CLK_NAME clock_gptmr4

#define BOARD_GPTMR_I2S_FINSH          HPM_GPTMR0
#define BOARD_GPTMR_I2S_FINSH_IRQ      IRQn_GPTMR0
#define BOARD_GPTMR_I2S_FINSH_CHANNEL  1
#define BOARD_GPTMR_I2S_FINSH_CLK_NAME clock_gptmr0

/* PPI */
#define BOARD_PPI_ASYNC_SRAM_AD_MUX_MODE  true
#define BOARD_PPI_ASYNC_SRAM_CS_INDEX     0
#define BOARD_PPI_ASYNC_SRAM_SIG_DQ0_7    ppi_dq_pins_0_7
#define BOARD_PPI_ASYNC_SRAM_SIG_DQ8_15   ppi_dq_pins_8_15
#define BOARD_PPI_ASYNC_SRAM_SIG_DQ16_23  ppi_dq_pins_16_23
#define BOARD_PPI_ASYNC_SRAM_SIG_DQ24_31  ppi_dq_pins_24_31
#define BOARD_PPI_ASYNC_SRAM_ADV_CTRL_PIN 3
#define BOARD_PPI_ASYNC_SRAM_WE_CTRL_PIN  4
#define BOARD_PPI_ASYNC_SRAM_OE_CTRL_PIN  5
#define BOARD_PPI_ASYNC_SRAM_SIZE         (128 * 1024)

#define BOARD_PPI_ADC_CS_INDEX 0

/* BGPR */
 #define BOARD_BGPR HPM_BGPR0

#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */

typedef void (*board_timer_cb)(void);

void board_init(void);
void board_init_console(void);
void board_init_core1(void);
void board_init_uart(UART_Type *ptr);
uint32_t board_init_i2c_clock(I2C_Type *ptr);
void board_init_i2c(I2C_Type *ptr);
void board_init_can(MCAN_Type *ptr);
void board_init_sdram_pins(void);
void board_init_gpio_pins(void);
void board_init_spi_pins(SPI_Type *ptr);
void board_init_spi_pins_with_gpio_as_cs(SPI_Type *ptr);
void board_write_spi_cs(uint32_t pin, uint8_t state);
uint8_t board_get_led_gpio_off_level(void);
void board_init_led_pins(void);
void board_led_write(uint8_t state);
void board_led_toggle(void);

/* Initialize SoC overall clocks */
void board_init_clock(void);
uint32_t board_init_femc_clock(void);
uint32_t board_init_uart_clock(UART_Type *ptr);
uint32_t board_init_spi_clock(SPI_Type *ptr);
uint32_t board_init_can_clock(MCAN_Type *ptr);
uint32_t board_init_adc_clock(void *ptr, bool clk_src_bus);
void board_init_acmp_clock(ACMP_Type *ptr);
void board_init_i2s_pins(I2S_Type *ptr);
uint32_t board_config_i2s_clock(I2S_Type *ptr, uint32_t sample_rate);
uint32_t board_init_pdm_clock(void);
uint32_t board_init_dao_clock(void);
void board_init_dao_pins(void);
void board_init_adc16_pins(void);
void board_init_acmp_pins(void);
void board_init_usb(USB_Type *ptr);
void board_init_enet_pps_pins(ENET_Type *ptr);
void board_init_enet_pps_capture_pins(ENET_Type *ptr);
uint8_t board_get_enet_dma_pbl(ENET_Type *ptr);
hpm_stat_t board_reset_enet_phy(ENET_Type *ptr);
hpm_stat_t board_init_enet_pins(ENET_Type *ptr);
hpm_stat_t board_init_enet_rmii_reference_clock(ENET_Type *ptr, bool internal);
hpm_stat_t board_init_enet_rgmii_clock_delay(ENET_Type *ptr);
hpm_stat_t board_init_enet_ptp_clock(ENET_Type *ptr);
hpm_stat_t board_enable_enet_irq(ENET_Type *ptr);
hpm_stat_t board_disable_enet_irq(ENET_Type *ptr);
void board_reset_tsw_phy(TSW_Type *ptr, uint8_t port);
void board_init_tsw_pins(TSW_Type *ptr);
void board_init_tsw_rgmii_clock_delay(TSW_Type *ptr, uint8_t port);

/*
 * @brief Initialize PMP and PMA for but not limited to the following purposes:
 *      -- non-cacheable memory initialization
 */
void board_init_pmp(void);
void board_delay_us(uint32_t us);
void board_delay_ms(uint32_t ms);
void board_timer_create(uint32_t ms, board_timer_cb cb);
void board_ungate_mchtmr_at_lp_mode(void);

/*
 * Get GPIO pin level of onboard LED
 */
uint8_t board_get_led_gpio_off_level(void);
void board_init_ethercat(ESC_Type *ptr);
void board_init_switch_led(void);
void board_init_sei_pins(SEI_Type *ptr, uint8_t sei_ctrl_idx);
void board_init_adc_qeiv2_pins(void);

void board_init_gptmr_channel_pin(GPTMR_Type *ptr, uint32_t channel, bool as_comp);

uint8_t board_get_led_pwm_off_level(void);
void board_disable_output_rgb_led(uint8_t color);
void board_enable_output_rgb_led(uint8_t color);
void board_init_rgb_pwm_pins(void);

#if defined(__cplusplus)
}
#endif /* __cplusplus */
#endif /* _HPM_BOARD_H */
