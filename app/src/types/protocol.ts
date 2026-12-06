/** 前端协议类型定义，字段与 Rust 遥测快照保持一致。 */

export interface TelemetrySnapshot {
  rollDeg: number
  pitchDeg: number
  yawDeg: number
  controlRoll: number
  controlPitch: number
  controlYaw: number
  controlThrust: number
  batteryVolt: number
  altitudeMeter: number
  linked: boolean
}

export type LogLevel = 'info' | 'warn' | 'error'

export interface LogEntry {
  id: number
  time: string
  level: LogLevel
  message: string
}

export type LinkType = 'udp' | 'ble' | 'mock'
