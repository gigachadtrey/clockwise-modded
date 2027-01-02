// Cache only this exact WASM build, not HTML, JavaScript, or CSS.
// Update the digest when clockwise.wasm is replaced.
const DIGEST = '0472b89949a541c6b1374dee48805bb80a453e74336a0fa9e7f7445476f51cb8';
const CACHE = 'clockwise-wasm';
const SIZE = 92875423;
const key = new URL('./clockwise/cached-' + DIGEST + '.wasm', import.meta.url).href;

export async function readCachedWasm(log) {
  if (!('caches' in window)) {
    log('WASM cache unavailable; using the network.', 'cw-warning');
    return null;
  }
  try {
    const cache = await caches.open(CACHE);
    const response = await cache.match(key);
    if (!response) return null;
    const bytes = new Uint8Array(await response.arrayBuffer());
    if (bytes.byteLength !== SIZE) {
      await cache.delete(key);
      log('Incomplete WASM cache discarded; downloading again.', 'cw-warning');
      return null;
    }
    return bytes;
  } catch {
    log('Could not read the WASM cache; using the network.', 'cw-warning');
    return null;
  }
}

export async function saveCachedWasm(bytes, log) {
  if (!('caches' in window)) return;
  try {
    const digest = await crypto.subtle.digest('SHA-256', bytes);
    const actual = Array.from(new Uint8Array(digest), x => x.toString(16).padStart(2, '0')).join('');
    if (actual !== DIGEST) {
      log('WASM build changed; skipping cache to avoid a stale copy.', 'cw-warning');
      return;
    }
    const cache = await caches.open(CACHE);
    await cache.put(key, new Response(bytes, {
      headers: { 'Content-Type': 'application/wasm' }
    }));
    log('Clockwise WASM cached for your next visit.', 'cw-success');
  } catch {
    log('Could not save the WASM cache; Clockwise can still run.', 'cw-warning');
  }
}
