#ifndef ESP_ERR_H
#define ESP_ERR_H

/* 主机测试用的 ESP-IDF 错误码最小桩，仅覆盖飞控核心用到的定义。 */
typedef int esp_err_t;

#define ESP_OK                 (0)
#define ESP_FAIL               (-1)
#define ESP_ERR_NO_MEM         (0x101)
#define ESP_ERR_INVALID_ARG    (0x102)
#define ESP_ERR_INVALID_STATE  (0x103)
#define ESP_ERR_INVALID_SIZE   (0x104)
#define ESP_ERR_NOT_FOUND      (0x105)
#define ESP_ERR_TIMEOUT        (0x106)
#define ESP_ERR_NVS_NO_FREE_PAGES (0x1101)
#define ESP_ERR_NVS_NEW_VERSION_FOUND (0x1102)

#endif /* ESP_ERR_H */
