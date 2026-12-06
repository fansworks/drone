/**
 * @file drone_protocol.h
 * @brief 控制包与状态包编解码接口。
 *
 * 兼容旧 MicroPython 示例的线上格式：
 * - 控制包：8 字节；
 * - 状态包：18 字节，由 9 个带 32768 偏移的 16 位值组成。
 */

#ifndef DRONE_PROTOCOL_H
#define DRONE_PROTOCOL_H

#include "esp_err.h"
#include "drone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 将 8 字节控制包解码为控制结构体。
 *
 * @param buf 输入缓冲区，长度至少为 DRONE_CONTROL_PACKET_SIZE。
 * @param len 输入缓冲区长度。
 * @param out 解码结果输出指针。
 * @return ESP_OK 成功；ESP_ERR_INVALID_ARG 参数为空；ESP_ERR_INVALID_SIZE 长度不足。
 *
 * @note byte[1..4] 的映射规则为：100 < v < 155 时输出 0；v <= 100 时输出 v - 100；
 *       否则输出 v - 155。结果裁剪到 [-100, 100]。
 */
esp_err_t drone_protocol_decode_control(const uint8_t *buf, size_t len, drone_control_t *out);

/**
 * @brief 将状态快照编码为 18 字节状态包。
 *
 * @param state 状态快照。
 * @param buf 输出缓冲区。
 * @param buf_len 输出缓冲区长度，至少为 DRONE_STATE_PACKET_SIZE。
 * @param out_len 实际写入长度；可为空。
 * @return ESP_OK 成功；ESP_ERR_INVALID_ARG 参数为空；ESP_ERR_INVALID_SIZE 缓冲区不足。
 */
esp_err_t drone_protocol_encode_state(const drone_state_t *state, uint8_t *buf, size_t buf_len,
                                      size_t *out_len);

/**
 * @brief 将 18 字节状态包解码为状态快照。
 *
 * @param buf 输入缓冲区。
 * @param len 输入长度，至少为 DRONE_STATE_PACKET_SIZE。
 * @param out 解码结果。
 * @return ESP_OK 成功；错误码同 drone_protocol_encode_state。
 */
esp_err_t drone_protocol_decode_state(const uint8_t *buf, size_t len, drone_state_t *out);

#ifdef __cplusplus
}
#endif

#endif /* DRONE_PROTOCOL_H */
