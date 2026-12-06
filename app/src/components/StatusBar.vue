<script setup lang="ts">
/** 全局状态栏：显示链路、电量与告警状态。 */
import { computed } from 'vue'

import { useConnectionStore } from '@/stores/connection'
import { useFlightStore } from '@/stores/flight'

const connection = useConnectionStore()
const flight = useFlightStore()

const statusText = computed(() => {
  if (flight.lowBattery) return '低电量告警'
  if (connection.connected) return '链路正常'
  return '未连接'
})

const statusClass = computed(() => {
  if (flight.lowBattery) return 'bg-status-danger/20 text-status-danger'
  if (connection.connected) return 'bg-status-ok/20 text-status-ok'
  return 'bg-slate-700/40 text-slate-400'
})
</script>

<template>
  <div class="flex items-center gap-3 text-xs">
    <span class="rounded-full px-3 py-1" :class="statusClass">{{ statusText }}</span>
    <span class="text-slate-400">电压 {{ flight.telemetry.batteryVolt.toFixed(2) }} V</span>
    <span class="hidden text-slate-500 sm:inline">高度 {{ flight.telemetry.altitudeMeter.toFixed(2) }} m</span>
  </div>
</template>
