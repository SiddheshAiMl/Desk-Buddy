// Run with node --test tests/mirror.cjs. No network or board required.
const test = require('node:test');
const assert = require('node:assert/strict');
const vm = require('node:vm');
const fs = require('node:fs');
const path = require('node:path');
const page = fs.readFileSync(path.join(__dirname, '../firmware/DeskBuddy/page.h'), 'utf8');
const code = page.slice(page.indexOf('function paint('), page.indexOf('setInterval(stream,'));
const full = Buffer.alloc(1024, 255).toString('base64');

function dashboard() {
  const ui = { children: [], classList: { toggle() {} }, setAttribute() {},
    getContext() { return this; }, toDataURL() { return ''; },
    createImageData(w,h) { return {data: new Uint8Array(w*h*4)}; },
    putImageData(image) { this.alpha = image.data[3]; }
  };
  let observer;
  const box = {
    atob, current:'Home', document:{hidden:false}, installing:false, busy:false,
    mirrorBusy:false, s:[1], info:{mirror:2}, caps:{display:{state:'available'}}, lastPixels:'', version:0,
    window:{IntersectionObserver:true},
    IntersectionObserver:class { constructor(cb){ observer=cb; } observe(){} },
    $:()=>ui, names:['Calm'], showLights(){}, requests:[],
    api:async url=>{box.requests.push(url);return JSON.stringify(box.reply)}
  };
  vm.runInNewContext(code,box);
  box.mood = () => ui.textContent;
  box.frame = async (raw,id,lock=0,invert=0,reaction='') => {
    box.reply=[0,0,invert,0,0,lock,0,0,0,0,0,raw,id];
    if (reaction) box.reply.push(reaction);
    await box.stream();
    return ui.alpha;
  };
  box.visible = isIntersecting=>observer([{target:ui,isIntersecting}]);
  return box;
}

test('reaction labels follow the board even when pixels are cached', async()=>{
  const b=dashboard();
  await b.frame(full,7,0,0,'Looking around');
  assert.equal(b.mood(),'Looking around');
  await b.frame(null,7,0,0,'Napping');
  assert.equal(b.mood(),'Napping');
  await b.frame('',null,1,0,'Napping');
  assert.equal(b.mood(),'Pair on the OLED');
  await b.frame(full,8);
  assert.equal(b.mood(),'Calm · Face');
});

test('birthday accepts leap day, blocks impossible dates and can be cleared',async()=>{
  const ui={birthMonth:{add(){}},birthDay:{},saveBirth:{}};
  const writes=[], messages=[];
  const script=page.slice(page.indexOf("['Disabled','January'"),page.indexOf("control('screen','hour12'"));
  vm.runInNewContext(script,{$:id=>ui[id],Option:class{},toast:s=>messages.push(s),
    send:async fields=>{writes.push(fields.birthday);return true}});
  for (const [month,day] of [[2,29],[2,30],[4,31],[9,''],[8,2.5],[12,31],[0,'']]) {
    ui.birthMonth.value=String(month);
    ui.birthDay.value=String(day);
    await ui.saveBirth.onclick();
  }
  assert.deepEqual(writes,[229,1231,0]);
  assert.equal(messages.filter(s=>s==='Check the day for that month').length,4);
});

test('reuse pixels but redraw on inversion, blank on pairing and refetch after unlock', async()=>{
  let b=dashboard();
  assert.equal(await b.frame(full,17),255);
  assert.equal(await b.frame(null,17),255);
  assert.equal(await b.frame(null,17,0,1),0);
  assert.equal(await b.frame(null,17),255);
  assert.equal(await b.frame('',null,1),0);
  assert.equal(await b.frame(full,18),255);
  assert.deepEqual(b.requests,['/live',...Array(4).fill('/live?since=17'),'/live']);
});
test('pause offscreen, ignore stale responses, request a fresh frame after a failure', async()=>{
  const b=dashboard();
  b.visible(false);
  await b.stream();
  b.visible(true);
  b.document.hidden=true;
  await b.stream();
  assert.equal(b.requests.length,0);
  b.document.hidden=false;
  let pending=b.frame(full,1);
  b.version++;
  await pending;
  assert.equal(await b.frame(full,2),255);
  await b.frame('invalid!',3);
  assert.equal(await b.frame(full,4),255);
  assert.deepEqual(b.requests,['/live','/live','/live?since=2','/live']);
});
test('legacy firmware continues to get ordinary requests', async()=>{
  const b=dashboard();
  b.info.mirror=1;
  await b.frame(full,undefined);
  await b.frame(full,undefined);
  assert.deepEqual(b.requests,['/live','/live']);
});
