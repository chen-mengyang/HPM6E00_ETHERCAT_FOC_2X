/*
 * Copyright (c) 2023-2024 hpmicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef HPM_PINMUX_H
#define HPM_PINMUX_H

#ifdef __cplusplus
extern "C" {
#endif

void init_gpio_pins(void);
void init_gptmr_pins(GPTMR_Type *ptr);
void init_hall_trgm_pins(void);
void init_qei_trgm_pins(void);
void init_pwm_pins(PWMV2_Type *ptr);
void init_qeiv2_uvw_pins(QEIV2_Type *ptr);
void init_qeiv2_ab_pins(QEIV2_Type *ptr);
void init_qeiv2_abz_pins(QEIV2_Type *ptr);
void init_adc_bldc_pins(void);
void init_can_pins(MCAN_Type *ptr);
void init_led_pins(void);
void init_esc_eeprom_pin(void);
void init_esc_eeprom_as_i2c_pin(void);
void init_esc_pins(void);

#ifdef __cplusplus
}
#endif
#endif /* HPM_PINMUX_H */
