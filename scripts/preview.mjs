// Serves dist/ the way GitHub Pages does (/a/b finds a/b.html or a/b/index.html; else 404.html),
// so the landing page, the bootcamps and the redirects can be tried together: npm run preview
import { createServer } from 'node:http'
import { existsSync, readFileSync, statSync } from 'node:fs'
import { extname, join, normalize } from 'node:path'
import { fileURLToPath } from 'node:url'

const dist = fileURLToPath(new URL('../dist/', import.meta.url))
const types = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript', '.css': 'text/css', '.svg': 'image/svg+xml',
  '.png': 'image/png', '.jpg': 'image/jpeg', '.json': 'application/json', '.webmanifest': 'application/manifest+json',
  '.txt': 'text/plain', '.xml': 'application/xml', '.woff2': 'font/woff2', '.ico': 'image/x-icon' }
const port = Number(process.env.PORT) || 4173

createServer((req, res) => {
  const path = normalize(decodeURIComponent(new URL(req.url, 'http://x').pathname)).replace(/^(\.\.[/\\])+/, '')
  const file = [path, path + '.html', join(path, 'index.html')].map((p) => join(dist, p))
    .find((p) => p.startsWith(dist) && existsSync(p) && statSync(p).isFile())
  if (path.endsWith('/') === false && !file && existsSync(join(dist, path)) && statSync(join(dist, path)).isDirectory()) {
    res.writeHead(301, { Location: path + '/' }); return res.end()
  }
  const found = file || join(dist, '404.html')
  res.writeHead(file ? 200 : 404, { 'Content-Type': types[extname(found)] || 'application/octet-stream' })
  res.end(readFileSync(found))
}).listen(port, '127.0.0.1', () => console.log(`dist/ at http://127.0.0.1:${port}/`))
