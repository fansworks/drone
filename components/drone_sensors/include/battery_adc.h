/**
 * @file battery_adc.h
 * @brief 电池电压采样接口。
 *
 * 输出单位为 10mV，与旧状态包字段保持兼容。
 */

#ifndef BATTERY_ADC_H
#define BATTERY_ADC_H

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t battery_adc_init(void);
esp_err_t battery_adc_read_mv_div10(int16_t *out);

#ifdef __cplusplus
}
#endif

#endif /* BATTERY_ADC_H */
