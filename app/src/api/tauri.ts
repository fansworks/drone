import { invoke } from '@tauri-apps/api/core'
import { listen } from '@tauri-apps/api/event'

import type { TelemetrySnapshot } from '@/types/protocol'

/** 判断当前页面是否运行在 Tauri 环境中。 */
export function isTauri(): boolean {
  return '__TAURI_INTERNALS__' in window
}

/** 调用 Rust 命令；浏览器预览模式下返回明确错误。 */
export function call<T>(command: string, args: Record<string, unknown> = {}): Promise<T> {
  if (!isTauri()) {
    return Promise.reject(new Error('当前为浏览器预览模式，Tauri 命令不可用'))
  }
  return invoke<T>(command, args)
}

/** 订阅遥测事件。 */
export function onTelemetry(handler: (snapshot: TelemetrySnapshot) => void): Promise<() => void> {
  if (!isTauri()) {
    return Promise.resolve(() => undefined)
  }
  return listen<TelemetrySnapshot>('telemetry', (event) => handler(event.payload))
}

export const commands = {
  connectUdp: (host: string, port: number) => call<string>('connect_udp', { host, port }),
  disconnect: () => call<string>('disconnect'),
  sendControl: (roll: number, pitch: number, yaw: number, thrust: number) =>
    call<string>('send_control', { roll, pitch, yaw, thrust }),
  sendAction: (action: string) => call<string>('send_action', { action }),
  startMock: (port: number) => call<string>('start_mock', { port }),
  stopMock: () => call<string>('stop_mock'),
  getBleStatus: () => call<string>('get_ble_status'),
}
