import { onUnmounted, ref } from 'vue'

import { commands } from '@/api/tauri'
import { useLogsStore } from '@/stores/logs'

/** 50ms 控制周期，与固件协议保持一致。 */
const CONTROL_PERIOD_MS = 50

/** 飞控命令封装：控制循环、动作命令与错误日志。 */
export function useFlightCommands() {
  const logs = useLogsStore()
  const sending = ref(false)
  let timer: number | undefined
  let getValues: (() => { roll: number; pitch: number; yaw: number; thrust: number }) | undefined

  function reportSuccess(message: string): void {
    logs.add('info', message)
  }

  function reportError(message: string, error: unknown): void {
    const detail = error instanceof Error ? error.message : String(error)
    console.error(message, error)
    logs.add('error', `${message}：${detail}`)
  }

  function startControlLoop(values: () => { roll: number; pitch: number; yaw: number; thrust: number }): void {
    stopControlLoop()
    getValues = values
    sending.value = true
    timer = window.setInterval(() => {
      if (!getValues) return
      const value = getValues()
      commands.sendControl(value.roll, value.pitch, value.yaw, value.thrust)
        .then(() => undefined)
        .catch((error) => reportError('控制包发送失败', error))
    }, CONTROL_PERIOD_MS)
  }

  function stopControlLoop(): void {
    if (timer !== undefined) {
      window.clearInterval(timer)
      timer = undefined
    }
    getValues = undefined
    sending.value = false
  }

  function action(name: string, label: string): void {
    commands.sendAction(name)
      .then(() => reportSuccess(`${label}指令已发送`))
      .catch((error) => reportError(`${label}指令失败`, error))
  }

  onUnmounted(stopControlLoop)

  return { sending, startControlLoop, stopControlLoop, action, reportSuccess, reportError }
}
