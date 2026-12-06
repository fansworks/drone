<script setup lang="ts">
/** 仪表盘：姿态、高度、电量与遥测曲线。 */
import { computed, ref, watch } from 'vue'
import VChart from 'vue-echarts'
import { use } from 'echarts/core'
import { LineChart } from 'echarts/charts'
import { GridComponent, TooltipComponent } from 'echarts/components'
import { CanvasRenderer } from 'echarts/renderers'

import TelemetryCard from '@/components/TelemetryCard.vue'
import { useTelemetry } from '@/composables/useTelemetry'
import { useFlightStore } from '@/stores/flight'

use([
  LineChart,
  GridComponent,
  TooltipComponent,
  CanvasRenderer,
])

const flight = useFlightStore()
useTelemetry()

const history = ref<number[]>(Array(30).fill(0))

watch(
  () => flight.telemetry.rollDeg,
  (value) => {
    history.value.push(value)
    if (history.value.length > 30) history.value.shift()
  },
)

const chartOption = computed(() => ({
  backgroundColor: 'transparent',
  grid: { left: 36, right: 12, top: 20, bottom: 24 },
  tooltip: { trigger: 'axis' as const },
  xAxis: { type: 'category' as const, data: history.value.map((_, i) => i), show: false },
  yAxis: {
    type: 'value' as const,
    min: -90,
    max: 90,
    splitLine: { lineStyle: { color: 'rgba(148,163,184,0.12)' } },
    axisLabel: { color: '#94A3B8' },
  },
  series: [
    {
      name: '横滚角',
      type: 'line' as const,
      smooth: true,
      showSymbol: false,
      data: history.value,
      lineStyle: { color: '#38BDF8', width: 2 },
      areaStyle: { color: 'rgba(56,189,248,0.16)' },
    },
  ],
}))

const attitudeText = computed(() => {
  const t = flight.telemetry
  return `R ${t.rollDeg.toFixed(1)}° / P ${t.pitchDeg.toFixed(1)}° / Y ${t.yawDeg.toFixed(1)}°`
})
</script>

<template>
  <section class="space-y-6">
    <div class="flex flex-wrap items-end justify-between gap-4">
      <div>
        <h1 class="text-2xl font-semibold text-slate-100">飞行仪表盘</h1>
        <p class="mt-1 text-sm text-slate-400">实时姿态、高度、电池与链路状态</p>
      </div>
      <p class="rounded-xl bg-white/5 px-4 py-2 font-mono text-sm text-accent-cyan">{{ attitudeText }}</p>
    </div>

    <el-alert
      v-if="flight.lowBattery"
      title="电池电压低于 3.10 V，请尽快降落"
      type="error"
      show-icon
      :closable="false"
    />

    <div class="grid gap-4 sm:grid-cols-2 lg:grid-cols-4">
      <TelemetryCard title="横滚角" :value="flight.telemetry.rollDeg.toFixed(2)" unit="°" />
      <TelemetryCard title="俯仰角" :value="flight.telemetry.pitchDeg.toFixed(2)" unit="°" tone="green" />
      <TelemetryCard title="相对高度" :value="flight.altitudeText" tone="cyan" />
      <TelemetryCard title="电池电压" :value="flight.batteryText" :tone="flight.lowBattery ? 'red' : 'green'" />
    </div>

    <div class="glass-card p-5">
      <div class="mb-3 flex items-center justify-between">
        <h2 class="text-lg font-semibold text-slate-100">横滚角趋势</h2>
        <span class="text-xs text-slate-500">最近 30 帧遥测</span>
      </div>
      <VChart :option="chartOption" autoresize class="h-64 w-full" />
    </div>

    <div class="grid gap-4 md:grid-cols-2">
      <TelemetryCard title="遥控器 Roll" :value="flight.telemetry.controlRoll.toFixed(1)" />
      <TelemetryCard title="遥控器 Pitch" :value="flight.telemetry.controlPitch.toFixed(1)" tone="green" />
      <TelemetryCard title="遥控器 Yaw" :value="flight.telemetry.controlYaw.toFixed(2)" tone="amber" />
      <TelemetryCard title="遥控器推力" :value="flight.telemetry.controlThrust.toFixed(1)" tone="cyan" />
    </div>
  </section>
</template>
