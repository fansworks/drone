import { describe, expect, it } from 'vitest'
import { mount } from '@vue/test-utils'
import { createPinia, setActivePinia } from 'pinia'

import App from '../App.vue'

describe('应用外壳', () => {
  it('应渲染飞行控制台标题', () => {
    setActivePinia(createPinia())

    const wrapper = mount(App, {
      global: {
        stubs: {
          RouterLink: true,
          RouterView: true,
        },
      },
    })

    expect(wrapper.text()).toContain('pyDrone 飞行控制台')
  })
})
