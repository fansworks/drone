/**
 * @file button.h
 * @brief 功能按键接口。
 */

#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t button_init(void);

/** @brief 读取按键状态；返回 1 表示按下，0 表示松开。 */
uint8_t button_read(void);

#ifdef __cplusplus
}
#endif

#endif /* BUTTON_H */
