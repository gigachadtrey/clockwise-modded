// Display real Clockwise loading stages in the desktop terminal.
(() => {
  const output = document.getElementById('clockwise-log');
  // Pets stand on the top edge of the dock, not the bottom of the window.
  window.__cwFloorPx = () => {
    const dock = document.getElementById('dock');
    return dock ? dock.getBoundingClientRect().top : innerHeight;
  };
  const dockEl = document.getElementById('dock');
  if (dockEl && 'ResizeObserver' in window) {
    new ResizeObserver(() => window.__cwRefreshFloor?.()).observe(dockEl);
  }

  const start = performance.now();
  function log(message, tone = '') {
    const line = document.createElement('div');
    line.className = 'cw-log-line ' + tone;
    const stamp = document.createElement('span');
    stamp.className = 'cw-log-time';
    stamp.textContent = '[' + ((performance.now() - start) / 1000).toFixed(2) + 's] ';
    const text = document.createElement('span');
    text.textContent = message;
    line.append(stamp, text);
    output.append(line);
    line.scrollIntoView({ block: 'nearest' });
    return text;
  }
  // A log line whose parts are plain text or { text, href } links.
  function logLinks(parts, tone = '') {
    const line = document.createElement('div');
    line.className = 'cw-log-line ' + tone;
    const stamp = document.createElement('span');
    stamp.className = 'cw-log-time';
    stamp.textContent = '[' + ((performance.now() - start) / 1000).toFixed(2) + 's] ';
    line.append(stamp);
    for (const part of parts) {
      if (typeof part === 'string') { line.append(part); continue; }
      const a = document.createElement('a');
      a.className = 'cw-link';
      a.href = part.href;
      a.target = '_blank';
      a.rel = 'noopener';
      a.textContent = part.text;
      line.append(a);
    }
    output.append(line);
    line.scrollIntoView({ block: 'nearest' });
  }
  // A log line with a bar under its text; set(fraction) fills it from 0 to 1.
  function progressLine(message) {
    const line = document.createElement('div');
    line.className = 'cw-log-line';
    const stamp = document.createElement('span');
    stamp.className = 'cw-log-time';
    stamp.textContent = '[' + ((performance.now() - start) / 1000).toFixed(2) + 's] ';
    const text = document.createElement('span');
    text.textContent = message;
    const bar = document.createElement('span');
    bar.className = 'cw-bar';
    const fill = document.createElement('i');
    bar.append(fill);
    line.append(stamp, text, bar);
    output.append(line);
    line.scrollIntoView({ block: 'nearest' });
    return {
      text,
      set(fraction) { fill.style.width = Math.max(0, Math.min(1, fraction)) * 100 + '%'; }
    };
  }
  log('Attempting to load Clockwise…');
  logLinks(['Clockwise is by ', { text: '@cici', href: 'https://websim.com/@cici' }, ' on websim.'], 'cw-credit');
  logLinks(['Source and releases: ', { text: 'github.com/gigachadtrey/clockwise-modded', href: 'https://github.com/gigachadtrey/clockwise-modded/releases/latest' }]);
  log('Type "download" to get the desktop app.');
  const scriptLine = log('Loading clockwise.js…');
  let stage = 'JavaScript';
  let complete = false;
  const slow = setTimeout(() => {
    if (!complete) log('Still waiting for ' + stage + '…', 'cw-warning');
  }, 20000);
  const reported = new Set();
  const fail = error => {
    complete = true;
    clearTimeout(slow);
    const message = error?.message || String(error);
    if (reported.has(message)) return; // Report each distinct error once.
    reported.add(message);
    log('Clockwise error: ' + message, 'cw-error');
  };
  const isClockwise = text => /clockwise|\.wasm|wasm-function/i.test(String(text || ''));
  window.addEventListener('error', e => {
    if (e.target !== window) {
      if (e.target?.tagName === 'SCRIPT' && e.target.src.includes('/clockwise/clockwise.js')) fail(new Error('Could not load clockwise.js.'));
      return;
    }
    if (isClockwise(e.filename) || isClockwise(e.error?.stack)) fail(e.error || new Error(e.message));
  }, true);
  window.addEventListener('unhandledrejection', e => {
    const reason = e.reason;
    if (isClockwise(reason?.stack) || isClockwise(reason?.message)) fail(reason instanceof Error ? reason : new Error(String(reason)));
  });
  // Clockwise 4.9: clockwise.wasm in pieces (a single upload can hold 8 MB). One stream again for the progress bar.
  const ENGINE = Array.from({ length: 13 }, (_, i) => 'engine-4.9-' + i + '.bin'), ENGINE_SIZE = 92875423;
  async function fetchEngine(base) {
    const parts = await Promise.all(ENGINE.map(name => fetch(base + name)));
    const bad = parts.find(part => !part.ok);
    if (bad) return bad;
    let at = 0, reader = parts[0].body.getReader();
    const body = new ReadableStream({
      async pull(out) {
        for (;;) {
          const { done, value } = await reader.read();
          if (!done) return out.enqueue(value);
          if (++at === parts.length) return out.close();
          reader = parts[at].body.getReader();
        }
      }
    });
    return new Response(body, { headers: { 'Content-Type': 'application/wasm', 'Content-Length': String(ENGINE_SIZE) } });
  }
  window.startClockwise = async (factory, base) => {
    scriptLine.textContent = 'clockwise.js loaded.';
    window.__clockwise = { loading: true };
    try {
      if (!window.WebAssembly) throw new Error('WebAssembly is unavailable in this browser.');
      stage = 'the local WASM cache';
      log('Checking for cached Clockwise WASM…');
      const { readCachedWasm, saveCachedWasm } = await import('./clockwise-cache.js');
      let bytes = await readCachedWasm(log);
      const fromCache = !!bytes;
      if (fromCache) {
        log('Loaded clockwise.wasm from local cache (92.9 MB).', 'cw-success');
      } else {
      stage = 'the WebAssembly download';
      const progress = progressLine('Downloading clockwise.wasm…');
      const response = await fetchEngine(base);
      if (!response.ok) throw new Error('clockwise.wasm: HTTP ' + response.status);
      const total = Number(response.headers.get('content-length'));
      const format = n => (n / 1048576).toFixed(1) + ' MB';
      if (response.body) {
        const reader = response.body.getReader();
        const chunks = [];
        let received = 0, lastUpdate = 0;
        while (true) {
          const { done, value } = await reader.read();
          if (done) break;
          chunks.push(value);
          received += value.byteLength;
          if (performance.now() - lastUpdate > 100) {
            progress.text.textContent = 'Downloading clockwise.wasm: ' + format(received) + (total ? ' / ' + format(total) + ' (' + Math.floor(received / total * 100) + '%)' : '') + '…';
            if (total) progress.set(received / total);
            lastUpdate = performance.now();
          }
        }
        bytes = new Uint8Array(received);
        let offset = 0;
        for (const chunk of chunks) { bytes.set(chunk, offset); offset += chunk.byteLength; }
      } else bytes = new Uint8Array(await response.arrayBuffer());
      progress.text.textContent = 'Download complete.';
      progress.set(1);
      log('Downloaded clockwise.wasm (' + format(bytes.byteLength) + ').');
      }
      stage = 'WebAssembly compilation';
      log('Compiling WebAssembly…');
      const compiled = await WebAssembly.compile(bytes);
      if (!fromCache) void saveCachedWasm(bytes, log);
      stage = 'runtime initialization';
      log('Initializing Clockwise runtime…');
      // Emscripten waits for receive(); propagate async failures as well.
      let rejectInstantiation;
      const instantiationFailed = new Promise((_, reject) => { rejectInstantiation = reject; });
      const module = await Promise.race([factory({
        locateFile: file => base + file,
        instantiateWasm(imports, receive) {
          WebAssembly.instantiate(compiled, imports)
            .then(instance => receive(instance, compiled))
            .catch(rejectInstantiation);
          return {}; // The instance is delivered asynchronously above.
        },
        print: message => log(String(message)),
        printErr: message => log(String(message), /error|abort|fail|exception|unreachable/i.test(String(message)) ? 'cw-error' : 'cw-warning')
      }), instantiationFailed]);
      window.__clockwise = module;
      log('Starting desktop pets…');
      const frame = module._cw_frame;
      let firstFrame = true;
      module._cw_frame = time => {
        try {
          frame(time);
          if (firstFrame) {
            firstFrame = false;
            complete = true;
            clearTimeout(slow);
            log('Clockwise is running. First frame rendered.', 'cw-success');
            setTimeout(() => window.runClockwiseMenu?.(106), 0); // Medium size by default.
          }
        } catch (error) {
          module.cw.quit();
          fail(error);
        }
      };
      stage = 'the first frame';
      module.cw.start();
    } catch (error) {
      window.__clockwise?.cw?.quit();
      window.__clockwise = null;
      fail(error);
    }
  };
})();
