/**
 * @file drone_types.h
 * @brief 飞控公共类型、协议常量与按键位定义。
 *
 * 本文件只定义数据结构和常量，不包含平台相关头文件，便于固件与主机测试共用。
 */

#ifndef DRONE_TYPES_H
#define DRONE_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 控制包线上长度，单位字节。 */
#define DRONE_CONTROL_PACKET_SIZE 8U

/** 状态包线上长度，单位字节。 */
#define DRONE_STATE_PACKET_SIZE 18U

/** 状态包 16 位有符号值的偏移基准。 */
#define DRONE_STATE_BIAS 32768

/** 摇杆中位下限。旧示例中 100 < value < 155 视为中位。 */
#define DRONE_STICK_NEUTRAL_MIN 100U

/** 摇杆中位上限。 */
#define DRONE_STICK_NEUTRAL_MAX 155U

/** Y 键：起飞。 */
#define DRONE_BUTTON_TAKE_OFF 0x18U

/** A 键：降落，降落期间允许姿态控制。 */
#define DRONE_BUTTON_LAND 0x48U

/** B 键：预留。 */
#define DRONE_BUTTON_RESERVED 0x28U

/** X 键：紧急停止。 */
#define DRONE_BUTTON_STOP 0x88U

/** 校准通过门限：三个融合校准值均需小于该值。 */
#define DRONE_CALIBRATION_THRESHOLD 5000

/** 旧示例默认起飞高度，单位厘米。 */
#define DRONE_DEFAULT_TAKE_OFF_CM 120U

/** 飞行模式。 */
typedef enum {
    DRONE_FLIGHT_MODE_HEADLESS = 0, /**< 无头模式：以环境为参照。 */
    DRONE_FLIGHT_MODE_HEADFUL = 1   /**< 有头模式：以机身为参照。 */
} drone_flight_mode_t;

/** 飞行状态机状态。 */
typedef enum {
    DRONE_FLIGHT_STATE_IDLE = 0,        /**< 空闲，未校准。 */
    DRONE_FLIGHT_STATE_CALIBRATING = 1, /**< 正在校准。 */
    DRONE_FLIGHT_STATE_READY = 2,       /**< 校准通过，允许起飞。 */
    DRONE_FLIGHT_STATE_FLYING = 3,      /**< 飞行中。 */
    DRONE_FLIGHT_STATE_LANDING = 4,     /**< 降落中，仍允许姿态控制。 */
    DRONE_FLIGHT_STATE_EMERGENCY_STOP = 5, /**< 紧急停止，电机锁死。 */
    DRONE_FLIGHT_STATE_FAULT = 6        /**< 传感器或通信故障。 */
} drone_flight_state_t;

/** 三轴整数向量。单位由调用方说明。 */
typedef struct {
    int16_t x; /**< X 轴。 */
    int16_t y; /**< Y 轴。 */
    int16_t z; /**< Z 轴。 */
} drone_vector3_t;

/**
 * @brief 解码后的控制量。
 *
 * 注意：该结构体不是 8 字节线上包布局。线上包仅使用 byte[1..5]，
 * byte[0] 与 byte[6..7] 在旧示例中未定义，原样保存在 raw 中供后续分析。
 */
typedef struct {
    int16_t roll;   /**< 横滚控制量，范围 [-100, 100]。 */
    int16_t pitch;  /**< 俯仰控制量，范围 [-100, 100]。 */
    int16_t yaw;    /**< 偏航控制量，范围 [-100, 100]。 */
    int16_t thrust; /**< 推力控制量，范围 [-100, 100]。 */
    uint8_t buttons; /**< 动作键位掩码。 */
    uint8_t raw[DRONE_CONTROL_PACKET_SIZE]; /**< 原始控制包，便于追溯未知字段。 */
} drone_control_t;

/**
 * @brief 飞控状态快照，对应 18 字节状态包的 9 个字段。
 */
typedef struct {
    int16_t roll_x100;       /**< 横滚角，角度乘以 100。 */
    int16_t pitch_x100;      /**< 俯仰角，角度乘以 100。 */
    int16_t yaw_x100;        /**< 偏航角，角度乘以 100。 */
    int16_t ctrl_roll;       /**< 遥控器横滚原始量，范围约 [-1000, 1000]。 */
    int16_t ctrl_pitch;      /**< 遥控器俯仰原始量，范围约 [-1000, 1000]。 */
    int16_t ctrl_yaw;        /**< 遥控器偏航原始量，范围约 [-200, 200]。 */
    int16_t ctrl_thrust;     /**< 遥控器推力百分比，范围 [0, 100]，中位约 50。 */
    int16_t battery_mv_div10; /**< 电池电压，单位 10mV；显示电压时除以 100。 */
    int16_t altitude_cm;     /**< 相对校准点的高度，单位厘米。 */
} drone_state_t;

#ifdef __cplusplus
}
#endif

#endif /* DRONE_TYPES_H */
