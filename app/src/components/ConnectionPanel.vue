<script setup lang="ts">
/** 连接面板：UDP 连接、模拟设备与 BLE 状态查询。 */
import { ElMessage } from 'element-plus'

import { commands } from '@/api/tauri'
import { useConnectionStore } from '@/stores/connection'
import { useLogsStore } from '@/stores/logs'

const connection = useConnectionStore()
const logs = useLogsStore()

function handleError(message: string, error: unknown): void {
  const detail = error instanceof Error ? error.message : String(error)
  console.error(message, error)
  logs.add('error', `${message}：${detail}`)
  ElMessage.error(`${message}：${detail}`)
}

function connect(): void {
  commands.connectUdp(connection.host, connection.port)
    .then((message) => {
      connection.connected = true
      logs.add('info', message)
      ElMessage.success(message)
    })
    .catch((error) => handleError('UDP 连接失败', error))
}

function disconnect(): void {
  commands.disconnect()
    .then((message) => {
      connection.reset()
      logs.add('info', message)
      ElMessage.info(message)
    })
    .catch((error) => handleError('断开失败', error))
}

function startMock(): void {
  commands.startMock(connection.port)
    .then((message) => {
      connection.mockRunning = true
      connection.host = '127.0.0.1'
      logs.add('info', message)
      ElMessage.success(message)
    })
    .catch((error) => handleError('模拟设备启动失败', error))
}

function stopMock(): void {
  commands.stopMock()
    .then((message) => {
      connection.mockRunning = false
      logs.add('info', message)
      ElMessage.info(message)
    })
    .catch((error) => handleError('模拟设备停止失败', error))
}

function queryBle(): void {
  commands.getBleStatus()
    .then((message) => {
      connection.bleStatus = message
      logs.add('info', message)
    })
    .catch((error) => handleError('BLE 状态查询失败', error))
}
</script>

<template>
  <section class="glass-card p-5">
    <header class="mb-4 flex items-center justify-between">
      <div>
        <h2 class="text-lg font-semibold text-slate-100">链路连接</h2>
        <p class="mt-1 text-sm text-slate-400">UDP 为全平台基线，模拟模式用于无真机验证。</p>
      </div>
      <span class="rounded-full bg-accent-blue/20 px-3 py-1 text-xs text-accent-cyan">
        {{ connection.connected ? '已连接' : '待连接' }}
      </span>
    </header>

    <div class="flex flex-col gap-4 md:flex-row">
      <label class="flex-1">
        <span class="mb-1 block text-xs text-slate-400">飞控地址</span>
        <input v-model="connection.host" class="w-full rounded-lg border border-white/10 bg-space-950/70 px-3 py-2 text-sm text-slate-100 outline-none focus:border-accent-cyan" />
      </label>
      <label class="w-full md:w-32">
        <span class="mb-1 block text-xs text-slate-400">UDP 端口</span>
        <input v-model.number="connection.port" type="number" class="w-full rounded-lg border border-white/10 bg-space-950/70 px-3 py-2 text-sm text-slate-100 outline-none focus:border-accent-cyan" />
      </label>
    </div>

    <div class="mt-5 flex flex-wrap gap-3">
      <el-button type="primary" :disabled="connection.connected" @click="connect">连接 UDP</el-button>
      <el-button :disabled="!connection.connected" @click="disconnect">断开</el-button>
      <el-button v-if="!connection.mockRunning" @click="startMock">启动模拟设备</el-button>
      <el-button v-else @click="stopMock">停止模拟设备</el-button>
      <el-button @click="queryBle">查询 BLE</el-button>
    </div>

    <p class="mt-4 rounded-lg bg-space-950/60 p-3 text-xs leading-6 text-slate-400">
      BLE 状态：{{ connection.bleStatus }}。真实 BLE 适配将在具备平台工具链后接入，当前版本不阻塞 UDP 使用。
    </p>
  </section>
</template>
