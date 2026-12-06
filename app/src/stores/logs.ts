import { defineStore } from 'pinia'
import { ref } from 'vue'

import type { LogEntry, LogLevel } from '@/types/protocol'

/** 运行日志仓库。 */
export const useLogsStore = defineStore('logs', () => {
  const entries = ref<LogEntry[]>([])
  let nextId = 1

  function add(level: LogLevel, message: string): void {
    entries.value.unshift({
      id: nextId++,
      time: new Date().toLocaleTimeString('zh-CN', { hour12: false }),
      level,
      message,
    })
    if (entries.value.length > 200) {
      entries.value.pop()
    }
  }

  function clear(): void {
    entries.value = []
  }

  return { entries, add, clear }
})
