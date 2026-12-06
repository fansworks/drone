<script setup lang="ts">
/** 遥测卡片：展示单项飞行数据，使用 Tailwind 做微动效。 */
const props = defineProps<{
  title: string
  value: string
  unit?: string
  tone?: 'cyan' | 'green' | 'amber' | 'red'
}>()

const toneClass = {
  cyan: 'text-accent-cyan',
  green: 'text-status-ok',
  amber: 'text-status-warn',
  red: 'text-status-danger',
}
</script>

<template>
  <article class="glass-card flex min-h-[110px] flex-col justify-between p-4 transition-transform duration-300 hover:-translate-y-1">
    <p class="text-sm text-slate-400">{{ props.title }}</p>
    <p class="flex items-baseline gap-2">
      <span class="text-2xl font-semibold tracking-tight" :class="toneClass[props.tone ?? 'cyan']">
        {{ props.value }}
      </span>
      <span v-if="props.unit" class="text-xs text-slate-500">{{ props.unit }}</span>
    </p>
  </article>
</template>
