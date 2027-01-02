// Cache only this exact WASM build, not HTML, JavaScript, or CSS.
// Update the digest when clockwise.wasm is replaced.
const DIGEST = 'afb842ccc47b868b7c8ed4b21f519af944f762e7ed7cd1e8cbf4be0f651125ba';
const CACHE = 'clockwise-wasm';
const SIZE = 92874765;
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
