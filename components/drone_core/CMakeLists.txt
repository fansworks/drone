# 飞控核心组件构建脚本。
# 核心组件尽量保持平台无关，便于主机侧单元测试。
idf_component_register(
    SRCS
        "src/drone_protocol.c"
        "src/drone_controller.c"
        "src/attitude.c"
        "src/pid.c"
        "src/mixer.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_common log
)
