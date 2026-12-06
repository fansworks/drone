import { onMounted, onUnmounted } from 'vue'

import { onTelemetry } from '@/api/tauri'
import { useFlightStore } from '@/stores/flight'

/** 订阅 Rust 遥测事件，界面只消费节流后的快照。 */
export function useTelemetry(): void {
  const flight = useFlightStore()
  let unsubscribe: (() => void) | undefined

  onMounted(() => {
    onTelemetry((snapshot) => flight.setTelemetry(snapshot)).then((stop) => {
      unsubscribe = stop
    })
  })

  onUnmounted(() => {
    unsubscribe?.()
  })
}
