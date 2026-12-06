<script setup lang="ts">
/** 日志页：连接、命令与安全事件记录。 */
import { computed } from 'vue'

import { useLogsStore } from '@/stores/logs'

const logs = useLogsStore()
const rows = computed(() => logs.entries)

const levelClass: Record<string, string> = {
  info: 'text-accent-cyan',
  warn: 'text-status-warn',
  error: 'text-status-danger',
}
</script>

<template>
  <section class="space-y-6">
    <div class="flex flex-wrap items-end justify-between gap-4">
      <div>
        <h1 class="text-2xl font-semibold text-slate-100">运行日志</h1>
        <p class="mt-1 text-sm text-slate-400">最近 200 条连接与命令事件</p>
      </div>
      <el-button @click="logs.clear()">清空日志</el-button>
    </div>

    <div class="glass-card overflow-hidden">
      <el-table :data="rows" stripe style="width: 100%">
        <el-table-column prop="time" label="时间" width="110" />
        <el-table-column prop="level" label="级别" width="90">
          <template #default="{ row }">
            <span :class="levelClass[row.level]">{{ row.level.toUpperCase() }}</span>
          </template>
        </el-table-column>
        <el-table-column prop="message" label="事件" min-width="320" />
      </el-table>
      <p v-if="rows.length === 0" class="p-6 text-center text-sm text-slate-500">暂无日志</p>
    </div>
  </section>
</template>
