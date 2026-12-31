const char pageHtml[] PROGMEM=R"HTML(<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#fff9f3"><title>Desk Buddy</title>
<style>
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
:root{--ink:#382e4b;--paper:#fff9f3;--berry:#854467;--pink:#ffd9e6;--line:#ede3e4;--mint:#c8f0df}
body{margin:auto;background:var(--paper);color:var(--ink);font:16px/1.4 system-ui,sans-serif;max-width:740px;padding:18px 16px 124px}
h1,h2,h3,p{margin:0}h1{font-size:24px;letter-spacing:-1px}h2{letter-spacing:-.7px;font-size:21px}h3{font-size:16px}
header,.row,label,.pair,nav{display:flex;align-items:center;justify-content:space-between;gap:10px}
header{padding:5px 3px 18px}header span{font-size:12px;font-weight:700;color:#685c77}#dot:before{content:"";display:inline-block;border-radius:10px;width:9px;height:9px;background:#ed906f;margin-right:6px}#dot.ok:before{background:#32a879}
small,p{font-size:14px;color:#756782}p{margin:6px 0 12px}
button,input,select{min-width:0;font:inherit;color:inherit;border:0;border-radius:16px;min-height:48px;padding:10px 13px;background:#f4eff8}
button{cursor:pointer;font-weight:700;transition:transform .15s}button:active{transform:scale(.96)}button:disabled{opacity:.55}
input,select{max-width:55%}input[type=range]{padding:0;accent-color:#a85b83;width:46%}input[type=checkbox]{appearance:none;width:48px;height:28px;min-height:28px;border-radius:22px;background:#e2dce8;padding:4px}input[type=checkbox]:before{content:"";display:block;background:white;width:20px;height:20px;border-radius:50%;box-shadow:0 1px 3px #35213c24;transition:.2s}input:checked{background:#7a579d}input:checked:before{transform:translateX(20px)}
label{min-height:58px;padding:6px 0;font-size:15px;font-weight:550}label+label{border-top:1px solid var(--line)}
section,article{background:white;border:1px solid var(--line);border-radius:26px;margin-bottom:14px;padding:18px;box-shadow:0 4px 0 #53395708}
section h2{margin-bottom:9px}.primary{background:var(--ink);color:white}.rose{background:var(--pink)}.full{width:100%;margin-top:10px}
.pair>*{flex:1}.pair{align-items:stretch;margin:10px 0}.pair article{margin:0;min-width:0;padding:15px;border:none}
.grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}
#sky{background:linear-gradient(#dbd7ff,#ffe2e3 76%);position:relative;overflow:hidden;border-radius:30px;margin-bottom:14px;min-height:246px}
#sky svg{display:block;width:100%;height:235px;margin-top:28px}
#sky h2{position:absolute;left:20px;top:19px;font-size:25px}
#sky small{position:absolute;left:21px;top:54px;color:#615577}
#pet{transform-origin:200px 181px;animation:breathe 4s ease-in-out infinite}
#eyes{transform-origin:200px 134px;animation:blink 5s infinite}
@keyframes breathe{50%{transform:translateY(-4px) scaleY(1.02)}}@keyframes blink{0%,44%,48%,100%{transform:scaleY(1)}46%{transform:scaleY(.08)}}
@media(prefers-reduced-motion:reduce){*{animation:none!important}}
nav{position:fixed;bottom:max(12px,env(safe-area-inset-bottom));left:50%;transform:translateX(-50%);background:#fff;width:min(94%,560px);padding:7px;border:1px solid var(--line);border-radius:25px;box-shadow:0 6px 30px #34234724;gap:2px;z-index:4}
nav button{flex:1;font-size:11px;padding:7px 2px;background:white;color:#766880}
nav svg{width:23px;height:23px;display:block;margin:auto auto 4px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}
nav button.on{background:#ede6ff;color:#503879}button.on{background:var(--mint)}
#toast{position:fixed;bottom:105px;left:50%;transform:translateX(-50%);padding:12px 18px;border-radius:16px;background:var(--ink);color:white;width:max-content;max-width:90%;z-index:5}
#time{font-size:clamp(48px,14vw,74px);font-weight:750;letter-spacing:-3px;font-variant-numeric:tabular-nums}
#focusHero{text-align:center;background:#ffe4dc;padding:26px 18px}progress{width:88%;height:12px;accent-color:#864b72}
#temp,#miniTime{display:block;font-size:27px;letter-spacing:-1px;margin:7px 0}
#preview{width:100px;image-rendering:pixelated;background:var(--ink);border-radius:12px}
#pages button{font-size:14px}#pages{grid-template-columns:repeat(2,1fr)}
@media(min-width:530px){#pages{grid-template-columns:repeat(4,1fr)}body{padding:28px 25px 130px}#sky svg{height:300px}}
[hidden]{display:none!important}.wide{width:100%;max-width:none}.sub{font-size:13px}.clip{overflow-wrap:anywhere}
</style></head><body>
<header><h1>Desk Buddy<span style="color:#db6485;font-size:22px"> ♥</span></h1><span id="dot">Connecting</span></header>
<main id="Home">
<div id="sky"><h2 id="greet">Hello, friend</h2><small id="mood">Waking up…</small>
<svg viewBox="0 0 400 240" aria-label="A little rosy-cheeked bunny in a meadow" role="img">
<defs><g id="star"><path d="M0 -10Q1 -1 9 0Q1 1 0 10Q-1 1-9 0Q-1-1 0-10" fill="#fffcdd"/></g>
<g id="flower" fill="#fff9ef"><circle cx="-5" r="5"/><circle cy="-5" r="5"/><circle cx="5" r="5"/><circle cy="5" r="5"/><circle r="4" fill="#fcb566"/></g></defs>
<circle cx="333" cy="46" r="24" fill="#ffe990"/>
<path d="M-80 124Q-76 104-43 109Q-15 63 13 101Q57 95 59 124M284 75Q283 59 302 60Q324 26 347 57Q380 52 383 75" fill="#fffaf2"/>
<use href="#star" x="101" y="84"/><use href="#star" x="280" y="112"/><use href="#star" x="252" y="29"/>
<path d="M-400 188Q-100 100 103 169T560 132V250H-400" fill="#bfcbe6"/>
<path d="M-400 223Q-40 120 179 190T740 106V250H-400" fill="#a4d9bf"/>
<path d="M-400 235Q120 200 249 182T740 199V250H-400" fill="#c8eac3"/>
<ellipse cx="200" cy="206" rx="87" ry="10" fill="#99c9a6"/>
<g id="pet" fill="#fffaf1" stroke="#49364b" stroke-width="4" stroke-linecap="round">
<path d="M153 178Q134 211 161 208H240Q267 207 247 176" />
<path d="M156 91C120 30 159 15 183 79Q200 76 218 79C237 14 281 30 244 92C305 149 262 187 201 185C117 186 113 131 156 91Z"/>
<path d="M154 54L164 75M247 54L237 75" stroke="#ffbac8" stroke-width="9"/>
<g stroke="none" fill="#ffb3bf"><ellipse cx="153" cy="146" rx="12" ry="7"/><ellipse cx="247" cy="146" rx="12" ry="7"/></g>
<g id="eyes" fill="#423047" stroke="none"><ellipse cx="171" cy="134" rx="7" ry="11"/><ellipse cx="229" cy="134" rx="7" ry="11"/><g fill="white"><circle cx="173" cy="130" r="2.6"/><circle cx="231" cy="130" r="2.6"/></g></g>
<path id="smile" d="M190 147Q195 153 200 146Q205 153 210 147" fill="none" stroke-width="3"/>
<path d="M162 194Q151 170 177 179M238 194Q249 170 223 179" />
<path fill="#ff7998" stroke-width="3" d="M200 204L181 187C168 172 193 165 200 178C210 163 232 175 219 187Z"/>
</g><use href="#flower" x="64" y="184"/><use href="#flower" x="305" y="204"/><use href="#flower" x="360" y="181"/><use href="#flower" x="91" y="223"/>
</svg></div>
<div class="pair"><article style="background:#ffedc2"><h3>Weather</h3><strong id="temp">—</strong><small id="conditions">Waiting for sync</small><button class="full" onclick="go('More')">Forecast</button></article>
<article style="background:#e5def9"><h3 id="phase">Focus</h3><strong id="miniTime">25:00</strong><small id="timerStatus">Ready</small><button class="full" onclick="go('Focus')">Timer</button></article></div>
<section><h2>On your desk</h2><div class="grid" id="pages"></div><div id="homeControls"></div></section>
<section><h2>Little notes</h2><input class="wide" id="note" maxlength="96" placeholder="You’ve got this!"><button class="primary full" onclick="send({8:$('note').value})">Show on OLED</button></section>
</main>
<main id="Focus" hidden>
<section id="focusHero"><h2 id="timerTitle">Focus time</h2><div id="time">25:00</div><progress id="progress" value="0" max="1"></progress><p id="timerNote"></p>
<div class="pair"><button id="run" class="primary" onclick="timerAction()">Start</button><button onclick="send({20:3})">Reset</button></div></section>
<section><h2>Session length</h2><div class="pair" id="presets"></div><div id="minutes"></div><p>A five-minute break follows each session. Tap the sensor on the timer page to pause or resume.</p></section>
<section><h2>Gentle reminders</h2><input id="reminder" class="wide" maxlength="96" placeholder="Time for a stretch"><div id="interval"></div><div class="pair"><button class="primary" onclick="send({21:$('reminder').value})">Save</button><button onclick="$('reminder').value='';send({21:''})">Clear</button></div></section></main>
<main id="Style" hidden>
<section><h2>Personality</h2><p>Faces change on their own. Tap once for a smile or twice for heart eyes.</p><div id="personality"></div></section>
<section><h2>Display</h2><div id="screen"></div></section>
<section><h2>Little lights</h2><div id="lights"></div></section>
<section><h2>Custom eyes</h2><p>Pick up to eight pictures or a saved .hex pack. Light pixels glow. Saving replaces the previous pack.</p><input class="wide" type="file" accept="image/*,.hex,text/plain" multiple id="files"><div class="pair"><canvas width="32" height="32" id="preview"></canvas><button id="upload" disabled>Use eyes</button><button disabled id="exportPack">Export</button></div></section>
</main>
<main id="Music" hidden><section style="background:#eadffd"><h2 class="clip" id="track">No track</h2><p class="clip" id="artist"></p><progress id="trackProgress"></progress><div class="pair"><button onclick="send({17:3})">Back</button><button class="primary" onclick="send({17:1})">Play / pause</button><button onclick="send({17:2})">Next</button></div><button class="full" onclick="send({17:4})">Volume +</button></section>
<section><h2>Touch controls</h2><div id="musicMode"></div><p>Tap once to play or pause, twice to skip and three times to go back. Hold for one second to turn up or two to turn down. Four taps toggle music mode.</p><small id="ble"></small></section></main>
<main id="More" hidden>
<section><h2>Weather</h2><p id="weatherStatus"></p><input id="city" class="wide" placeholder="City or suburb"><button class="primary full" onclick="findCity()">Find city</button><div id="cities"></div><button class="full" onclick="weather()">Refresh now</button><p class="sub">Open-Meteo receives your city search and city coordinates. Android checks every 30 minutes when connected.</p></section>
<section><h2>Connections</h2><p id="links"></p>
<label>Dashboard<input id="browserName" maxlength="20" placeholder="Auto"></label><button class="full" id="nameBrowser">Save dashboard name</button>
<label>Bluetooth<input id="bleName" maxlength="20" placeholder="Device name"></label><button class="full" onclick="send({bleName:$('bleName').value})">Name connected BLE device</button>
<button id="settings" class="full primary" hidden>Phone &amp; pairing settings</button></section></main>
<nav id="nav"></nav><output id="toast" hidden></output>
<script>
'use strict';
const $=id=>document.getElementById(id), native=window.Buddy;
const paths={Home:'M3 10L12 3L21 10V21H14V14H10V21H3Z',Focus:'M9 2H15 M12 7V13L15 15 M12 5A8 8 0 1 0 12.1 5Z',Style:'M12 2L15 9L22 12L15 15L12 22L9 15L2 12L9 9Z',Music:'M9 18V6L21 3V15M9 18A3 3 0 1 1 8.99 18M21 15A3 3 0 1 1 20.99 15',More:'M4 6H20M4 12H20M4 18H20M8 4V8M16 10V14M9 16V20'};
let current='Home',s=[],info={},left=0,lastSync=0,serial=0,busy=false,toastTimer,version=0;
const pending=new Map();
function toast(t){$('toast').hidden=false;$('toast').textContent=t;clearTimeout(toastTimer);toastTimer=setTimeout(()=>$('toast').hidden=true,3200)}
function button(parent,title,action){
 let el=document.createElement('button');el.textContent=title;el.onclick=action;$(parent).append(el);return el
}
for(let [tab,path] of Object.entries(paths)){
 let b=button('nav',tab,()=>go(tab));b.id='nav'+tab;b.insertAdjacentHTML('afterbegin','<svg viewBox="0 0 24 24"><path d="'+path+'"/></svg>')
}
function go(tab){for(let k in paths){$(k).hidden=k!==tab;$('nav'+k).classList.toggle('on',tab===k)}current=tab;scrollTo(0,0)}
go(current);
window.finishRequest=(id,result)=>{let entry=pending.get(id);if(entry){pending.delete(id);entry(result)}};
async function api(path,body){
 let data=body==null?null:typeof body==='string'?body:new URLSearchParams(body).toString();
 if(native){
   let result=await new Promise(resolve=>{let id=++serial;pending.set(id,resolve);native.call(id,path,data);setTimeout(()=>finishRequest(id,null),12000)});
   if(result==null)throw Error('Check Wi-Fi and pairing');return result
 }
 let r=await fetch(path,{cache:'no-store',method:data===null?'GET':'POST',headers:{'X-Buddy':'1','Content-Type':path==='/frames'?'text/plain':'application/x-www-form-urlencoded'},body:data});
 if(r.status===401){location.reload();throw Error('Pair again')}
 if(!r.ok)throw Error('Check your connection or settings');return r.text()
}
const controls={};
function control(box,p,title,options,min=0,type='range'){
 let row=document.createElement('label'),label=document.createElement('span');label.textContent=title;row.append(label);
 let el=document.createElement(Array.isArray(options)?'select':'input');
 if(Array.isArray(options))options.forEach((x,i)=>el.add(new Option(x,i)));
 else if(options===1)el.type='checkbox';
 else{el.type=type;el.min=min;el.max=options;if(type==='range')el.oninput=()=>label.textContent=title+' · '+el.value}
 el.onchange=()=>{if(el.reportValidity())send({[p]:options===1?+el.checked:el.value})};
 controls[p]=value=>{if(document.activeElement===el&&el.type==='number')return;
 if(options===1)el.checked=!!value;else{el.value=value;if(el.oninput)el.oninput()}};
 row.append(el);$(box).append(row)
}
const pages=['Face','Clock','Note','Status','Weather','Focus','Music','Alerts'];
pages.forEach((name,i)=>button('pages',name,()=>send({9:i,10:0,39:1})));
control('homeControls',10,'Sleep',1);control('homeControls',39,'OLED power',1);
control('personality','idle','Idle seconds',900,15,'number');
control('personality',5,'Animate',1);control('personality',13,'Motion speed',10,1);
control('personality',11,'Eye style',['Soft','Round','Square','Narrow','Custom']);
control('personality',14,'Motion pack',20);
control('screen',4,'Brightness',255,1);control('screen',12,'Theme',['Classic','Frame','Dots','Underline','Bubbles','Stars','Plus','Bot','Brackets','Waves']);
control('screen',6,'Rotation',['0°','90°','180°','270°']);control('screen',7,'Invert',1);
control('lights',38,'Preset',['Individual','Heart','Colour','Both','Off']);control('lights',1,'Colour LED',1);control('lights',2,'Heart LED',1);
control('minutes',19,'Minutes',120,5,'number');control('interval',22,'Interval (min)',1440,1,'number');
control('musicMode',16,'Music gestures',1);
[15,25,45].forEach(n=>button('presets',n+' min',()=>send({19:n})));
const clock=n=>String(Math.floor(n/60)).padStart(2,'0')+':'+String(n%60).padStart(2,'0');
function timerAction(){send({20:s[29]===1||s[29]===3?2:1})}
function displayTime(){
 if(!s.length)return;
 let t=s[29],secs=t?Math.max(0,left-((t===2)?0:Math.floor((Date.now()-lastSync)/1000))):s[19]*60;
 $('miniTime').textContent=$('time').textContent=clock(secs);
 $('phase').textContent=$('timerTitle').textContent=t===3?'Break':'Focus';
 $('timerStatus').textContent=$('timerNote').textContent=['Ready','In progress','Paused','Stretch a little'][t];
 $('run').textContent=['Start','Pause','Resume','Pause'][t];$('progress').value=t?Math.max(0,1-secs/(t===3?300:s[19]*60)):0
}
setInterval(displayTime,500);
const names='Calm Happy Sad Wink Angry Sleepy Dizzy Love Curious Serious Tired Surprised Tiny Puzzled Rings Plus Left Right Up Down Worried Glasses Tears Robot'.split(' ');
let initial=true;
function draw(){
 for(let [p,fn] of Object.entries(controls))fn(p==='idle'?info.seconds:s[p]);
 Array.from($('pages').children).forEach((el,i)=>el.classList.toggle('on',s[9]===i));
 $('greet').textContent=s[10]?'Sweet dreams':s[29]===1?'Let’s focus':s[33]===1?'Now playing':'Hello, friend';
 $('mood').textContent=names[info.face]+'  ·  '+pages[s[9]]+(info.percent>=0?'  ·  '+info.percent+'%':'');
 $('eyes').style.animation=(s[10]||info.face===5||!s[5])?'none':'';
 $('eyes').style.transform=s[10]||info.face===5?'scaleY(.12)':'';
 $('pet').style.animation=s[5]?'':'none';
 $('smile').setAttribute('d',[2,10,20,22].includes(info.face)?'M193 149 Q200 141 207 149':'M190 147Q195 153 200 146Q205 153 210 147');
 $('temp').textContent=info.temp?info.temp+'°C':'—';
 $('conditions').textContent=info.sky||'Waiting for sync';
 $('weatherStatus').textContent=(info.city.split('|')[0]||'Choose a city')+' · '+(info.temp?info.temp+'°C '+info.sky+' · '+(info.observed?new Date(info.observed*1000).toLocaleString():'Last reading'):'No reading yet');
 $('track').textContent=info.song||'No track';$('artist').textContent=info.artist||'Connect a phone to share track details';
 $('trackProgress').value=s[36]?s[35]/s[36]:0;
 $('ble').textContent=s[18]?'Bluetooth connected':'Pair with Desk Buddy in Bluetooth settings';
 $('links').textContent=(info.cloud?'Blynk online':'Blynk offline')+' · '+$('ble').textContent;
 if(initial){$('note').value=info.note;$('reminder').value=info.reminder;initial=false}
 displayTime()
}
async function refresh(){
 if(busy||document.hidden)return;busy=true;let id=version;
 try{let state=JSON.parse(await api('/state')), details=JSON.parse(await api('/personality'));
 if(id!==version)return;s=state;info=details;lastSync=Date.now();left=s[28];draw();
 $('dot').className='ok';$('dot').textContent='Connected'
 }catch(e){$('dot').className='';$('dot').textContent='Reconnecting…'}finally{busy=false}
}
async function send(data){
 version++;
 try{await api('/set',data);await refresh();return true}
 catch(e){toast(e.message);return false}
}
async function findCity(){
 let q=$('city').value.trim();if(!q)return;
 try{let r=await fetch('https://geocoding-api.open-meteo.com/v1/search?count=5&name='+encodeURIComponent(q));
 let list=(await r.json()).results||[];$('cities').textContent='';
 if(!list.length)toast('Try the nearest larger town');
 for(let x of list){let name=x.name+', '+(x.admin1||x.country);button('cities',name,async()=>{
 let city=name.replaceAll('|',' ').slice(0,40)+'|'+x.latitude+','+x.longitude;
 if(await send({city})){info.city=city;$('cities').textContent='';weather()}
 }).className='full'}
 }catch{toast('Could not reach Open-Meteo')}
}
async function weather(){
 let coords=(info.city||'').split('|')[1];if(!coords){toast('Choose a city first');return}
 try{let [lat,lon]=coords.split(',').map(Number);
 let r=await fetch('https://api.open-meteo.com/v1/forecast?latitude='+lat+'&longitude='+lon+'&current=temperature_2m,weather_code');
 let d=(await r.json()).current,c=d.weather_code;
 let sky=c===0?'Clear':c<=3?'Cloudy':c<=48?'Fog':c<60?'Drizzle':c<70?'Rain':c<80?'Snow':c<85?'Showers':c<90?'Snow':'Storm';
 if(await send({23:d.temperature_2m,24:sky}))toast('Forecast updated')
 }catch{toast('Weather unavailable. Try again later.')}
}
let hex='';
$('files').onchange=async e=>{
 hex='';$('upload').disabled=$('exportPack').disabled=true;
 let ctx=$('preview').getContext('2d'),files=Array.from(e.target.files).slice(0,8);
 try{
 if(files.length===1&&files[0].name.toLowerCase().endsWith('.hex')){
 hex=(await files[0].text()).trim();
 if(!/^([0-9a-f]{256}){1,8}$/i.test(hex))throw Error();
 ctx.fillStyle='black';ctx.fillRect(0,0,32,32);ctx.fillStyle='white';
 for(let i=0;i<1024;i++)if(parseInt(hex[i>>2],16)&(8>>(i%4)))ctx.fillRect(i%32,i>>5,1,1)
 }else for(let file of files){
 let img=await createImageBitmap(file,{resizeWidth:32,resizeHeight:32});ctx.fillStyle='black';ctx.fillRect(0,0,32,32);ctx.drawImage(img,0,0,32,32);img.close();
 let data=ctx.getImageData(0,0,32,32).data;
 for(let i=0;i<4096;i+=32){let byte=0;for(let j=i;j<i+32;j+=4)byte=2*byte+Number(data[j]+data[j+1]+data[j+2]>382);hex+=byte.toString(16).padStart(2,'0')}
 }
 $('upload').disabled=$('exportPack').disabled=!hex
 }catch{toast('Choose pictures or a valid .hex pack')}
};
$('upload').onclick=async()=>{try{await api('/frames',hex);toast('Custom eyes saved');refresh()}catch(e){toast(e.message)}};
$('exportPack').onclick=()=>{if(native)return native.save(hex);let a=document.createElement('a');a.href='data:text/plain,'+hex;a.download='eyes.hex';a.click()};
const hello=()=>api('/hello',{name:$('browserName').value}).catch(()=>{});
try{$('browserName').value=localStorage.getItem('buddyName')||(native?native.nickname():'')}catch{}
$('nameBrowser').onclick=()=>{try{localStorage.setItem('buddyName',$('browserName').value)}catch{}hello();toast('Name saved')};
if(native){$('settings').hidden=false;$('settings').onclick=()=>native.settings()}
hello();refresh().then(()=>{if(!native&&info.city&&Date.now()/1000-info.observed>1800)weather()});
setInterval(()=>{if(!document.activeElement.matches('input,select')||document.activeElement.type!=='range')refresh()},5000);
document.addEventListener('visibilitychange',()=>{if(!document.hidden)refresh()});
</script></body></html>)HTML";
