#!/usr/bin/env node
/* Run the packing page (web/index.html) on this computer and unpack what it makes.
 *
 *   node tools/pack_web.mjs <base.nro> <image.cue> <image.bin>... [--out dist]
 *
 * The page does all the packing itself, in a browser without a window: this only
 * serves it, chooses the files, presses the button and unzips lvns3-nx.zip. The result
 * is <out>/switch/lvns3-nx/, to be copied into switch/ on the SD card. Files of the
 * same name there are replaced, others are left alone and listed.
 *
 * <base.nro> is the one the CI builds. Needs Node 22 or newer and Edge or Chrome
 * (or BROWSER=<path>). The result holds game files: never commit it.
 */
import { spawn } from 'node:child_process';
import fs from 'node:fs';
import http from 'node:http';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { crc32 } from 'node:zlib';

const ROOT = path.join(path.dirname(fileURLToPath(import.meta.url)), '..');
const PREFIX = 'switch/lvns3-nx/';

function fail(text) { throw new Error(text); }

function findBrowser() {
  const win = [process.env['ProgramFiles(x86)'], process.env.ProgramFiles, process.env.LOCALAPPDATA]
    .filter(Boolean).flatMap(d => [d + '/Microsoft/Edge/Application/msedge.exe', d + '/Google/Chrome/Application/chrome.exe']);
  return [process.env.BROWSER, ...win, '/usr/bin/google-chrome', '/usr/bin/chromium',
    '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'].find(p => p && fs.existsSync(p))
    || fail('no Edge or Chrome found, set BROWSER');
}

function serve(nro) {
  const files = { '/': [path.join(ROOT, 'web/index.html'), 'text/html; charset=utf-8'],
                  '/lvns3-nx.nro': [nro, 'application/octet-stream'] };
  const server = http.createServer((req, res) => {
    const f = files[req.url];
    if (!f) { res.writeHead(404).end(); return; }
    res.writeHead(200, { 'Content-Type': f[1] });
    fs.createReadStream(f[0]).pipe(res);
  });
  return new Promise(ok => server.listen(0, '127.0.0.1', () => ok(server)));
}

/* The DevTools protocol, as much of it as is needed */
async function connect(url) {
  const ws = new WebSocket(url);
  await new Promise((ok, no) => { ws.onopen = ok; ws.onerror = () => no(new Error('no connection to the browser')); });
  const waiting = new Map(), listeners = [];
  let id = 0;
  ws.onmessage = e => {
    const m = JSON.parse(e.data), w = waiting.get(m.id);
    if (!w) { for (const l of listeners) l(m); return; }
    waiting.delete(m.id);
    if (m.error) w.no(new Error(m.error.message)); else w.ok(m.result);
  };
  ws.onclose = () => { for (const w of waiting.values()) w.no(new Error('the browser has closed')); };
  return {
    on: l => listeners.push(l),
    send: (method, params = {}, sessionId) => new Promise((ok, no) => {
      waiting.set(++id, { ok, no });
      ws.send(JSON.stringify({ id, method, params, sessionId }));
    }),
  };
}

async function until(what, seconds, test) {
  for (const end = Date.now() + seconds * 1000; Date.now() < end;) {
    const r = await test();
    if (r) return r;
    await new Promise(ok => setTimeout(ok, 200));
  }
  fail('timed out: ' + what);
}

async function runPage(cdp, origin, inputs, tmp) {
  const { targetId } = await cdp.send('Target.createTarget', { url: origin + '/' });
  const { sessionId } = await cdp.send('Target.attachToTarget', { targetId, flatten: true });
  const js = async expression => {
    const r = await cdp.send('Runtime.evaluate', { expression, returnByValue: true }, sessionId);
    if (r.exceptionDetails) fail(r.exceptionDetails.exception?.description || r.exceptionDetails.text);
    return r.result.value;
  };
  const text = sel => js(`document.querySelector('${sel}')?.textContent || ''`);
  await until('the page loads the NRO', 30, () => js(`/\\bok\\b/.test(document.getElementById('nroPill')?.className)`));

  let done, broke;
  const download = new Promise((ok, no) => { done = ok; broke = no; });
  download.catch(() => {});
  cdp.on(m => {
    if (m.method === 'Page.javascriptDialogOpening') broke(new Error(m.params.message));
    if (m.method !== 'Browser.downloadProgress') return;
    if (m.params.state === 'completed') done(path.join(tmp, m.params.guid));
    if (m.params.state === 'canceled') broke(new Error('the download was cancelled'));
  });
  await cdp.send('Page.enable', {}, sessionId);
  await cdp.send('Browser.setDownloadBehavior', { behavior: 'allowAndName', downloadPath: tmp, eventsEnabled: true });

  const { root } = await cdp.send('DOM.getDocument', {}, sessionId);
  const { nodeId } = await cdp.send('DOM.querySelector', { nodeId: root.nodeId, selector: '#fileInput' }, sessionId);
  await cdp.send('DOM.setFileInputFiles', { nodeId, files: inputs }, sessionId);
  try {
    await until('the page reads the image', 60, () => js(`!document.getElementById('buildBtn').disabled`));
    /* what the page would only warn about: an incomplete image */
    await until('the page checks the .cue', 30, async () => /\[(Music|Note|音乐|提示)\]/.test(await text('#logBox')));
    if (/\[(Note|提示)\]/.test(await text('#logBox'))) fail('the page warns about the image');
    await js(`document.getElementById('buildBtn').click()`);
    return await download;
  } finally {
    console.log((await text('#logBox').catch(() => '')).trim());
  }
}

