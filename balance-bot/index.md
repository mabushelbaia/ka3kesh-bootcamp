---
# The home page. $title, $code, $name and $tagline are filled in from lab.config.mts, so this file rarely
# needs editing. Below the hero, the section strip and the footer come from theme/index.ts.
layout: home

hero:
  name: $title
  text: ESP32 Bootcamp
  tagline: $tagline
  image:
    src: /logo.svg
    # Drawn by theme/components/HeroBot.vue (the robot, animated); this file is the fallback
    alt: $title
  actions:
    - theme: brand
      text: Start the bootcamp
      link: /experiments/
    - theme: alt
      text: Setup guide
      link: /setup/
---
