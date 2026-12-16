// Generates the favicon, app icons and site logo (the Balance Bot mark, drawn below), and the site
// banner, from lab.config.mts. Runs before every build and dev server (npm's predev/prebuild).
// It only writes files that are missing: delete them to have them redrawn after
// changing the logo or the colour.
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs'
import { dirname, join } from 'node:path'
import { fileURLToPath } from 'node:url'
import lab from '../lab.config.mts'
import { render } from '../.vitepress/og.mts'

const pub = fileURLToPath(new URL('../public/', import.meta.url))
const code = lab.code.toUpperCase()
const wrote: string[] = []

function write(rel: string, data: string | Buffer) {
  const file = join(pub, rel)
  if (existsSync(file)) return
  mkdirSync(dirname(file), { recursive: true })
  writeFileSync(file, data)
  wrote.push(rel)
}

// The Balance Bot logo: a robot head on one wheel, leaning as it catches its balance. Drawn here in the
// bootcamp colours as the nav-bar and footer logo (public/logo.svg for the dark theme, logo-light.svg
// for the light one), the favicon (icon.svg and its PNGs: the mark alone, on no background, so browser
// tab bars, light or dark, show no box or border around it) and the app icons (on a dark square).
const mark = (c: string) => `<defs><mask id="eyes"><rect width="120" height="120" fill="#fff"/>`
  + `<circle cx="51" cy="40" r="5" fill="#000"/><circle cx="69" cy="40" r="5" fill="#000"/></mask></defs>`
  + `<g transform="rotate(-10 60 94)"><g mask="url(#eyes)"><rect x="36" y="20" width="48" height="44" rx="14" fill="${c}"/></g>`
  + `<rect x="55" y="63" width="10" height="13" fill="${c}"/></g>`
  + `<circle cx="60" cy="94" r="14" fill="none" stroke="${c}" stroke-width="7"/>`
const DARK = '#1b1b1f' // VitePress's dark background
const TAB = '#0e939a'  // between the two theme colours: clear on light and dark tab bars alike
const svg = (body: string, viewBox = '0 0 120 120') => `<svg xmlns="http://www.w3.org/2000/svg" viewBox="${viewBox}">${body}</svg>`
const CROP = '8 14 104 104' // the mark, cropped close
// The mark on a dark square: `r` rounds its corners, `s` scales the mark
const tile = (r: number, s: number) => svg(`<rect width="120" height="120" rx="${r}" fill="${DARK}"/>`
  + `<g transform="translate(60 60) scale(${s}) translate(-60 -66)">${mark(lab.accent.dark)}</g>`)

const { Resvg } = await import('@resvg/resvg-js')
const png = (svg: string, size: number) => new Resvg(svg, { fitTo: { mode: 'width', value: size } }).render().asPng()
write('logo.svg', svg(mark(lab.accent.dark), CROP))
write('logo-light.svg', svg(mark(lab.accent.light), CROP))
write('icon.svg', svg(mark(TAB), CROP))
write('icons/favicon-32x32.png', png(svg(mark(TAB), CROP), 32))
write('icons/favicon-96x96.png', png(svg(mark(TAB), CROP), 96))
write('icons/pwa-192x192.png', png(tile(28, 0.9), 192))
write('icons/pwa-512x512.png', png(tile(28, 0.9), 512))
write('icons/maskable-512x512.png', png(tile(0, 0.65), 512))   // edge to edge, mark in the safe zone
write('apple-touch-icon.png', png(tile(0, 0.8), 180))           // iOS rounds the corners itself

// The site's own link preview: the course number big, in the same style as the experiments' previews
if (!existsSync(join(pub, 'og.png'))) {
  const digits = 'ESP32'
  write('og.png', await render({ code, name: lab.name, host: lab.host, accent: lab.accent.dark, platform: lab.platform },
    { title: lab.name, number: digits, path: '', url: `${lab.host}` }))
}

write('robots.txt', `User-agent: *\nAllow: /\n\nSitemap: https://${lab.host}/sitemap.xml\n`)

if (wrote.length) console.log(`brand: generated ${wrote.join(', ')}`)
