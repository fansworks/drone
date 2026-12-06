<script setup lang="ts">
/** 控制页：虚拟摇杆、动作按钮与安全确认。 */
import { onUnmounted, reactive } from 'vue'
import { ElMessage, ElMessageBox } from 'element-plus'

import VirtualJoystick from '@/components/VirtualJoystick.vue'
import { useFlightCommands } from '@/composables/useFlightCommands'
import { useConnectionStore } from '@/stores/connection'

const connection = useConnectionStore()
const controls = reactive({ roll: 0, pitch: 0, yaw: 0, thrust: 0 })

const { sending, startControlLoop, stopControlLoop, action, reportError } = useFlightCommands()

function onLeft(value: { x: number; y: number }): void {
  controls.roll = value.x
  controls.pitch = value.y
}

function onRight(value: { x: number; y: number }): void {
  controls.yaw = value.x
  controls.thrust = value.y
}

function toggleControl(): void {
  if (!connection.connected) {
    ElMessage.warning('请先连接飞控或启动模拟设备')
    return
  }
  if (sending.value) {
    stopControlLoop()
    ElMessage.info('控制循环已停止')
  } else {
    startControlLoop(() => ({ ...controls }))
    ElMessage.success('控制循环已启动，周期 50ms')
  }
}

function takeOff(): void {
  ElMessageBox.confirm('确认起飞？请确保飞行器周围无人且处于安全区域。', '起飞确认', {
    confirmButtonText: '确认起飞',
    cancelButtonText: '取消',
    type: 'warning',
  })
    .then(() => action('take_off', '起飞'))
    .catch((error) => {
      if (error !== 'cancel') reportError('起飞确认失败', error)
    })
}

function land(): void {
  action('land', '降落')
}

function emergencyStop(): void {
  action('stop', '急停')
}

onUnmounted(stopControlLoop)
</script>

<template>
  <section class="space-y-6">
    <div>
      <h1 class="text-2xl font-semibold text-slate-100">遥控器控制</h1>
      <p class="mt-1 text-sm text-slate-400">左摇杆控制横滚与俯仰，右摇杆控制偏航与推力。</p>
    </div>

    <div class="grid gap-6 lg:grid-cols-2">
      <div class="glass-card p-6">
        <h2 class="mb-4 text-sm font-medium text-slate-300">左摇杆 · Roll / Pitch</h2>
        <VirtualJoystick @change="onLeft" />
        <p class="mt-4 text-center font-mono text-sm text-slate-400">
          R {{ controls.roll }} · P {{ controls.pitch }}
        </p>
      </div>
      <div class="glass-card p-6">
        <h2 class="mb-4 text-sm font-medium text-slate-300">右摇杆 · Yaw / Thrust</h2>
        <VirtualJoystick @change="onRight" />
        <p class="mt-4 text-center font-mono text-sm text-slate-400">
          Y {{ controls.yaw }} · T {{ controls.thrust }}
        </p>
      </div>
    </div>

    <div class="glass-card flex flex-wrap items-center gap-3 p-5">
      <el-button :type="sending ? 'warning' : 'primary'" @click="toggleControl">
        {{ sending ? '停止控制循环' : '启动控制循环' }}
      </el-button>
      <el-button type="success" @click="takeOff">起飞</el-button>
      <el-button @click="land">降落</el-button>
      <el-button type="danger" class="!ml-auto" @click="emergencyStop">紧急停止</el-button>
    </div>

    <p class="text-xs leading-6 text-slate-500">
      安全提示：当前应用不做真机验证，起飞前必须完成硬件接线、电机方向、传感器参数与失联保护检查。
    </p>
  </section>
</template>
