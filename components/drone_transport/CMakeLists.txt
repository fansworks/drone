# 通信传输组件构建配置。
idf_component_register(
    SRCS
        "src/drone_transport.c"
        "src/wifi_udp.c"
        "src/ble_uart.c"
    INCLUDE_DIRS "include"
    REQUIRES
        esp_common
        esp_event
        esp_netif
        esp_wifi
        driver
        freertos
        log
        lwip
        nimble_host
        esp_nimble_hci
        drone_core
)
