/**
 * @file battery_adc.c
 * @brief 电池电压采样实现。
 *
 * 输出单位与状态包一致，为 10mV。
 * 换算系数基于 12 位 ADC、11dB 衰减与 11:1 分压的静态假设，真机阶段必须标定。
 */

#include "driver/adc.h"

#include "battery_adc.h"

#define BATTERY_ADC_WIDTH        ADC_WIDTH_BIT_12
#define BATTERY_ADC_ATTEN        ADC_ATTEN_DB_11
#define BATTERY_ADC_CHANNEL      ADC1_CHANNEL_0
#define BATTERY_ADC_MAX_RAW      4095
#define BATTERY_ADC_FULL_MV      3300
#define BATTERY_DIVIDER_RATIO    11

esp_err_t battery_adc_init(void)
{
    esp_err_t err = adc1_config_width(BATTERY_ADC_WIDTH);
    if (err != ESP_OK) {
        return err;
    }
    return adc1_config_channel_atten(BATTERY_ADC_CHANNEL, BATTERY_ADC_ATTEN);
}

esp_err_t battery_adc_read_mv_div10(int16_t *out)
{
    int raw;
    int32_t mv;

    if (out == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    raw = adc1_get_raw(BATTERY_ADC_CHANNEL);
    if (raw < 0) {
        return ESP_FAIL;
    }

    mv = (int32_t)raw * BATTERY_ADC_FULL_MV * BATTERY_DIVIDER_RATIO / BATTERY_ADC_MAX_RAW;
    *out = (int16_t)(mv / 10);
    return ESP_OK;
}
