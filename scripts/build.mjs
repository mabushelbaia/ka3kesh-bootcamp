// Builds the whole of ka3kesh.birzeit.me into dist/:
//   dist/                  the landing page (landing/), one tile per bootcamp
//   dist/<bootcamp>/       each bootcamp's VitePress site, built with BASE_PATH=/<bootcamp>/
// and, for the Balance Bot, which was served at the root until December 2026, a redirect page at
// each of its old addresses (/experiments/..., /setup/...), so links students saved keep working.
//
// A new bootcamp is a folder like balance-bot/ (its own .vitepress, lab.config.mts and pages):
// add its name to BOOTCAMPS and a tile for it in landing/index.html.
import { execFileSync } from 'node:child_process'
import { cpSync, existsSync, mkdirSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs'
import { dirname, join, relative } from 'node:path'
import { fileURLToPath } from 'node:url'

const BOOTCAMPS = ['balance-bot']
const MOVED_FROM_ROOT = 'balance-bot'
const HOST = 'ka3kesh.birzeit.me'

const root = fileURLToPath(new URL('..', import.meta.url))
const dist = join(root, 'dist')
const only = process.argv.includes('--assemble') // skip the VitePress builds, reuse their output

for (const b of only ? [] : BOOTCAMPS) {
  const env = { ...process.env, BASE_PATH: `/${b}/` }
  console.log(`\n== ${b}: building at /${b}/`)
  execFileSync(process.execPath, [join(root, b, 'scripts/brand.mts')], { stdio: 'inherit', env, cwd: root })
  execFileSync(process.execPath, [join(root, 'node_modules/vitepress/bin/vitepress.js'), 'build', b], { stdio: 'inherit', env, cwd: root })
}

rmSync(dist, { recursive: true, force: true })
cpSync(join(root, 'landing'), dist, { recursive: true })
for (const b of BOOTCAMPS) cpSync(join(root, b, '.vitepress/dist'), join(dist, b), { recursive: true })

// Redirect pages for the Balance Bot's old addresses. Each carries the target page's link preview,
// since chat apps and search engines read it without following the redirect.
function* pages(dir) {
  for (const f of readdirSync(dir)) {
    const p = join(dir, f)
    if (statSync(p).isDirectory()) yield* pages(p)
    else if (f.endsWith('.html')) yield p
  }
}
let n = 0
const site = join(dist, MOVED_FROM_ROOT)
for (const file of pages(site)) {
  const rel = relative(site, file).split('\\').join('/')
  if (rel === 'index.html' || rel === '404.html') continue // the root is the landing page now
  const out = join(dist, rel)
  if (existsSync(out)) continue
  const to = `/${MOVED_FROM_ROOT}/${rel.replace(/(^|\/)index\.html$/, '$1').replace(/\.html$/, '')}`
  const page = readFileSync(file, 'utf8')
  const title = (page.match(/<title>([^<]*)<\/title>/) || [])[1] || 'This page moved'
  const preview = (page.match(/<meta (?:property="og:[^"]+"|name="(?:description|twitter:[^"]+)") content="[^"]*">/g) || []).join('\n')
  mkdirSync(dirname(out), { recursive: true })
  writeFileSync(out, `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><title>${title}</title>
<meta name="robots" content="noindex">
${preview}
<link rel="canonical" href="https://${HOST}${to}">
<meta http-equiv="refresh" content="0; url=${to}">
<script>location.replace(${JSON.stringify(to)} + location.search + location.hash)</script>
</head><body><p>This page moved to <a href="${to}">${HOST}${to}</a>.</p></body></html>
`)
  n++
}
console.log(`\nAssembled dist/: landing page, ${BOOTCAMPS.map((b) => '/' + b + '/').join(', ')}, ${n} redirects from old addresses`)
