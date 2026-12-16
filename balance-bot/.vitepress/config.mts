// The site config. Nothing here is specific to one lab: it all comes from lab.config.mts.
import { defineConfig } from 'vitepress'
import { withPwa } from '@vite-pwa/vitepress'
import { fileURLToPath } from 'node:url'
import lab from '../lab.config.mts'
import { linkPreviews } from './og.mts'
import { all, experimentEdges, sidebar } from './lab.mts'

const srcDir = fileURLToPath(new URL('..', import.meta.url))
const edges = experimentEdges(srcDir)
// The address this bootcamp is served under, on the site that also holds the landing page and the
// other bootcamps: ka3kesh.birzeit.me/balance-bot/. The deploy workflow sets BASE_PATH to the same.
const base = process.env.BASE_PATH || '/balance-bot/'
// The bootcamp's own address, for link previews and the sitemap: https://ka3kesh.birzeit.me/balance-bot
const site = `${lab.host}${base.replace(/\/$/, '')}`
const short = lab.code
const description = `The ${lab.code} ${lab.name}: step-by-step guides, Birzeit University.`

// Per-experiment link previews, drawn at build time (see og.mts)
const og = linkPreviews({ code: short, name: lab.name, host: site, accent: lab.accent.dark, platform: lab.platform })

// The lab colour as VitePress brand colours: three shades each for the light and dark themes
function mix(hex: string, other: string, t: number) {
  const a = hex.match(/\w\w/g)!.map((x) => parseInt(x, 16)), b = other.match(/\w\w/g)!.map((x) => parseInt(x, 16))
  return '#' + a.map((v, i) => Math.round(v + (b[i] - v) * t).toString(16).padStart(2, '0')).join('')
}
const L = lab.accent.light, D = lab.accent.dark
const brand = `:root{--vp-c-brand-1:${mix(L, '#000000', 0.25)};--vp-c-brand-2:${L};--vp-c-brand-3:${L};--vp-c-brand-soft:${L}24;--vp-button-brand-bg:${L};--vp-button-brand-hover-bg:${mix(L, '#000000', 0.25)};--vp-button-brand-active-bg:${mix(L, '#000000', 0.4)};--vp-home-hero-name-color:${L}}
.dark{--vp-c-brand-1:${D};--vp-c-brand-2:${mix(D, '#000000', 0.2)};--vp-c-brand-3:${mix(D, '#000000', 0.45)};--vp-c-brand-soft:${D}29;--vp-button-brand-bg:${mix(D, '#000000', 0.45)};--vp-button-brand-hover-bg:${mix(D, '#000000', 0.25)};--vp-button-brand-active-bg:${mix(D, '#000000', 0.2)};--vp-home-hero-name-color:${D}}`

// Words in index.md's front matter that are filled from lab.config.mts
const tokens: Record<string, string> = { $title: lab.title, $code: short, $name: lab.name, $platform: lab.platform, $tagline: lab.tagline, $manual: lab.manual ? `./${lab.manual}` : '' }
function fill(v: any): any {
  if (typeof v === 'string') return v.replace(/\$(title|code|name|platform|tagline|manual)\b/g, (m) => tokens[m] ?? m)
  if (Array.isArray(v)) return v.map(fill).filter((x) => !(x && typeof x === 'object' && x.link === ''))
  if (v && typeof v === 'object') return Object.fromEntries(Object.entries(v).map(([k, x]) => [k, fill(x)]))
  return v
}

const downloads = [...lab.downloads]
// `base` by hand: a sidebar item with target '_blank' counts as external, so VitePress doesn't prefix it
if (lab.manual) downloads.push({ text: 'Full Lab Manual (PDF)', link: `${base}${lab.manual}`, target: '_blank' })

