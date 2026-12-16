// Everything about this bootcamp in one place. Edit this file, then write pages in experiments/ and setup/:
// the sidebar, the Overview, the home page, link previews, the favicon and app icons all
// follow from it. Built from ECE-Birzeit/lab-template; see README.md.
import type { DefaultTheme } from 'vitepress'

type Link = DefaultTheme.SidebarItem

export default {
  code: 'Ka3kesh',
  name: 'ESP32 Balance Bot Bootcamp',
  // The short name: the nav bar, the home page's heading, browser tabs and the installed app
  title: 'Balance Bot',

  host: 'ka3kesh.birzeit.me',
  repo: 'mabushelbaia/ka3kesh-bootcamp',

  platform: 'ESP32 · Arduino · Self-balancing robot',

  // The logo's colours: its deep teal on white, its cyan on the dark theme
  accent: { light: '#06717d', dark: '#83e9e6' },

  pinout: { boards: [{ key: 'devkitv1', label: 'ESP32 DevKit V1 (kit)' }], width: 1600 } as null | { boards: { key: string; label: string }[]; width: number },

  manual: null as string | null,

  analytics: 'G-K834Q72PP9',

  tagline: 'Two days, one robot: wire an ESP32 to motors, encoders and a gyro, then close the loop with PID until it stands on two wheels.',
  topics: 'Day 1: ESP32, motors and driver, encoders, gyro. Day 2: PID, balancing and tuning.',

  // Sessions that aren't written yet, listed (dimmed, without a link) in the Overview
  planned: [] as { n: number; title: string; topics: string }[],

  downloads: [
    { text: 'Arduino IDE', link: 'https://www.arduino.cc/en/software' },
    { text: 'ESP32 Arduino core', link: 'https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html' },
  ] as Link[],

  docs: [
    { text: 'L298 datasheet (PDF)', link: 'https://www.st.com/resource/en/datasheet/l298.pdf' },
    { text: 'MPU-6050 register map (PDF)', link: 'https://invensense.tdk.com/wp-content/uploads/2015/02/MPU-6000-Register-Map1.pdf' },
    { text: 'ESP32 datasheet (PDF)', link: 'https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf' },
  ] as Link[],
}
