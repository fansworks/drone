<script setup lang="ts">
/** 应用外壳：桌面固定顶部导航，Android 固定底部导航。 */
import {
  Activity,
  Bluetooth,
  ListFilter,
  Plane,
  Settings,
} from 'lucide-vue-next'

import StatusBar from '@/components/StatusBar.vue'

const navItems = [
  { to: '/', label: '仪表盘', icon: Activity },
  { to: '/control', label: '控制', icon: Plane },
  { to: '/connection', label: '连接', icon: Bluetooth },
  { to: '/settings', label: '设置', icon: Settings },
  { to: '/logs', label: '日志', icon: ListFilter },
]
</script>

<template>
  <div class="min-h-screen">
    <header class="nav-panel inset-x-0 top-0 hidden h-16 items-center justify-between px-8 md:flex">
      <div class="flex items-center gap-3">
        <div class="h-9 w-9 rounded-xl bg-gradient-to-br from-accent-cyan to-accent-violet shadow-glow"></div>
        <div>
          <p class="text-base font-semibold tracking-wide text-slate-100">pyDrone 飞行控制台</p>
          <p class="text-xs text-slate-500">ESP32-S3 · MicroPython 迁移版</p>
        </div>
      </div>
      <nav class="flex items-center gap-2">
        <RouterLink
          v-for="item in navItems"
          :key="item.to"
          :to="item.to"
          class="flex items-center gap-2 rounded-lg px-3 py-2 text-sm text-slate-400 transition hover:bg-white/5 hover:text-slate-100"
          active-class="bg-accent-blue/20 text-accent-cyan"
        >
          <component :is="item.icon" class="h-4 w-4" />
          {{ item.label }}
        </RouterLink>
      </nav>
      <StatusBar />
    </header>

    <main class="mx-auto w-full max-w-7xl px-4 pb-24 pt-6 md:px-8 md:pb-10 md:pt-24">
      <RouterView />
    </main>

    <nav class="nav-panel inset-x-0 bottom-0 grid h-20 grid-cols-5 items-center border-t px-2 md:hidden">
      <RouterLink
        v-for="item in navItems"
        :key="item.to"
        :to="item.to"
        class="flex flex-col items-center gap-1 rounded-xl py-2 text-xs text-slate-400 transition active:scale-95"
        active-class="text-accent-cyan"
      >
        <component :is="item.icon" class="h-5 w-5" />
        {{ item.label }}
      </RouterLink>
    </nav>
  </div>
</template>
