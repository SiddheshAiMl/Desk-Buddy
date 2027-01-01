// Run with node --test tests/capabilities.cjs. Executes the complete dashboard
// script against a small fake DOM and simulated firmware. No board required.
const test = require('node:test');
const assert = require('node:assert/strict');
const vm = require('node:vm');
const fs = require('node:fs');
const path = require('node:path');
const page = fs.readFileSync(path.join(__dirname, '../firmware/DeskBuddy/page.h'), 'utf8');
const script = page.slice(page.indexOf('<script>') + 8, page.lastIndexOf('</script>'));

class Classes {
  set = new Set();
  toggle(name, on = !this.set.has(name)) { on ? this.set.add(name) : this.set.delete(name); }
  contains(name) { return this.set.has(name); }
}
class El {
  constructor(tag = 'div') { this.tag = tag; this.children = []; this.attrs = {}; this.classList = new Classes(); this.dataset = {}; this.text = ''; this.value = ''; }
  get textContent() { return this.text + this.children.map(c => c.textContent ?? '').join(''); }
  set textContent(v) { this.text = String(v); this.children = []; }
  append(...c) { this.children.push(...c); }
  prepend(...c) { this.children.unshift(...c); }
  add(c) { this.children.push(c); }
  insertAdjacentHTML() {}
  setAttribute(k, v) { this.attrs[k] = String(v); }
  toggleAttribute(k, on) { if (on) this.attrs[k] = ''; else delete this.attrs[k]; }
  reportValidity() { return true; }
  getContext() { return { createImageData: (w, h) => ({ data: new Uint8Array(w * h * 4) }), putImageData() {} }; }
  toDataURL() { return ''; }
}
const light = (id, name, role, enabled = false) =>
  ({ id, name, role, output: 'switch', state: 'configured', enabled, lit: enabled });
const heart = light('heart', 'Heart LED', 'heart'), colour = light('colour', 'Colour LED', 'ambient');
function hardware({ display = 'available', touch = true, lights = [], cloud = true } = {}) {
  return { api_version: 1, capabilities: {
    display: { state: display, available: display === 'available' },
    touch: { state: touch ? 'configured' : 'disabled', configured: touch },
    lighting: { channels: lights }, battery_monitor: { state: 'disabled', available: false, percent: null, millivolts: null },
    cloud: { compiled: cloud } } };
}
async function boot({ caps = null, info = {}, live = {} } = {}) {
  const ids = {};
  for (const [, id] of page.matchAll(/\sid="([^"]+)"/g)) ids[id] = new El();
  // Nav, panels and pages created by the script register themselves by id.
  const body = new El('body'), calls = [], sent = [];
  const world = { caps, info: { seconds: 60, face: 0, city: '', temp: '', sky: '', percent: -1, millivolts: -1,
    mirror: 2, firmware: '0.8', note: '', reminder: '', ...(caps ? { api: 1, hw: 1 } : {}), ...info },
    live: { raw: Buffer.alloc(1024).toString('base64'), id: 1, reaction: '', shown: 0, face: 8, lit: null, on: null, heart: 0, ...live } };
  const state = Array(40).fill(0);
  const reply = (url, options) => {
    if (url === '/state') return state;
    if (url === '/personality') return world.info;
    if (url === '/api/v1/capabilities') return world.caps;
    if (url.startsWith('/live')) {
      const l = world.live, frame = [l.shown, 0, 0, l.heart, 0, 0, 0, l.face, state[38], state[1], state[2], l.raw, l.id, l.reaction];
      return l.on === null ? frame : [...frame, l.lit, l.on];
    }
    if (url === '/set') sent.push(Object.fromEntries(new URLSearchParams(options.body)));
    return 'OK';
  };
  const box = {
    window: {}, atob, btoa, URLSearchParams, TextEncoder, console, Date, scrollTo() {}, location: { reload() {} },
    setInterval() {}, setTimeout() {}, clearTimeout() {},
    localStorage: { getItem: () => '', setItem() {} },
    Option: class extends El { constructor(t, v) { super('option'); this.text = t; this.value = v; } },
    document: { hidden: false, body, activeElement: body, addEventListener() {},
      createElement: tag => { const el = new El(tag);
        return new Proxy(el, { set(o, k, v) { if (k === 'id') ids[v] = o; o[k] = v; return true; } }); },
      getElementById: id => ids[id] },
    fetch: async (url, options) => {
      calls.push(url);
      const data = reply(url, options);
      return { ok: data !== null, status: data === null ? 500 : 200,
        text: async () => typeof data === 'string' ? data : JSON.stringify(data) };
    }
  };
  vm.createContext(box);
  vm.runInContext(script, box);
  const settle = () => new Promise(r => setImmediate(() => setImmediate(() => setImmediate(r))));
  await settle();
  return { ids, body, calls, sent, world, state, settle,
    run: code => vm.runInContext(code, box),
    refresh: async () => { await vm.runInContext('refresh()', box); },
    stream: async () => { await vm.runInContext('stream()', box); },
    bulbs: () => ids.bulbs.children.map(b => b.textContent),
    hidden: name => body.classList.contains(name) };
}
const requests = b => b.calls.filter(c => c === '/api/v1/capabilities').length;
// Every place that depends on a part must carry the class that hides it.
function hasClass(id, name) {
  const tag = page.match(new RegExp('<[^>]*\\sid="' + id + '"[^>]*>'));
  return !!tag && new RegExp('class="[^"]*\\b' + name + '\\b').test(tag[0]);
}

