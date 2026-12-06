import { createRouter, createWebHistory } from 'vue-router'

// 遥控器页面路由。
const router = createRouter({
  history: createWebHistory(import.meta.env.BASE_URL),
  routes: [
    {
      path: '/',
      name: 'dashboard',
      component: () => import('@/views/DashboardView.vue'),
      meta: { title: '仪表盘' },
    },
    {
      path: '/control',
      name: 'control',
      component: () => import('@/views/ControlView.vue'),
      meta: { title: '控制' },
    },
    {
      path: '/connection',
      name: 'connection',
      component: () => import('@/views/ConnectionView.vue'),
      meta: { title: '连接' },
    },
    {
      path: '/settings',
      name: 'settings',
      component: () => import('@/views/SettingsView.vue'),
      meta: { title: '设置' },
    },
    {
      path: '/logs',
      name: 'logs',
      component: () => import('@/views/LogsView.vue'),
      meta: { title: '日志' },
    },
  ],
})

export default router