/* The page's zip: files stored as they are, one after another */
function unzip(zip, out) {
  const fd = fs.openSync(zip, 'r'), written = [];
  const read = (pos, len) => {
    const b = Buffer.alloc(len);
    if (fs.readSync(fd, b, 0, len, pos) !== len) fail('the zip ends early');
    return b;
  };
  for (let pos = 0; ;) {
    const h = read(pos, 30);
    if (h.readUInt32LE(0) === 0x02014B50) break;
    if (h.readUInt32LE(0) !== 0x04034B50 || h.readUInt16LE(8) !== 0) fail('unexpected zip entry');
    const size = h.readUInt32LE(18), nameLen = h.readUInt16LE(26);
    const name = read(pos + 30, nameLen).toString('utf8');
    if (!name.startsWith(PREFIX) || /\\|(^|\/)\.\.?(\/|$)/.test(name)) fail('unexpected name in the zip: ' + name);
    const dst = path.join(out, name), part = dst + '.part';
    fs.mkdirSync(path.dirname(dst), { recursive: true });
    const o = fs.openSync(part, 'w');
    let crc = 0;
    pos += 30 + nameLen + h.readUInt16LE(28);
    for (let left = size; left > 0;) {
      const b = read(pos, Math.min(left, 4 << 20));
      crc = crc32(b, crc);
      fs.writeSync(o, b);
      pos += b.length;
      left -= b.length;
    }
    fs.closeSync(o);
    if (crc !== h.readUInt32LE(14)) { fs.rmSync(part); fail('wrong checksum: ' + name); }
    fs.renameSync(part, dst);
    written.push([name.slice(PREFIX.length), size]);
  }
  fs.closeSync(fd);
  return written;
}

async function main() {
  const args = process.argv.slice(2), at = args.indexOf('--out');
  const out = path.resolve(at < 0 ? path.join(ROOT, 'dist') : args.splice(at, 2)[1] || fail('--out needs a folder'));
  if (args.length < 3) fail('usage: node tools/pack_web.mjs <base.nro> <image.cue> <image.bin>... [--out dist]');
  const [nro, ...inputs] = args.map(a => path.resolve(a));
  for (const f of [nro, ...inputs]) if (!fs.statSync(f, { throwIfNoEntry: false })?.isFile()) fail('no such file: ' + f);
  for (const f of inputs) if (!/\.(cue|bin|iso|img)$/i.test(f)) fail('not part of a disc image: ' + f);

  fs.mkdirSync(out, { recursive: true });
  const tmp = fs.mkdtempSync(path.join(out, '.pack-'));
  const server = await serve(nro);
  let browser, exited, cdp;
  try {
    browser = spawn(findBrowser(), ['--headless=new', '--remote-debugging-port=0', '--no-first-run', '--disable-extensions',
      '--lang=zh-CN', '--accept-lang=zh-CN', '--user-data-dir=' + path.join(tmp, 'profile'), 'about:blank'], { stdio: 'ignore' });
    exited = new Promise(ok => browser.once('exit', ok));
    const portFile = path.join(tmp, 'profile', 'DevToolsActivePort');
    const [port, ws] = await until('the browser starts', 30, () => {
      const l = fs.existsSync(portFile) ? fs.readFileSync(portFile, 'utf8').split('\n') : [];
      return l.length > 1 && l;
    });
    cdp = await connect(`ws://127.0.0.1:${port}${ws}`);
    const zip = await runPage(cdp, `http://127.0.0.1:${server.address().port}`, inputs, tmp);
    const written = unzip(zip, out), dir = path.join(out, PREFIX);
    for (const [name, size] of written) console.log(String(size).padStart(12), name);
    console.log(`${written.length} files, ${written.reduce((s, w) => s + w[1], 0)} bytes in ${dir}`);
    const names = new Set(written.map(w => w[0].split('/')[0]));
    const others = fs.readdirSync(dir).filter(n => !names.has(n));
    if (others.length) console.log('also there, not from this run: ' + others.join(', '));
  } finally {
    if (cdp) await cdp.send('Browser.close').catch(() => {});
    else if (browser) browser.kill();
    await exited;
    server.close();
    server.closeAllConnections();
    try { fs.rmSync(tmp, { recursive: true, force: true, maxRetries: 20, retryDelay: 250 }); }
    catch (e) { console.error(`${tmp} can be deleted by hand (${e.code})`); }
  }
}

main().catch(e => { console.error('error: ' + e.message); process.exit(1); });
