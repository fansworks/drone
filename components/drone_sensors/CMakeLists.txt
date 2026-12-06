# 传感器组件构建配置。
idf_component_register(
    SRCS
        "src/drone_sensor_bus.c"
        "src/qmi8658a.c"
        "src/spa06_003.c"
        "src/qmc5883p.c"
        "src/battery_adc.c"
    INCLUDE_DIRS "include"
    REQUIRES driver esp_common freertos log drone_core
)
