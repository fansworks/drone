# 板级 HAL 组件构建配置。
idf_component_register(
    SRCS
        "src/motor_pwm.c"
        "src/status_led.c"
        "src/button.c"
    INCLUDE_DIRS "include"
    REQUIRES driver esp_common freertos log
)
