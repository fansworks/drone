# 主程序组件注册。
# main 负责初始化、任务创建与看门狗，不承载业务逻辑。
idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    REQUIRES
        driver
        esp_timer
        freertos
        log
        nvs_flash
        drone_core
        drone_hal
        drone_sensors
        drone_transport
)
