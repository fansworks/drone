import { defineStore } from 'pinia'
import { ref } from 'vue'

import type { LinkType } from '@/types/protocol'

/** 连接状态仓库。 */
export const useConnectionStore = defineStore('connection', () => {
  const linkType = ref<LinkType>('udp')
  const host = ref('192.168.4.1')
  const port = ref(2390)
  const connected = ref(false)
  const mockRunning = ref(false)
  const bleStatus = ref('未查询')

  function reset(): void {
    connected.value = false
    mockRunning.value = false
  }

  return { linkType, host, port, connected, mockRunning, bleStatus, reset }
})