export default withPwa(defineConfig({
  base,
  lang: 'en-US',
  title: lab.title,
  description,
  srcExclude: ['README.md', 'snippets/**'],
  cleanUrls: true,

  vite: {
    resolve: {
      alias: [
        // "On this page" with foldable sections (theme/components/CollapsibleOutline.vue)
        {
          find: /^.*\/VPDocAsideOutline\.vue$/,
          replacement: fileURLToPath(new URL('./theme/components/CollapsibleOutline.vue', import.meta.url)),
        },
      ],
    },
  },
  lastUpdated: true,

  // LaTeX math in any page: $inline$ and $$display$$ blocks, rendered to SVG at build time
  // by MathJax (markdown-it-mathjax3), so pages need no script or font to show it.
  markdown: { math: true },

  head: [
    ['link', { rel: 'icon', type: 'image/svg+xml', href: `${base}icon.svg` }],
    ['link', { rel: 'icon', type: 'image/png', sizes: '32x32', href: `${base}icons/favicon-32x32.png` }],
    ['link', { rel: 'icon', type: 'image/png', sizes: '96x96', href: `${base}icons/favicon-96x96.png` }],
    ['link', { rel: 'apple-touch-icon', href: `${base}apple-touch-icon.png` }],
    ['meta', { name: 'theme-color', content: L }],
    ['meta', { property: 'og:type', content: 'website' }],
    ['meta', { property: 'og:site_name', content: 'Ka3kesh · Birzeit University' }],
    ['style', {}, brand],
    ...og.head,
    ['script', { async: '', src: `https://www.googletagmanager.com/gtag/js?id=${lab.analytics}` }],
    ['script', {}, `window.dataLayer = window.dataLayer || []; function gtag(){dataLayer.push(arguments);} gtag('js', new Date()); gtag('config', '${lab.analytics}');`],
  ],

  sitemap: { hostname: `https://${site}/` },

  buildEnd: all(og.buildEnd),

  // The home page's front matter uses $code, $name, $tagline and the rest (see tokens)
  transformPageData(pageData) {
    // No Previous page on the first experiment, no Next page on the last (see lab.mts)
    edges(pageData)
    if (pageData.frontmatter.layout !== 'home') return
    pageData.frontmatter = fill(pageData.frontmatter)
  },

  // Link previews: per-page title, the page's (or site's) description, and canonical URL
  transformHead({ pageData, siteData }) {
    const page = pageData.frontmatter.layout === 'home' ? '' : pageData.title
    const path = pageData.relativePath.replace(/(^|\/)index\.md$/, '$1').replace(/\.md$/, '')
    return [
      ...og.transformHead({ pageData } as any),
      ['meta', { property: 'og:title', content: page ? `${page} · ${lab.title}` : lab.name }],
      ['meta', { property: 'og:description', content: pageData.frontmatter.description || pageData.description || siteData.description }],
      ['meta', { property: 'og:url', content: `https://${site}/${path}` }],
    ]
  },

  themeConfig: {
    logo: { light: '/logo-light.svg', dark: '/logo.svg', width: 24, height: 24, alt: '' },
    siteTitle: lab.title,
    // For the theme: the lab code, the experiments still to come (the Lab Overview lists them),
    // the manual, for the "Lab manual (PDF)" button on experiment pages, and the pinout boards, if any
    // and, for the home page's section strip and footer, the name, repository, topics and downloads
    lab: { code: lab.code.toLowerCase(), host: lab.host, planned: lab.planned, manual: lab.manual ? `/${lab.manual}` : null, pinout: lab.pinout,
      name: lab.name, repo: lab.repo, topics: lab.topics, downloads: lab.downloads },

    nav: [
      { text: 'Home', link: '/' },
      { text: 'Sessions', link: '/experiments/', activeMatch: '/experiments/' },
      ...(lab.pinout ? [{ text: 'Pinout', link: '/setup/pinout', activeMatch: '/setup/pinout' }] : []),
      // Last: back to the landing page that lists every bootcamp (outside this site's /balance-bot/, so a
      // full address; target _self keeps it in the same tab like the other nav links)
      { text: 'More bootcamps', link: `https://${lab.host}/`, target: '_self', rel: '' },
    ],

    // Built from the pages (see lab.mts): adding an experiment or a setup page is the only step
    sidebar: sidebar(srcDir, { downloads, docs: lab.docs }),

    outline: { level: [2, 3] },
    search: { provider: 'local' },
    editLink: { pattern: `https://github.com/${lab.repo}/edit/main/:path`, text: 'Edit this page on GitHub' },
    socialLinks: [{ icon: 'github', link: `https://github.com/${lab.repo}` }],
    // The footer is theme/components/SiteFooter.vue (home page only)
  } as any,

  // Installable, offline-capable app. The icons are generated from lab.config.mts by scripts/brand.mts.
  pwa: {
    registerType: 'autoUpdate',
    manifest: {
      name: lab.name,
      short_name: lab.title,
      description,
      theme_color: L,
      background_color: '#ffffff',
      display: 'standalone',
      scope: base,
      start_url: base,
      icons: [
        { src: `${base}icons/pwa-192x192.png`, sizes: '192x192', type: 'image/png' },
        { src: `${base}icons/pwa-512x512.png`, sizes: '512x512', type: 'image/png' },
        { src: `${base}icons/maskable-512x512.png`, sizes: '512x512', type: 'image/png', purpose: 'maskable' },
        { src: `${base}icon.svg`, sizes: 'any', type: 'image/svg+xml' },
      ],
    },
    workbox: {
      // The manual PDF is left out: too large to precache, and the guides don't need it offline
      globPatterns: ['**/*.{css,js,html,svg,png,jpg,jpeg,webp,ico,txt,woff2}'],
      // Link-preview images are for chat apps and search engines, not for reading offline
      globIgnores: ['og/**', 'og.png'],
      maximumFileSizeToCacheInBytes: 5000000,
      // Links shared from Instagram, WhatsApp, QR tools etc. carry their own query strings;
      // the site uses none, so look every page up in the cache without them. Otherwise an
      // offline visit to "/?igsh=..." misses the cache and lands on the 404 page.
      ignoreURLParametersMatching: [/.*/],
    },
    experimental: { includeAllowlist: true },
  },
}))
