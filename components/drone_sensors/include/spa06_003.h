/**
 * @file spa06_003.h
 * @brief SPA06-003 气压计驱动接口。
 *
 * 压力换算公式需在真机阶段按数据手册重新标定。
 */

#ifndef SPA06_003_H
#define SPA06_003_H

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t spa06_003_init(void);
esp_err_t spa06_003_read(int32_t *pressure_pa, int16_t *temperature_c100);

#ifdef __cplusplus
}
#endif

#endif /* SPA06_003_H */