test('prototype keeps its familiar lights and every display and touch control', async () => {
  const b = await boot({ caps: hardware({ lights: [heart, colour] }) });
  assert.deepEqual(b.bulbs(), ['♥ Heart', '✦ Colour', 'All on']);
  assert.equal(b.ids.lightSection.hidden, false);
  assert.equal(b.ids.preset.hidden, false);
  assert.equal(b.hidden('no-oled') || b.hidden('no-touch'), false);
  assert.equal(b.ids.hwNote.hidden, true);
});
test('firmware without the API falls back to the 0.7 hardware and still receives field 38', async () => {
  const b = await boot({ info: { firmware: '0.7' } });
  assert.equal(requests(b), 0);
  assert.deepEqual(b.bulbs(), ['♥ Heart', '✦ Colour', 'All on']);
  await b.ids.bulbs.children[1].onclick();
  await b.settle();
  assert.deepEqual(b.sent.at(-1), { 38: '2', 10: '0' });
  b.state[38] = 2;
  await b.refresh();
  await b.ids.bulbs.children[1].onclick();
  await b.settle();
  assert.deepEqual(b.sent.at(-1), { 38: '4', 10: '0' });
});
test('no lights hides both lighting areas and the robot LEDs', async () => {
  const b = await boot({ caps: hardware() });
  assert.deepEqual(b.bulbs(), []);
  assert.equal(b.ids.bulbs.hidden, true);
  assert.equal(b.ids.lightSection.hidden, true);
  assert.ok('hidden' in b.ids.heartLed.attrs && 'hidden' in b.ids.colourLed.attrs);
});
test('one light has no combined button or preset', async () => {
  const b = await boot({ caps: hardware({ lights: [heart] }) });
  assert.deepEqual(b.bulbs(), ['♥ Heart']);
  assert.equal(b.ids.preset.hidden, true);
  assert.ok(!('hidden' in b.ids.heartLed.attrs) && 'hidden' in b.ids.colourLed.attrs);
});
test('extra channels are addressed by id and follow the live masks', async () => {
  const b = await boot({ caps: hardware({ lights: [heart, colour, light('focus', 'Focus LED', 'focus')] }),
    live: { lit: 0, on: 4 } });
  await b.stream();
  assert.deepEqual(b.ids.bulbs.children.map(x => x.attrs['aria-pressed']), ['false', 'false', 'true', undefined]);
  await b.ids.bulbs.children[2].onclick();
  await b.settle();
  assert.deepEqual(b.sent.at(-1), { 'light.focus': '0', 10: '0' });
  await b.stream();
  await b.ids.bulbs.children[3].onclick();
  await b.settle();
  assert.deepEqual(b.sent.at(-1), { lights: '0', 10: '0' });
});
test('the robot heart follows the lit mask, not the switch', async () => {
  const b = await boot({ caps: hardware({ lights: [colour, heart] }), live: { lit: 2, on: 3 } });
  await b.stream();
  assert.equal(b.ids.heartLed.classList.contains('lit'), true);
  assert.equal(b.ids.colourLed.classList.contains('lit'), false);
});
test('Style switches show reported state and survive a refresh', async () => {
  const b = await boot({ caps: hardware({ lights: [light('desk', 'Desk', 'decorative', true)] }) });
  b.run("go('Style')");
  await b.refresh();
  const box = b.ids.lightList.children[0].children[1];
  assert.equal(box.checked, true);
  b.world.caps = hardware({ lights: [light('desk', 'Desk', 'decorative', false)] });
  await b.refresh();
  assert.equal(box.checked, false);
});
test('channel names are text, never markup', async () => {
  const name = '<img src=x>';
  const b = await boot({ caps: hardware({ lights: [light('x', name, 'decorative')] }) });
  assert.equal(b.ids.bulbs.children[0].textContent, '● ' + name);
  assert.ok(!/innerHTML/.test(script));
});
test('a failed capability request shows no invented hardware and is retried', async () => {
  const b = await boot({ info: { api: 1, hw: 1 } });
  assert.deepEqual(b.bulbs(), []);
  assert.equal(b.ids.hwNote.hidden, false);
  assert.match(b.ids.hwNote.textContent, /Retrying/);
  b.world.caps = hardware({ lights: [heart] });
  await b.refresh();
  assert.deepEqual(b.bulbs(), ['♥ Heart']);
  assert.equal(b.ids.hwNote.hidden, true);
});
test('capabilities are fetched once and again when hw changes', async () => {
  const b = await boot({ caps: hardware() });
  await b.refresh();
  assert.equal(requests(b), 1);
  b.world.info.hw = 2;
  b.world.caps = hardware({ display: 'faulted' });
  await b.refresh();
  assert.equal(requests(b), 2);
  assert.match(b.ids.hwNote.textContent, /isn’t responding/);
  assert.equal(b.hidden('no-oled'), false);
});
test('no display hides OLED controls, says so and keeps the live mood', async () => {
  const b = await boot({ caps: hardware({ display: 'disabled', touch: false }), live: { raw: '', id: null, reaction: 'Dancing' } });
  assert.equal(b.hidden('no-oled') && b.hidden('no-touch'), true);
  assert.match(b.ids.hwNote.textContent, /no display/);
  await b.stream();
  assert.equal(b.ids.mood.textContent, 'Dancing');
  b.ids.mirror.hidden = true;
  b.ids.sky.onclick();
  assert.equal(b.ids.mirror.hidden, true);
  for (const id of ['pages', 'noteSection', 'oledControls', 'displaySection', 'eyesSection', 'musicMode', 'looks'])
    assert.ok(hasClass(id, 'oled'), id);
  assert.ok(hasClass('touchGuide', 'touch'));
});
test('a working display that is switched off still reads OLED off', async () => {
  const b = await boot({ caps: hardware(), live: { raw: '', id: null } });
  await b.stream();
  assert.equal(b.ids.mood.textContent, 'OLED off');
});
test('touch instructions all disappear on a build without touch', () => {
  // Remove touch-only markup, then look for leftover tapping advice.
  const html = page.slice(page.indexOf('<body>'), page.indexOf('<script>'))
    .replace(/<(details|span|h2|p)\b[^>]*class="touch"[^>]*>[\s\S]*?<\/\1>/g, '');
  assert.doesNotMatch(html, /\b(tap|taps|sensor|hold for)\b/i);
});
test('battery appears only with a real reading', async () => {
  const b = await boot({ caps: hardware() });
  assert.doesNotMatch(b.ids.links.textContent, /Battery/);
  Object.assign(b.world.info, { percent: 83, millivolts: 3980 });
  await b.refresh();
  assert.match(b.ids.links.textContent, /Battery 83% \(3\.98 V\)/);
});
test('a build without Blynk does not report it offline', async () => {
  const b = await boot({ caps: hardware({ cloud: false }) });
  assert.doesNotMatch(b.ids.links.textContent, /Blynk/);
});
