import type { Config } from 'tailwindcss'
import animate from 'tailwindcss-animate'

// Tailwind 作为 Element Plus 的辅助样式层，负责布局、间距、渐变与微动效。
export default {
  content: ['./index.html', './src/**/*.{vue,js,ts,jsx,tsx}'],
  theme: {
    extend: {
      colors: {
        space: {
          950: '#0B1220',
          900: '#111827',
          800: '#1E293B',
        },
        accent: {
          cyan: '#38BDF8',
          blue: '#2563EB',
          violet: '#7C3AED',
        },
        status: {
          ok: '#22C55E',
          warn: '#F59E0B',
          danger: '#EF4444',
        },
      },
      fontFamily: {
        sans: ['"Noto Sans SC"', '"Source Han Sans SC"', 'ui-sans-serif', 'system-ui'],
      },
      boxShadow: {
        glow: '0 0 30px rgba(14, 165, 233, 0.25)',
      },
      keyframes: {
        float: {
          '0%, 100%': { transform: 'translateY(0)' },
          '50%': { transform: 'translateY(-4px)' },
        },
      },
      animation: {
        float: 'float 4s ease-in-out infinite',
      },
    },
  },
  plugins: [animate],
} satisfies Config
