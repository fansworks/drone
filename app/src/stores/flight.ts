import { defineStore } from 'pinia'
import { computed, ref } from 'vue'

import type { TelemetrySnapshot } from '@/types/protocol'

/** 默认遥测快照，浏览器预览模式下也能展示完整界面。 */
export const emptyTelemetry: TelemetrySnapshot = {
  rollDeg: 0,
  pitchDeg: 0,
  yawDeg: 0,
  controlRoll: 0,
  controlPitch: 0,
  controlYaw: 0,
  controlThrust: 0,
  batteryVolt: 3.8,
  altitudeMeter: 0,
  linked: false,
}

/** 飞行遥测仓库。 */
export const useFlightStore = defineStore('flight', () => {
  const telemetry = ref<TelemetrySnapshot>({ ...emptyTelemetry })

  const lowBattery = computed(() => telemetry.value.batteryVolt > 0 && telemetry.value.batteryVolt < 3.1)
  const altitudeText = computed(() => `${telemetry.value.altitudeMeter.toFixed(2)} m`)
  const batteryText = computed(() => `${telemetry.value.batteryVolt.toFixed(2)} V`)

  function setTelemetry(snapshot: TelemetrySnapshot): void {
    telemetry.value = snapshot
  }

  function reset(): void {
    telemetry.value = { ...emptyTelemetry }
  }

  return { telemetry, lowBattery, altitudeText, batteryText, setTelemetry, reset }
})
