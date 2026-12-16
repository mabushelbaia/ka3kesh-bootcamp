// Retires the service worker the Balance Bot site installed at the root of ka3kesh.birzeit.me
// before it moved to /balance-bot/ (December 2026). Browsers that still run the old one fetch this
// file on their next update check: it deletes the old site's caches, unregisters itself and reloads
// open tabs, so they load the landing page or the redirect pages instead of the cached old site.
// The Balance Bot's own service worker now lives at /balance-bot/sw.js and is left alone.
self.addEventListener('install', () => self.skipWaiting())
self.addEventListener('activate', (event) => {
  event.waitUntil((async () => {
    const root = self.registration.scope // https://ka3kesh.birzeit.me/
    for (const name of await caches.keys()) {
      // Workbox names its caches after the scope: keep the ones under /balance-bot/ and the like
      if (!name.includes(root) || name.endsWith(root)) await caches.delete(name)
    }
    await self.registration.unregister()
    for (const client of await self.clients.matchAll({ type: 'window' })) client.navigate(client.url)
  })())
})
