<script setup lang="ts">
// The home page's hero picture: the Balance Bot rocking on its wheel and catching itself, smaller each
// swing, like the PID loop the bootcamp ends with. The same robot as the logo and the landing page's
// tile; its colours are the theme's, so it follows the light and dark themes.
</script>

<template>
  <svg class="image-src hero-bot" viewBox="0 0 120 120" role="img" aria-label="A two-wheeled balancing robot rocking on its wheel">
    <path class="hb-guide" d="M25 27.4A70 70 0 0 1 95 27.4" stroke-dasharray="0.5 6" />
    <line class="hb-guide" x1="60" y1="12" x2="60" y2="21" />
    <line class="hb-ground" x1="26" y1="104" x2="94" y2="104" />
    <g class="hb-sway">
      <line class="hb-plumb" x1="60" y1="74" x2="60" y2="22" stroke-dasharray="2 4" />
      <rect class="hb-body" x="45" y="27" width="30" height="54" rx="8" />
      <line class="hb-line" x1="45" y1="46" x2="75" y2="46" />
      <line class="hb-line" x1="45" y1="63" x2="75" y2="63" />
      <circle class="hb-eye" cx="54" cy="36.5" r="2.6" />
      <circle class="hb-eye" cx="66" cy="36.5" r="2.6" />
      <rect class="hb-fill" x="53" y="53" width="14" height="3" rx="1.5" />
      <circle class="hb-fill" cx="60" cy="18" r="4.5" />
    </g>
    <circle class="hb-wheel" cx="60" cy="88" r="14" />
    <g class="hb-roll"><line class="hb-notch" x1="60" y1="88" x2="60" y2="78" /></g>
    <circle class="hb-fill" cx="60" cy="88" r="3" />
  </svg>
</template>

<style>
.VPHero .hero-bot { width: 100%; height: auto; overflow: visible; }
.hero-bot line, .hero-bot path { fill: none; stroke-linecap: round; }
.hero-bot .hb-guide { stroke: var(--vp-c-text-3); stroke-width: 2; }
.hero-bot .hb-ground { stroke: var(--vp-c-divider); stroke-width: 2.5; }
.hero-bot .hb-plumb { stroke: var(--vp-c-brand-1); stroke-opacity: .6; stroke-width: 1.5; }
.hero-bot .hb-body { fill: var(--vp-c-brand-soft); stroke: var(--vp-c-brand-1); stroke-width: 3; }
.hero-bot .hb-line { stroke: var(--vp-c-brand-1); stroke-width: 2.5; }
.hero-bot .hb-eye { fill: var(--vp-c-text-1); }
.hero-bot .hb-fill { fill: var(--vp-c-brand-1); }
.hero-bot .hb-wheel { fill: var(--vp-c-bg); stroke: var(--vp-c-brand-1); stroke-width: 3; }
.hero-bot .hb-notch { stroke: var(--vp-c-text-1); stroke-width: 2.5; }

.hero-bot .hb-sway, .hero-bot .hb-roll { transform-box: view-box; transform-origin: 60px 88px; }
.hero-bot .hb-sway { transform: rotate(-10deg); animation: hb-sway 3.6s ease-in-out infinite; }
.hero-bot .hb-roll { transform: rotate(-60deg); animation: hb-roll 3.6s ease-in-out infinite; }
@keyframes hb-sway { 0%, 100% { transform: rotate(-10deg); } 22% { transform: rotate(7deg); } 42% { transform: rotate(-5deg); } 60% { transform: rotate(3deg); } 78% { transform: rotate(-2deg); } }
@keyframes hb-roll { 0%, 100% { transform: rotate(-60deg); } 22% { transform: rotate(45deg); } 42% { transform: rotate(-30deg); } 60% { transform: rotate(18deg); } 78% { transform: rotate(-12deg); } }
.VPHero .image-container:hover .hb-sway, .VPHero .image-container:hover .hb-roll { animation-duration: 1.8s; }
@media (prefers-reduced-motion: reduce) {
  .hero-bot .hb-sway, .hero-bot .hb-roll { animation: none; }
}
</style>
