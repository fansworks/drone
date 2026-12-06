<script setup lang="ts">
/** 连接页：链路配置与协议提示。 */
import ConnectionPanel from '@/components/ConnectionPanel.vue'
import { useConnectionStore } from '@/stores/connection'

const connection = useConnectionStore()
</script>

<template>
  <section class="space-y-6">
    <div>
      <h1 class="text-2xl font-semibold text-slate-100">链路连接</h1>
      <p class="mt-1 text-sm text-slate-400">配置 UDP 地址，或使用本地模拟设备验证界面与协议。</p>
    </div>

    <ConnectionPanel />

    <div class="glass-card grid gap-4 p-5 text-sm text-slate-400 md:grid-cols-3">
      <div>
        <p class="text-slate-200">飞控 AP</p>
        <p class="mt-1 font-mono text-xs">pyDrone / 无密码</p>
      </div>
      <div>
        <p class="text-slate-200">UDP 端口</p>
        <p class="mt-1 font-mono text-xs">{{ connection.port }} · 周期 50ms</p>
      </div>
      <div>
        <p class="text-slate-200">协议包</p>
        <p class="mt-1 font-mono text-xs">控制 8B / 状态 18B</p>
      </div>
    </div>
  </section>
</template>
