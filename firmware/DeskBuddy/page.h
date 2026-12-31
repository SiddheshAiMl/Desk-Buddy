const char pageHtml[] PROGMEM=R"HTML(<!doctype html>
<meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1">
<title>Desk Buddy</title>
<style>
*{box-sizing:border-box}body{margin:auto;padding:25px 18px 70px;max-width:900px;background:#111517;color:#f4f5ef;font:16px system-ui}
header,label{display:flex;align-items:center;justify-content:space-between;gap:8px}h1{font-size:26px;letter-spacing:-1px}h2{font-size:18px;margin:0 0 15px;color:#c1f79c}
main{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(320px,100%),1fr));gap:15px}section{padding:22px;background:#202629;border-radius:18px}
label{padding:9px 0;border-top:1px solid #343e40}select,input,button{font:inherit;border:0;border-radius:8px;background:#353f42;color:white;padding:8px;max-width:56%;min-width:0;accent-color:#bcf497}
input[type=checkbox]{width:21px;height:21px}button{background:#c1f79c;color:#16270d;cursor:pointer;margin:5px 3px 5px 0}
small,output,p{color:#b6c5c7;font-size:14px}canvas{image-rendering:pixelated;width:96px;background:black;display:block;margin:10px 0}b{color:#c1f79c}
</style>
<header><h1><b>◕ ◕</b> Desk Buddy</h1><output id=statusText>Connecting…</output></header>
<main><section id=face><h2>Personality</h2></section><section id=display><h2>Display</h2></section>
<section id=light><h2>Lighting & music</h2></section><section id=focusBox><h2>Focus & reminders</h2></section>
<section><h2>Connection names</h2>
<label>This browser<input id=browserName maxlength=20 placeholder="Auto-detect"></label>
<button id=nameBrowser>Save browser name</button>
<label>Paired device<input id=bleName maxlength=20 placeholder="Phone name"></label>
<button id=nameBle>Label BLE device</button>
<p>Connect your phone over Bluetooth before naming it. Leave a name blank to restore automatic detection.</p></section>
<section><h2>Custom eyes</h2><p>Choose up to eight images in animation order. White pixels light up. A saved pack replaces the previous one.</p>
<input type=file id=files multiple accept="image/*,.hex"><canvas width=32 height=32 id=preview></canvas><button id=save disabled>Use frames</button> <a id=download style="color:#c1f79c">Download pack</a></section></main>
<script>
const $=id=>document.getElementById(id);
async function post(data,path='/set'){
 const r=await fetch(path,{method:'POST',headers:{'X-Buddy':'1'},body:data});
 $('statusText').textContent=r.ok?'Saved':'Failed';
 if(!r.ok)throw Error(r.status);
}
const set=(p,x)=>post(new URLSearchParams({[p]:x}));
async function init(){
 const hello=()=>post(new URLSearchParams({name:$('browserName').value}),'/hello');
 try{$('browserName').value=localStorage.getItem('buddyName')||''}catch{}
 $('nameBrowser').onclick=()=>{try{localStorage.setItem('buddyName',$('browserName').value)}catch{}hello()};
 $('nameBle').onclick=async()=>{try{await set('bleName',$('bleName').value)}catch{alert('Connect the Bluetooth device first.')}};
 await hello();
 let state=await (await fetch('/state')).json();
 function add(box,p,title,options,low=0){
 let row=document.createElement('label');row.textContent=title;
 let el=document.createElement(Array.isArray(options)?'select':'input');
 if(Array.isArray(options))options.forEach((s,i)=>el.add(new Option(s,i)));
 else if(options===1){el.type='checkbox';el.checked=!!state[p]}
 else if(options){el.type='number';el.min=low;el.max=options}
 else{el.placeholder='Type and press Enter';el.maxLength=96}
 if(options)el.value=state[p];
 el.onchange=async()=>{if(!el.reportValidity())return;
 await set(p,options===1?+el.checked:el.value);if(p===16)document.getElementById('v9').value=el.checked?6:0;if(p===1||p===2)document.getElementById('v38').value=0};
 el.id='v'+p;row.append(el);$(box).append(row)
 }
 add('face',0,'Automatic',1);add('face',15,'Idle expressions',1);
 let personality=await (await fetch('/personality')).json();
 state.idle=personality.seconds;
 add('face','idle','Idle seconds',900,15);
 let hint=document.createElement('p');
 hint.textContent='Automatic mode resumes after the idle delay. Turn it off to hold a face. Tap for happy, double tap for love.';
 $('face').append(hint);
 let live=document.createElement('p');$('face').append(live);
 add('face',3,'Expression','Calm Happy Sad Wink Angry Sleep Dizzy Love Curious Serious Tired Surprise Tiny Puzzled Rings Plus Left Right Up Down Worried Glasses Tears Robot'.split(' '));
 function showMood(info){
   live.textContent='Current face · '+$('v3').options[info.face].text+
    (info.percent>=0?' · '+info.percent+'% · '+(info.millivolts/1000).toFixed(2)+' V':'');
 }
 showMood(personality);
 setInterval(async()=>{if(!document.hidden)try{showMood(await (await fetch('/personality')).json())}catch{}},5000);
 add('face',11,'Eyes',['Rounded','Circle','Square','Narrow','Custom']);
 add('face',5,'Animate',1);add('face',13,'Speed',10,1);add('face',14,'Motion pack',20);
 add('display',9,'Page',['Face','Clock','Message','Status','Weather','Timer','Music','Alert']);
 add('display',8,'Message');add('display',4,'Brightness',255,1);add('display',6,'Rotation',['0°','90°','180°','270°']);
 add('display',12,'Theme',9);add('display',7,'Invert',1);add('display',10,'Sleep',1);add('display',39,'OLED on',1);
 add('light',1,'Multicolour LED',1);add('light',2,'Heart',1);add('light',38,'Preset',['Individual','Heart','Multicolour','Both','Off']);
 add('light',16,'Music gestures',1);
 const buttons=(box,p,titles)=>titles.forEach((s,i)=>{let b=document.createElement('button');b.textContent=s;b.onclick=()=>set(p,i+1);$(box).append(b)});
 buttons('light',17,['Play / pause','Next','Previous','Vol +']);
 add('focusBox',19,'Minutes',120,5);buttons('focusBox',20,['Start / resume','Pause','Reset']);
 add('focusBox',21,'Reminder');add('focusBox',22,'Interval (min)',1440,1);
 $('statusText').textContent=state[18]?'Phone connected':'Local control'
}
init().catch(()=>$('statusText').textContent='Connection failed');
let hex='';
$('files').onchange=async e=>{
 hex='';$('save').disabled=true;
 if(e.target.files.length===1&&e.target.files[0].name.endsWith('.hex')){
   let raw=(await e.target.files[0].text()).trim();
   if(!/^(?:[0-9a-f]{256}){1,8}$/i.test(raw)){alert('Invalid frame pack');return}
   hex=raw;$('save').disabled=false;return
 }
 let ctx=$('preview').getContext('2d');
 for(let file of Array.from(e.target.files).slice(0,8)){
 let img=await createImageBitmap(file);ctx.fillStyle='black';ctx.fillRect(0,0,32,32);ctx.drawImage(img,0,0,32,32);img.close();
 let data=ctx.getImageData(0,0,32,32).data;
 for(let i=0;i<4096;i+=32){let byte=0;for(let j=i;j<i+32;j+=4)byte=2*byte+Number(data[j]+data[j+1]+data[j+2]>382);hex+=byte.toString(16).padStart(2,'0')}
 }
 $('download').href='data:text/plain,'+hex;$('download').download='eyes.hex';$('save').disabled=!hex
};
$('save').onclick=()=>post(hex,'/frames');
</script>)HTML";
