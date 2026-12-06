import dgram from 'node:dgram'

// 本地 UDP 模拟飞控：接收 8 字节控制包，回传 18 字节状态包。
// 用于无真机环境下验证遥控器连接、控制循环与遥测展示。

const port = Number(process.env.MOCK_PORT || 2390)
const BIAS = 32768
const STATE_SIZE = 18

function biased(value) {
  const result = ((value + BIAS) & 0xffff)
  return [(result >> 8) & 0xff, result & 0xff]
}

function buildState(tick) {
  const values = [
    (tick % 1800) - 900,
    ((tick / 2) % 900) - 450,
    (tick % 3600) - 1800,
    0,
    0,
    0,
    50,
    380,
    tick % 120,
  ]
  const packet = Buffer.alloc(STATE_SIZE)
  values.forEach((value, index) => {
    const [high, low] = biased(Math.round(value))
    packet[index * 2] = high
    packet[index * 2 + 1] = low
  })
  return packet
}

let tick = 0
const socket = dgram.createSocket('udp4')

socket.on('message', (message, remote) => {
  tick += 1
  console.log(`收到控制包 ${message.length} 字节，来自 ${remote.address}:${remote.port}`)
  socket.send(buildState(tick), remote.port, remote.address)
})

socket.on('listening', () => {
  const address = socket.address()
  console.log(`模拟飞控已启动：${address.address}:${address.port}`)
})

socket.bind(port, '127.0.0.1')
