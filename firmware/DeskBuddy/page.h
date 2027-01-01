const char pageHtml[] PROGMEM=R"HTML(<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#09111d"><title>Desk Buddy</title>
<style>
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
:root{--ink:#edf6ff;--paper:#09111d;color-scheme:dark;--line:#26394c;--mint:#65e4c2}
body{margin:auto;background:var(--paper);color:var(--ink);font:16px/1.4 system-ui,sans-serif;max-width:740px;padding:18px 16px 124px}
h1,h2,h3,p{margin:0}h1{font-size:24px;letter-spacing:-1px}h2{letter-spacing:-.7px;font-size:21px}h3{font-size:16px}
header,.row,label,.pair,nav{display:flex;align-items:center;justify-content:space-between;gap:10px}
header{padding:5px 3px 18px}header span{font-size:12px;font-weight:700;color:#a6c4d9}#dot:before{content:"";display:inline-block;border-radius:10px;width:9px;height:9px;background:#ed906f;margin-right:6px}#dot.ok:before{background:#32a879}
small,p{font-size:14px;color:#afc5d9}p{margin:6px 0 12px}
button,input,select{min-width:0;font:inherit;color:inherit;border:0;border-radius:13px;min-height:48px;padding:10px 13px;background:#23374c}
button{cursor:pointer;font-weight:700;transition:transform .15s}button:active{transform:scale(.96)}button:disabled{opacity:.55}
input,select{max-width:55%}input[type=range]{padding:0;accent-color:#65e4c2;width:46%}input[type=checkbox]{appearance:none;width:48px;height:28px;min-height:28px;border-radius:22px;background:#405269;padding:4px}input[type=checkbox]:before{content:"";display:block;background:white;width:20px;height:20px;border-radius:50%;box-shadow:0 1px 3px #35213c24;transition:.2s}input:checked{background:#16a989}input:checked:before{transform:translateX(20px)}
label{min-height:58px;padding:6px 0;font-size:15px;font-weight:550}label+label{border-top:1px solid var(--line)}
section,article{background:#111f30;border:1px solid var(--line);border-radius:20px;margin-bottom:14px;padding:18px;box-shadow:0 4px 0 #53395708}
section h2{margin-bottom:9px}.primary{background:var(--mint);color:#072022}.full{width:100%;margin-top:10px}
.pair>*{flex:1}.pair{align-items:stretch;margin:10px 0}.pair article{margin:0;min-width:0;padding:15px;border:none}
.grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}
#sky{background:linear-gradient(155deg,#143253,#244870 53%,#288f9d);position:relative;overflow:hidden;border-radius:22px;margin-bottom:14px;min-height:246px}
#sky svg{display:block;width:100%;height:235px;margin-top:39px}
#sky h2{position:absolute;left:20px;top:19px;font-size:25px}
#sky small{position:absolute;left:21px;top:54px;color:#c1e2ff}
#sky{background:linear-gradient(155deg,#08152e,#173760 60%,#45558d);cursor:zoom-in}
#sky[data-day=morning]{background:linear-gradient(152deg,#334775,#ed9770 63%,#ffe5ab);--ridge:#92627b;--near:#5a516d;--pines:#323953}
#sky[data-day=afternoon]{background:linear-gradient(145deg,#175387,#50b2de 64%,#d9f6fc);--ridge:#437e9d;--near:#226477;--pines:#114256}
#sky[data-day=evening]{background:linear-gradient(155deg,#392c62,#a14a68 54%,#ff9a56);--ridge:#864763;--near:#543c62;--pines:#292d4e}
#sky:not([data-day=night]) #stars,#sky[data-day=night] #sun,#sky:not([data-day=night]) #crescent{display:none}
#sky[data-day=morning] #sun{transform:translateY(24px)}
#sky[data-day=evening] #sun{transform:translateY(49px)}
#sky[data-day=afternoon] #sun{transform:translateY(-10px)}
#sky[data-day=afternoon] #sunCore{fill:#fff6c2}
#sky[data-day=evening] #sunCore{fill:#ffad62}
#sky h2,#sky small{color:white!important;text-shadow:0 1px 6px #071b37}
#sky:before{content:'';position:absolute;inset:0;background:radial-gradient(ellipse at left top,#06182f77,transparent 52%);pointer-events:none}
#visor,#mirror{image-rendering:pixelated}
#mirror{width:100%;max-height:300px;object-fit:contain;background:#0b2136;border-radius:14px;margin:0 auto 12px}
#bulbs{display:grid;grid-template-columns:repeat(auto-fit,minmax(90px,1fr));gap:7px;margin-bottom:12px}
#bulbs button{padding:8px 3px;font-size:14px}
#bulbs button[aria-pressed=true]{background:#305448;color:#a0ffda;box-shadow:inset 0 0 0 1px #55cba0}
#heartLed.lit{fill:#ff657c}#colourLed.lit{fill:#72ffdc}
@media(prefers-reduced-motion:reduce){*{animation:none!important}}
nav{position:fixed;bottom:max(12px,env(safe-area-inset-bottom));left:50%;transform:translateX(-50%);background:#101e30;width:min(94%,560px);padding:7px;border:1px solid var(--line);border-radius:25px;box-shadow:0 6px 30px #34234724;gap:2px;z-index:4}
nav button{flex:1;font-size:11px;padding:7px 2px;background:transparent;color:#a7c2d9}
nav svg{width:23px;height:23px;display:block;margin:auto auto 4px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}
nav button.on{background:#1a3d45;color:#69f0c7}button.on{background:var(--mint);color:#072022}
#toast{position:fixed;bottom:105px;left:50%;transform:translateX(-50%);padding:12px 18px;border-radius:13px;background:var(--mint);color:#072022;width:max-content;max-width:90%;z-index:5}
#time{font-size:clamp(48px,14vw,74px);font-weight:750;letter-spacing:-3px;font-variant-numeric:tabular-nums}
#focusHero{text-align:center;background:#163648;padding:26px 18px}progress{width:88%;height:12px;accent-color:#65e4c2}
#temp,#miniTime{display:block;font-size:27px;letter-spacing:-1px;margin:7px 0}
#preview{width:100px;image-rendering:pixelated;background:#000;border-radius:12px}
#pages button{font-size:14px}#pages{grid-template-columns:repeat(2,1fr)}
@media(min-width:530px){#pages{grid-template-columns:repeat(4,1fr)}body{padding:28px 25px 130px}#sky svg{height:300px}}
[hidden],.no-oled .oled,.no-touch .touch{display:none!important}#looks label,#oledControls label{border-top:1px solid var(--line)}.wide{width:100%;max-width:none}.sub{font-size:13px}.clip{overflow-wrap:anywhere}
#emoji{display:grid;grid-template-columns:repeat(6,1fr);gap:5px;margin:12px 0}#emoji button{font-size:22px;padding:2px}
#pages button{display:flex;align-items:center;gap:9px;text-align:left}
#pages button span{font-size:19px}
summary{font-weight:700;cursor:pointer;padding:9px 0}
#sky svg{height:auto;max-height:292px}
#sky{min-height:0}
#sky h2{top:14px}#sky small{top:47px}
#temp,#miniTime{color:#75f1d0}
#system{font:600 12px monospace;color:#72eaca;letter-spacing:.6px;margin:0 2px 14px}
#miniTime,#time,#temp{font-family:monospace}
.pair article button{background:#ffffff12;font-size:14px}
.pair article small{display:block;min-height:22px}
</style></head><body>
<header><h1>Desk Buddy</h1><span id="dot">Connecting</span></header>
<main id="Home">
<div class="row" id="system"><span>ESP32-C3 // <span id="version">SYS</span></span><time id="now"></time></div>
<div id="sky" role="button" tabindex="0" aria-label="Enlarge live OLED" aria-expanded="false" data-day="night"><h2 id="greet">Hey, buddy</h2><small id="mood">Waking up…</small>
<svg viewBox="0 0 400 240" aria-label="Desk Buddy in the mountains" role="img">
<defs>
 <linearGradient id="shell" x2=".45" y2="1"><stop stop-color="#f4fcff"/><stop offset="1" stop-color="#91b8d3"/></linearGradient>
 <linearGradient id="moon" x2=".4" y2="1"><stop stop-color="#ffdf94"/><stop offset="1" stop-color="#ff9161"/></linearGradient>
 <g id="pine" fill="var(--pines,#10243d)"><path d="M0 0L-9 20H-5L-14 35H-8L-19 53H19L8 35H14L5 20H9Z"/></g>
 <g id="star" fill="#a6ffef"><path d="M0 -6L1 0L6 1L1 2L0 7L-1 2L-6 1L-1 0Z"/></g>
</defs>
<g id="sun"><circle cx="321" cy="42" r="49" fill="#ffcf7f" opacity=".18"/><circle id="sunCore" cx="321" cy="42" r="33" fill="url(#moon)"/>
<path d="M272 58H348M305 67H415M231 46H267" stroke="#ffedd7" opacity=".68" stroke-width="5" stroke-linecap="round"/></g>
<g id="crescent"><circle cx="320" cy="38" r="43" fill="#93bfff" opacity=".09"/><path fill="#e2f6ff" d="M325 8A31 31 0 1 0 349 53A32 32 0 0 1 325 8"/></g>
<g id="stars">
<use href="#star" x="90" y="64"/><use href="#star" x="242" y="25"/><use href="#star" x="365" y="104"/>
<path stroke="#bef5ff" stroke-width="3" stroke-linecap="round" d="M120 35h0M52 81h0M227 49h0M278 14h0M384 29h0M253 65h0M71 42h0"/>
</g><path fill="var(--ridge,#46789a)" d="M-300 162L2 111 35 126 111 72 192 147 278 102 302 122 360 77 440 140 700 161V240H-300Z"/>
<path fill="#96c9db" d="M79 95L111 72 146 105 113 89 104 98 102 90ZM333 98L360 77 391 102 362 91 352 95 354 89Z"/>
<path fill="var(--near,#205074)" d="M-300 160L-60 155 32 90 140 172 258 135 310 159 416 103 700 166V240H-300Z"/>
<path fill="#133755" d="M-300 161Q80 140 165 187Q249 205 467 132L700 150V250H-300Z"/>
<use href="#pine" x="38" y="116"/><use href="#pine" x="66" y="142"/><use href="#pine" x="346" y="131"/><use href="#pine" x="375" y="117"/>
<path fill="var(--pines,#10243d)" d="M-300 132Q30 148 102 176T406 153L700 124V260H-300Z"/>
<ellipse cx="200" cy="219" rx="90" ry="9" fill="#081728"/>
<g id="pet" stroke="#0b1f37" stroke-width="5" stroke-linecap="round" fill="url(#shell)">
 <path d="M200 75V49"/><circle id="colourLed" cx="200" cy="42" r="9" fill="#55738b"/>
 <rect x="145" y="195" width="48" height="22" rx="10"/><rect x="207" y="195" width="48" height="22" rx="10"/>
 <rect x="135" y="155" width="130" height="46" rx="23" fill="#ffac59"/>
 <rect x="156" y="149" width="88" height="58" rx="21"/>
 <path id="heartLed" fill="#193854" stroke="none" d="M200 196L188 184C182 176 193 170 200 178C207 170 218 176 212 184Z"/>
 <rect x="103" y="95" width="194" height="44" rx="15" fill="#ffa94e"/>
 <rect x="119" y="62" width="162" height="105" rx="41"/>
 <path d="M163 72H227" stroke="#fff" stroke-width="4"/>
 <rect x="133" y="83" width="134" height="73" rx="31" fill="#0b2136" stroke="#567693" stroke-width="3"/>
 <image id="visor" x="144" y="91" width="112" height="56"/>
</g></svg></div>
<canvas id="mirror" class="oled" width="128" height="64" hidden></canvas>
<p id="hwNote" role="status" hidden></p>
<div id="bulbs"></div>
<div class="pair"><article style="background:#153449"><h3>Weather</h3><strong id="temp">—</strong><small id="conditions">Waiting for sync</small><button class="full" onclick="go('More')">Details</button></article>
<article style="background:#1d2d4d"><h3 id="phase">Focus</h3><strong id="miniTime">25:00</strong><small id="timerStatus">Ready</small><button class="full" onclick="go('Focus')">Timer</button></article></div>
<section><h2>On your desk</h2><div class="grid oled" id="pages"></div><div id="homeControls"></div><div id="oledControls" class="oled"></div>
<details id="touchGuide" class="touch"><summary>Touch guide</summary>
<p>Hold for 3 seconds and release to choose a screen. Tap once for next, twice to open or three times for previous. Hold for 1 second to cancel. The menu closes after 15 seconds.</p>
<p>Normal · Tap for a smile, twice for heart eyes, three times for the next screen. Hold 1–2 seconds for sleep or 2–3 seconds for Face. Tap to wake.</p>
<p>Focus · Tap to start, pause or resume. Tap twice to reset. These two gestures take priority on the timer page.</p>
<p>Music · Four taps toggle music gestures. Tap to play or pause, twice for next, three times for previous. Hold 1–2 seconds for volume up or 2–3 for down.</p>
<p>Pairing · Five quick taps show a one-minute code. Tap to dismiss. Keep gaps between taps under 330 ms.</p></details></section>
<section id="noteSection" class="oled"><h2>OLED notes</h2><input class="wide" id="note" maxlength="96" placeholder="You’ve got this!"><div id="emoji"></div><small>Send a single emoji for a large pixel icon.</small><button class="primary full" onclick="send({8:$('note').value,10:0,39:1})">Show on OLED</button></section>
</main>
<main id="Focus" hidden>
<section id="focusHero"><h2 id="timerTitle">Focus time</h2><div id="time">25:00</div><progress id="progress" value="0" max="1"></progress><p id="timerNote"></p>
<div class="pair"><button id="run" class="primary" onclick="timerAction()">Start</button><button onclick="send({20:3})">Reset</button></div></section>
<section><h2>Session length</h2><div class="pair" id="presets"></div><div id="minutes"></div><p>A five-minute break follows each session. <span class="touch">Tap the sensor on the timer page to pause or resume.</span></p></section>
<section><h2>Reminders</h2><input id="reminder" class="wide" maxlength="96" placeholder="Time for a stretch"><div id="interval"></div><div class="pair"><button class="primary" onclick="send({21:$('reminder').value})">Save</button><button onclick="$('reminder').value='';send({21:''})">Clear</button></div></section></main>
<main id="Style" hidden>
<section><h2>Personality</h2><p>Faces change on their own. <span class="touch">Tap once for a smile or twice for heart eyes.</span></p><div id="personality"></div><div id="looks" class="oled"></div></section>
<section id="routines" hidden><h2>Daily rituals</h2>
<p>After five minutes of laptop inactivity, Buddy looks around and naps on Face. Use the laptop again<span class="touch"> or tap Buddy</span> to say hello. After two hours away, you get an extra welcome.</p>
<p><span class="touch">Try three separate single taps in six seconds for a grumpy face. Six rapid taps make Buddy dizzy.</span> With the Android dashboard open, shake your phone to make Buddy dizzy.</p>
<h3>Birthday</h3><p>Buddy remembers the day and month on this device and celebrates with a cake.</p>
<label>Month<select id="birthMonth"></select></label>
<label>Day<input type="number" inputmode="numeric" min="1" max="31" id="birthDay" placeholder="Day"></label>
<button id="saveBirth" class="primary full">Save birthday</button></section>
<section id="displaySection" class="oled"><h2>Display</h2><div id="screen"></div></section>
<section id="lightSection" hidden><h2>Desk lights</h2><div id="lightList"></div><div id="preset"></div></section>
<section id="eyesSection" class="oled"><h2>Custom eyes</h2><p>Pick up to eight pictures or a saved .hex pack. Light pixels glow. Saving replaces the previous pack.</p><input class="wide" type="file" accept="image/*,.hex,text/plain" multiple id="files"><div class="pair"><canvas width="32" height="32" id="preview"></canvas><button id="upload" disabled>Use eyes</button><button disabled id="exportPack">Export</button></div></section>
</main>
<main id="Music" hidden><section style="background:#17304a"><h2 class="clip" id="track">No track</h2><p class="clip" id="artist"></p><progress id="trackProgress"></progress><div class="pair"><button onclick="send({17:3})">Back</button><button class="primary" onclick="send({17:1})">Play / pause</button><button onclick="send({17:2})">Next</button></div><button class="full" onclick="send({17:4})">Volume +</button></section>
<section><h2 class="touch">Touch controls</h2><div id="musicMode" class="oled"></div><p class="touch">Tap once to play or pause, twice to skip and three times to go back. Hold for one second to turn up or two to turn down. Four taps toggle music mode.</p><small id="ble"></small></section></main>
<main id="More" hidden>
<section><h2>Weather</h2><p id="weatherStatus"></p><input id="city" class="wide" placeholder="City or suburb"><button class="primary full" onclick="findCity()">Find city</button><div id="cities"></div><button class="full" onclick="weather()">Refresh now</button><p class="sub">Open-Meteo receives your city search and city coordinates. Android checks every 30 minutes when connected.</p></section>
<section><h2>Connections</h2><p id="links"></p>
<label>Dashboard<input id="browserName" maxlength="20" placeholder="Auto"></label><button class="full" id="nameBrowser">Save dashboard name</button>
<label>Bluetooth<input id="bleName" maxlength="20" placeholder="Device name"></label><button class="full" onclick="send({bleName:$('bleName').value})">Name connected BLE device</button>
<button id="settings" class="full primary" hidden>Phone &amp; pairing settings</button></section>
<section><h2>Firmware update</h2><p id="fw">Checking Desk Buddy…</p>
<div id="ota" hidden><p>Choose your signed .dbota file on a trusted Wi-Fi network. Keep Desk Buddy powered and this screen open until it restarts.</p>
<input id="packageFile" class="wide" type="file" accept=".dbota"><button class="primary full" id="install" disabled>Install &amp; restart</button><p id="result" role="status"></p></div></section></main>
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
function go(tab){for(let k in paths){$(k).hidden=k!==tab;$('nav'+k).classList.toggle('on',tab===k)}current=tab;scrollTo(0,0);if(tab==='Music')send({9:6,10:0,39:1})}
go(current);
window.finishRequest=(id,result)=>{let entry=pending.get(id);if(entry){pending.delete(id);entry(result)}};
async function api(path,body){
 let data=body==null?null:typeof body==='string'?body:new URLSearchParams(body).toString();
 if(native){
   let result=await new Promise(resolve=>{let id=++serial;pending.set(id,resolve);native.call(id,path,data);setTimeout(()=>finishRequest(id,null),path==='/update'?180000:12000)});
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
const pageOrder=[0,1,6,2,3,4,5,7];
pageOrder.forEach(i=>{
 let b=button('pages',pages[i],()=>send({9:i,10:0,39:1}));
 let icon=document.createElement('span');icon.textContent=['🤖','🕒','📝','📶','🌤️','🎯','🎵','🔔'][i];b.prepend(icon)
});
for(let icon of ['😎','😄','🤖','🔥','⚡','🎯','❤️','⭐','🎵','☕','🌙','🚀']){
 button('emoji',icon,()=>{let el=$('note');if(new TextEncoder().encode(el.value+icon).length<=96)el.value+=icon;else toast('Note is full')})
}
control('homeControls',10,'Sleep',1);control('oledControls',39,'OLED power',1);
control('personality','idle','Idle seconds',900,15,'number');
control('looks',5,'Animate',1);control('looks',13,'Motion speed',10,1);
control('looks',11,'Eye style',['Soft','Round','Square','Narrow','Custom']);
control('looks',14,'Motion pack',20);
['Disabled','January','February','March','April','May','June','July','August','September','October','November','December'].forEach((m,i)=>$('birthMonth').add(new Option(m,i)));
$('saveBirth').onclick=async()=>{
 const m=Number($('birthMonth').value),d=Number($('birthDay').value);
 if(m&&(!Number.isInteger(d)||d<1||d>new Date(2000,m,0).getDate()))return toast('Check the day for that month');
 if(await send({birthday:m?100*m+d:0}))toast(m?'Birthday saved on Buddy':'Birthday cleared')
};
control('screen','hour12','Clock format',['24 hour','12 hour']);
control('screen',4,'Brightness',255,1);control('screen',12,'Theme',['Classic','Frame','Dots','Underline','Bubbles','Stars','Plus','Bot','Brackets','Waves']);
control('screen',6,'Rotation',['0°','90°','180°','270°']);control('screen',7,'Invert',1);
control('preset',38,'Preset',['Individual','Heart','Colour','Both','Off']);
control('minutes',19,'Minutes',120,5,'number');control('interval',22,'Interval (min)',1440,1,'number');
control('musicMode',16,'Show Music on OLED',1);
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
let initial=true,lightBits=0,lastPixels='',mirrorBusy=false;
// Firmware up to 0.7 cannot describe itself. Its hardware was fixed.
const legacyCaps={display:{state:'available'},touch:{configured:true},lighting:{channels:[
 {id:'heart',name:'Heart',role:'heart'},{id:'colour',name:'Colour',role:'ambient'}]}};
let caps=null,capsKey=null,channels=[],lightKey='',allLights=null;
// Bit n is channel n. Firmware up to 0.7 reports its two lights separately.
function showLights(preset,colour,heart,mask){
 lightBits=mask??(preset?(preset&3):(+heart+2*colour));
 channels.forEach((c,i)=>{let on=!!(lightBits>>i&1);c.button.setAttribute('aria-pressed',on);controls['light.'+c.id]?.(on)});
 if(allLights)allLights.textContent=lightBits?'All off':'All on'
}
function setLights(on){send(info.api?{lights:on?1:0,10:0}:{38:on?3:4,10:0})}
function flipLight(i){
 let bits=lightBits^1<<i;
 send(info.api?{['light.'+channels[i].id]:bits>>i&1,10:0}:{38:bits||4,10:0})
}
function buildLights(list){
 let key=JSON.stringify([!!info.api,list.map(c=>[c.id,c.name,c.role])]);if(key===lightKey)return;lightKey=key;
 for(let c of channels)delete controls['light.'+c.id];
 $('bulbs').textContent=$('lightList').textContent='';allLights=null;
 channels=list.map((c,i)=>{
  let icon={heart:'♥',ambient:'✦'}[c.role]||'●';
  if(info.api)control('lightList','light.'+c.id,c.name,1);
  return {id:c.id,role:c.role,button:button('bulbs',icon+' '+c.name.replace(/ LED$/,''),()=>flipLight(i))}
 });
 if(list.length>1)allLights=button('bulbs','All on',()=>setLights(!lightBits));
 let has=role=>list.some(c=>c.role===role);
 $('bulbs').hidden=$('lightSection').hidden=!list.length;
 $('preset').hidden=!(has('heart')&&has('ambient'));
 $('heartLed').toggleAttribute('hidden',!has('heart'));$('colourLed').toggleAttribute('hidden',!has('ambient'))
}
function adapt(){
 let oled=caps?caps.display.state:'disabled',there=oled!=='disabled';
 document.body.classList.toggle('no-oled',!there);
 document.body.classList.toggle('no-touch',!caps||!caps.touch.configured);
 $('sky').tabIndex=there?0:-1;$('sky').setAttribute('role',there?'button':'group');
 let note=!caps?'Buddy didn’t report its hardware. Retrying…':!there?'This Buddy has no display.':oled!=='available'?'The OLED isn’t responding. Everything else keeps working.':'';
 $('hwNote').hidden=!note;if($('hwNote').textContent!==note)$('hwNote').textContent=note;
 buildLights(caps?caps.lighting.channels:[])
}
async function loadCaps(){
 let key=info.api?info.api+':'+info.hw:'legacy';
 // Style has no live feed, so read the switch positions with every refresh.
 if(key===capsKey&&!(info.api&&current==='Style'))return;
 try{
  let next=info.api?JSON.parse(await api('/api/v1/capabilities')).capabilities:legacyCaps;
  if(!next.display||!next.touch||!next.lighting.channels)throw Error();
  caps=next;capsKey=key
 }catch{if(key!==capsKey)caps=capsKey=null}
 adapt();
 if(caps&&info.api)showLights(0,0,0,caps.lighting.channels.reduce((m,c,i)=>m|!!c.enabled<<i,0))
}
$('sky').onclick=()=>{if($('sky').tabIndex<0)return;let m=$('mirror');m.hidden=!m.hidden;$('sky').setAttribute('aria-expanded',!m.hidden)};
$('sky').onkeydown=e=>{if(e.key==='Enter'||e.key===' '){e.preventDefault();$('sky').click()}};
function paint(raw,rot,invert){
 let key=rot+':'+invert+':'+raw;if(lastPixels===key)return;
 let bytes=atob(raw),canvas=$('mirror'),ctx=canvas.getContext('2d');
 let w=canvas.width=rot%2?64:128,h=canvas.height=rot%2?128:64;
 let pixels=ctx.createImageData(w,h);
 for(let y=0;y<h;y++)for(let x=0;x<w;x++){
   let a=[x,127-y,127-x,y][rot],b=[y,x,63-y,63-x][rot];
   let on=bytes.length&&(((bytes.charCodeAt(a+128*(b>>3))>>(b&7))&1)^invert);
   if(on)pixels.data.set([117,255,223,255],4*(y*w+x))
 }
 ctx.putImageData(pixels,0,0);$('visor').setAttribute('href',canvas.toDataURL());lastPixels=key
}
function highlight(page){
 Array.from($('pages').children).forEach((el,i)=>el.classList.toggle('on',page===pageOrder[i]))
}
let frameId=null,mirrorPixels='',inView=true;
if('IntersectionObserver' in window){
 const visible=new Set();
 const observer=new IntersectionObserver(entries=>{
   for(let e of entries)if(e.isIntersecting)visible.add(e.target);else visible.delete(e.target);
   inView=visible.size>0
 });
 for(let id of ['sky','mirror','bulbs','pages'])observer.observe($(id))
}
async function stream(){
 if(current!=='Home'||!inView||document.hidden||installing||busy||mirrorBusy||!s.length||!info.mirror)return;
 mirrorBusy=true;let rev=version;
 try{
  let url=info.mirror>=2&&frameId!=null?'/live?since='+frameId:'/live';
  let [shown,rot,invert,heart,colour,locked,page,face,preset,c,h,raw,id,reaction,lit,on]=JSON.parse(await api(url));
  if(rev!==version||installing)return;
  if(raw===null)raw=mirrorPixels;
  else mirrorPixels=raw;
  frameId=raw?id:null;
  paint(raw,rot,invert);highlight(page);showLights(preset,c,h,on);
  let glow=(role,old)=>lit==null?!!old:channels.some((x,i)=>x.role===role&&lit>>i&1);
  $('heartLed').classList.toggle('lit',glow('heart',heart));$('colourLed').classList.toggle('lit',glow('ambient',colour));
  let oled=caps?.display.state;
  $('mood').textContent=locked?(oled==='available'?'Pair on the OLED':'Pairing code is on USB'):!raw&&oled==='available'?'OLED off':shown<0?'Device notice':reaction||(shown===0?names[face]+' · Face':pages[shown]+' · Live');
 }catch{frameId=null;mirrorPixels='';paint('',0,0);$('mood').textContent='Display reconnecting…'}finally{mirrorBusy=false}
}
setInterval(stream,220);
function draw(){
 for(let [p,fn] of Object.entries(controls))if(!p.startsWith('light.'))fn(p==='idle'?info.seconds:p==='hour12'?info.hour12||0:s[p]);
 $('version').textContent='FW '+(info.firmware||'—');
 updateClock();
 highlight(s[9]);if(!info.api)showLights(s[38],s[1],s[2]);
 $('greet').textContent=s[10]?'Sleep mode':s[29]===1?'Let’s focus':s[33]===1?'Now playing':'Hey, buddy';
 if(!info.mirror)$('mood').textContent='Update firmware to mirror';
 $('temp').textContent=info.temp?info.temp+'°C':'—';
 $('conditions').textContent=info.sky||'Waiting for sync';
 $('weatherStatus').textContent=(info.city.split('|')[0]||'Choose a city')+' · '+(info.temp?info.temp+'°C '+info.sky+' · '+(info.observed?new Date(info.observed*1000).toLocaleString():'Last reading'):'No reading yet');
 $('track').textContent=info.song||'No track';$('artist').textContent=info.artist||'Start Windows Media or allow Android notification access';
 $('trackProgress').value=s[36]?s[35]/s[36]:0;
 $('ble').textContent=s[18]?'Bluetooth connected':'Pair with Desk Buddy in Bluetooth settings';
 $('links').textContent=(caps?.cloud?.compiled===false?'':info.cloud?'Blynk online · ':'Blynk offline · ')+$('ble').textContent+(info.percent>=0?' · Battery '+info.percent+'% ('+(info.millivolts/1000).toFixed(2)+' V)':'');
 $('fw').textContent='Desk Buddy '+(info.firmware||'')+(info.ota?' · Signed Wi-Fi updates':' · USB setup required');
 $('ota').hidden=!info.ota;
 if($('routines').hidden&&info.birthday!=null){
   $('birthMonth').value=Math.floor(info.birthday/100);$('birthDay').value=info.birthday%100||'';
   $('routines').hidden=false
 }
 if(initial){$('note').value=info.note;$('reminder').value=info.reminder;initial=false}
 displayTime()
}
async function refresh(){
 if(busy||installing||document.hidden)return;busy=true;let id=version;
 try{let state=JSON.parse(await api('/state')), details=JSON.parse(await api('/personality'));
 if(id!==version)return;s=state;info=details;lastSync=Date.now();left=s[28];await loadCaps();draw();
 $('dot').className='ok';$('dot').textContent='Connected'
 }catch(e){$('dot').className='';$('dot').textContent='Reconnecting…'}finally{busy=false}
}
async function send(data){
 if(installing)return false;
 if([8,21].some(k=>data[k]!=null&&new TextEncoder().encode(data[k]).length>96)){toast('Shorten your message to 96 bytes');return false}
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
function updateClock(){
 let hr=(new Date(Date.now()+19800000)).getUTCHours();
 $('sky').dataset.day=hr<5||hr>=20?'night':hr<12?'morning':hr<17?'afternoon':'evening';
 $('now').textContent=new Date().toLocaleTimeString('en-US',{timeZone:'Asia/Kolkata',hour12:!!info.hour12,hour:'2-digit',minute:'2-digit',second:'2-digit',hourCycle:info.hour12?'h12':'h23'})
}
setInterval(updateClock,1000);
let installing=false;
$('packageFile').onchange=()=>{$('install').disabled=!$('packageFile').files.length};
$('install').onclick=async()=>{
 let file=$('packageFile').files[0],msg=$('result');
 if(!file||file.size<1140||file.size>1966196||await file.slice(0,4).text()!=='DB04'){msg.textContent='Select a signed Desk Buddy package.';return}
 if(s[29]){msg.textContent='Finish or reset your focus session first.';return}
 installing=true;$('install').disabled=true;msg.textContent='Uploading and checking signature…';
 try{
   if(native){
     let data=await new Promise((resolve,reject)=>{let r=new FileReader();r.onload=()=>resolve(r.result.split(',')[1]);r.onerror=reject;r.readAsDataURL(file)});
     await api('/update',data)
   }else{
     let body=new FormData();body.append('firmware',file,'DeskBuddy.dbota');
     let response=await fetch('/update',{method:'POST',headers:{'X-Buddy':'1'},body});
     if(!response.ok)throw Error()
   }
   msg.textContent='Verified. Restarting Desk Buddy…';
   setTimeout(()=>{if(!native)location.reload();else{installing=false;capsKey=null;refresh();msg.textContent='Check the firmware version above.';$('install').disabled=false}},15000)
 }catch{
   msg.textContent='Update unconfirmed. Check firmware version, Wi-Fi, signature and timer before retrying.';
   installing=false;$('install').disabled=false
 }
};
const hello=()=>api('/hello',{name:$('browserName').value}).catch(()=>{});
try{$('browserName').value=localStorage.getItem('buddyName')||(native?native.nickname():'')}catch{}
$('nameBrowser').onclick=()=>{try{localStorage.setItem('buddyName',$('browserName').value)}catch{}hello();toast('Name saved')};
if(native){$('settings').hidden=false;$('settings').onclick=()=>native.settings()}
hello();refresh().then(()=>{if(!native&&info.city&&Date.now()/1000-info.observed>1800)weather()});
setInterval(()=>{if(!document.activeElement.matches('input,select')||document.activeElement.type!=='range')refresh()},5000);
document.addEventListener('visibilitychange',()=>{if(!document.hidden)refresh()});
</script></body></html>)HTML";
