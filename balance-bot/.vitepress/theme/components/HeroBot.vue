<script setup lang="ts">
// The home page's hero picture: the Balance Bot logo (a robot head on one wheel) rocking and catching
// itself, smaller each swing, like the PID loop the bootcamp ends with. Its colours are the theme's, so
// it follows the light and dark themes; the eyes are cut out, so the page shows through them.
</script>

<template>
  <svg class="image-src hero-bot" viewBox="0 0 120 120" role="img" aria-label="The Balance Bot, a robot head on one wheel, rocking as it keeps its balance">
    <defs>
      <mask id="hb-eyes"><rect width="120" height="120" fill="#fff" /><circle cx="51" cy="40" r="5" fill="#000" /><circle cx="69" cy="40" r="5" fill="#000" /></mask>
    </defs>
    <line class="hb-guide" x1="60" y1="4" x2="60" y2="11" />
    <line class="hb-ground" x1="28" y1="112" x2="92" y2="112" />
    <g class="hb-sway">
      <line class="hb-plumb" x1="60" y1="80" x2="60" y2="14" stroke-dasharray="2 4" />
      <rect class="hb-fill" x="36" y="20" width="48" height="44" rx="14" mask="url(#hb-eyes)" />
      <rect class="hb-fill" x="55" y="63" width="10" height="13" />
    </g>
    <circle class="hb-wheel" cx="60" cy="94" r="14" />
    <g class="hb-roll"><circle class="hb-notch" cx="60" cy="80" r="2" /></g>
    <circle class="hb-fill" cx="60" cy="94" r="3" />
  </svg>
</template>

<style>
.VPHero .hero-bot { width: 100%; height: auto; overflow: visible; }
.hero-bot line, .hero-bot path { fill: none; stroke-linecap: round; }
.hero-bot .hb-guide { stroke: var(--vp-c-text-3); stroke-width: 2; }
.hero-bot .hb-ground { stroke: var(--vp-c-divider); stroke-width: 2.5; }
.hero-bot .hb-plumb { stroke: var(--vp-c-brand-1); stroke-opacity: .6; stroke-width: 1.5; }
.hero-bot .hb-fill { fill: var(--vp-c-brand-1); }
.hero-bot .hb-wheel { fill: none; stroke: var(--vp-c-brand-1); stroke-width: 7; }
.hero-bot .hb-notch { fill: var(--vp-c-text-1); }

.hero-bot .hb-sway, .hero-bot .hb-roll { transform-box: view-box; transform-origin: 60px 94px; }
.hero-bot .hb-sway { transform: rotate(-10deg); animation: hb-sway 3.6s ease-in-out infinite; }
.hero-bot .hb-roll { transform: rotate(-60deg); animation: hb-roll 3.6s ease-in-out infinite; }
@keyframes hb-sway { 0%, 100% { transform: rotate(-10deg); } 22% { transform: rotate(7deg); } 42% { transform: rotate(-5deg); } 60% { transform: rotate(3deg); } 78% { transform: rotate(-2deg); } }
@keyframes hb-roll { 0%, 100% { transform: rotate(-60deg); } 22% { transform: rotate(45deg); } 42% { transform: rotate(-30deg); } 60% { transform: rotate(18deg); } 78% { transform: rotate(-12deg); } }
.VPHero .image-container:hover .hb-sway, .VPHero .image-container:hover .hb-roll { animation-duration: 1.8s; }
@media (prefers-reduced-motion: reduce) {
  .hero-bot .hb-sway, .hero-bot .hb-roll { animation: none; }
}
</style>
