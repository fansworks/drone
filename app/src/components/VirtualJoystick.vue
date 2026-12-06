<script setup lang="ts">
/** 虚拟摇杆：输出 [-100, 100] 的二维控制量。 */
import { computed, ref } from 'vue'

const emit = defineEmits<{
  change: [value: { x: number; y: number }]
}>()

const area = ref<HTMLElement | null>(null)
const knobX = ref(0)
const knobY = ref(0)
const active = ref(false)

const knobStyle = computed(() => ({ transform: `translate(${knobX.value}px, ${knobY.value}px)` }))

function clamp(value: number, min: number, max: number): number {
  return Math.min(max, Math.max(min, value))
}

function updateFromPointer(event: PointerEvent): void {
  if (!area.value) return
  const rect = area.value.getBoundingClientRect()
  const radius = Math.min(rect.width, rect.height) / 2 - 24
  const dx = clamp(event.clientX - rect.left - rect.width / 2, -radius, radius)
  const dy = clamp(event.clientY - rect.top - rect.height / 2, -radius, radius)
  knobX.value = dx
  knobY.value = dy
  emit('change', {
    x: Math.round((dx / radius) * 100),
    y: Math.round((-dy / radius) * 100),
  })
}

function onPointerDown(event: PointerEvent): void {
  active.value = true
  area.value?.setPointerCapture(event.pointerId)
  updateFromPointer(event)
}

function onPointerMove(event: PointerEvent): void {
  if (active.value) updateFromPointer(event)
}

function onPointerUp(): void {
  active.value = false
  knobX.value = 0
  knobY.value = 0
  emit('change', { x: 0, y: 0 })
}
</script>

<template>
  <div
    ref="area"
    class="relative mx-auto h-52 w-52 cursor-crosshair touch-none rounded-full border border-accent-cyan/30 bg-space-900/70 shadow-glow"
    @pointerdown="onPointerDown"
    @pointermove="onPointerMove"
    @pointerup="onPointerUp"
    @pointercancel="onPointerUp"
  >
    <div class="absolute inset-6 rounded-full border border-white/10"></div>
    <div class="absolute left-1/2 top-1/2 h-px w-full bg-white/5"></div>
    <div class="absolute left-1/2 top-1/2 h-full w-px bg-white/5"></div>
    <div
      class="absolute left-1/2 top-1/2 h-12 w-12 -translate-x-1/2 -translate-y-1/2 rounded-full border border-accent-cyan/60 bg-accent-blue/40 shadow-glow transition-transform duration-75"
      :style="knobStyle"
    ></div>
  </div>
</template>
