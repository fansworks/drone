<script setup lang="ts">
/** 设置页：本地偏好与告警阈值。设置仅影响当前应用，不写入飞控。 */
import { ref } from 'vue'
import { ElMessage } from 'element-plus'

import { useConnectionStore } from '@/stores/connection'
import { useLogsStore } from '@/stores/logs'

const connection = useConnectionStore()
const logs = useLogsStore()

const lowBatteryThreshold = ref(3.1)
const showTelemetryCurve = ref(true)
const compactLayout = ref(false)
const logLevel = ref('info')

function save(): void {
  logs.add('info', `设置已保存：低电量阈值 ${lowBatteryThreshold.value} V，日志级别 ${logLevel.value}`)
  ElMessage.success('本地设置已保存')
}
</script>

<template>
  <section class="space-y-6">
    <div>
      <h1 class="text-2xl font-semibold text-slate-100">应用设置</h1>
      <p class="mt-1 text-sm text-slate-400">当前设置仅保存在应用运行期，不会修改飞控参数。</p>
    </div>

    <div class="glass-card max-w-3xl space-y-6 p-6">
      <div>
        <label class="mb-2 block text-sm text-slate-300">默认 UDP 地址</label>
        <input v-model="connection.host" class="w-full rounded-lg border border-white/10 bg-space-950/70 px-3 py-2 text-sm text-slate-100 outline-none focus:border-accent-cyan" />
      </div>

      <div>
        <label class="mb-2 block text-sm text-slate-300">低电量告警阈值（V）</label>
        <input v-model.number="lowBatteryThreshold" type="number" step="0.1" class="w-full rounded-lg border border-white/10 bg-space-950/70 px-3 py-2 text-sm text-slate-100 outline-none focus:border-accent-cyan" />
      </div>

      <div class="flex flex-wrap items-center justify-between gap-4">
        <span class="text-sm text-slate-300">显示遥测曲线</span>
        <el-switch v-model="showTelemetryCurve" />
      </div>

      <div class="flex flex-wrap items-center justify-between gap-4">
        <span class="text-sm text-slate-300">紧凑布局</span>
        <el-switch v-model="compactLayout" />
      </div>

      <div>
        <label class="mb-2 block text-sm text-slate-300">日志级别</label>
        <el-select v-model="logLevel" class="w-full">
          <el-option label="信息" value="info" />
          <el-option label="警告" value="warn" />
          <el-option label="错误" value="error" />
        </el-select>
      </div>

      <el-button type="primary" @click="save">保存设置</el-button>
    </div>
  </section>
</template>
