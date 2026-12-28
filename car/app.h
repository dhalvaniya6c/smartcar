const char APP[] PROGMEM = R"rawliteral(<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<title>Car controller</title>
<meta name="claude:search" content="Dark landscape touch controller for a small WiFi RC car. It has a round steering wheel, brake and accelerator pedals, horn, lights, reverse, speed levels and a live camera background.">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover,user-scalable=no">
<style>
:root{--u:min(1vmin,.56vmax);color-scheme:dark;--bg:#0c1220;--key:#1b2436;--rim:#34425e;--ink:#aebbd4;--on:#35d6e8;--amber:#ffb020;--red:#ff3b4e;box-sizing:border-box;padding:env(safe-area-inset-top,0px) 0 env(safe-area-inset-bottom,0px)}
*{box-sizing:border-box;margin:0;padding:0;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
html,body{height:100%;overflow:hidden;background:var(--bg);color:var(--ink);font:600 calc(var(--u)*3.6) system-ui,sans-serif;touch-action:none}
#app{position:relative;height:100%;display:grid;grid-template:auto 1fr/1fr 1fr;gap:calc(var(--u)*2);padding:calc(var(--u)*2.5) max(calc(var(--u)*2.5),env(safe-area-inset-right)) calc(var(--u)*2.5) max(calc(var(--u)*2.5),env(safe-area-inset-left))}
#cam{position:absolute;inset:0;width:100%;height:100%;object-fit:cover;display:none}
#app>div{position:relative;min-height:0}
svg{width:56%;height:56%;fill:none;stroke:currentColor;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
button{width:calc(var(--u)*13);height:calc(var(--u)*13);border-radius:50%;border:calc(var(--u)*.6) solid var(--rim);background:radial-gradient(circle at 35% 30%,#2b3854,var(--key) 70%);color:var(--ink);display:grid;place-items:center;box-shadow:0 calc(var(--u)*1) 0 #060a12;cursor:pointer;font:inherit}
@media(hover:hover){button:hover{color:var(--on);border-color:var(--on)}}
button:active,button.on{color:var(--on);border-color:var(--on);box-shadow:0 calc(var(--u)*.3) 0 #060a12,0 0 calc(var(--u)*3) #35d6e888;transform:translateY(calc(var(--u)*.6))}
button:focus-visible{outline:2px solid #fff}
#top{grid-column:1/3;display:flex;justify-content:space-between;align-items:center}
.row{display:flex;gap:calc(var(--u)*2.5);align-items:center}
.stat{display:flex;align-items:center;gap:calc(var(--u)*1)}.stat svg{width:calc(var(--u)*6);height:calc(var(--u)*6)}
.tail{width:calc(var(--u)*9);height:calc(var(--u)*3.5);border-radius:calc(var(--u)*2);background:#4a1620}
.braking .tail{background:var(--red);box-shadow:0 0 calc(var(--u)*4) var(--red)}
#left,#right{display:flex;align-items:center;justify-content:center;gap:calc(var(--u)*4)}
#wheel{width:min(100%,calc(var(--u)*74));aspect-ratio:1;touch-action:none;cursor:grab}
#wheel svg{width:100%;height:100%;stroke:none}
#mid{display:flex;flex-wrap:wrap;gap:calc(var(--u)*3);justify-content:center;align-content:center}
#horn{width:calc(var(--u)*19);height:calc(var(--u)*19)}
.pedal{width:calc(var(--u)*14);height:calc(var(--u)*42);border-radius:calc(var(--u)*3);background:repeating-linear-gradient(#55637f 0 calc(var(--u)*1.2),#222c41 calc(var(--u)*1.2) calc(var(--u)*4));border-width:calc(var(--u)*1)}
.pedal svg{width:calc(var(--u)*9);height:calc(var(--u)*9);background:var(--key);border-radius:50%;padding:calc(var(--u)*1.5)}
#brake{height:calc(var(--u)*32);width:calc(var(--u)*18);align-self:flex-end;margin-bottom:calc(var(--u)*5)}
#brake.on{color:var(--red);border-color:var(--red);box-shadow:0 0 calc(var(--u)*3) #ff3b4e88}
#haz.on,.blink{color:var(--amber);border-color:var(--amber);animation:b .5s steps(1) infinite}
@keyframes b{50%{opacity:.35}}
.locked #wheel,.locked .pedal,.locked #rev,.locked #gear{opacity:.3;pointer-events:none}
#rot{display:none;position:fixed;inset:0;background:var(--bg);place-items:center;flex-direction:column;gap:calc(var(--u)*3);z-index:20;text-align:center;padding:calc(var(--u)*4)}
#rot svg{width:calc(var(--u)*30);height:calc(var(--u)*30);color:var(--on)}
@media(orientation:portrait){#app{position:fixed;left:100vw;top:0;width:100vh;height:100vw;transform-origin:0 0;transform:rotate(90deg)}#rot{display:flex}}

svg{stroke-width:1.7}
body{background:radial-gradient(ellipse at 50% 120%,#1d3358,#0c1220 60%,#070b14)}
#top{background:linear-gradient(#ffffff12,#ffffff03);border:1px solid #ffffff14;border-radius:calc(var(--u)*9);padding:calc(var(--u)*1.5) calc(var(--u)*3)}
button{background:linear-gradient(160deg,#35466a,#182133 55%,#111827);border-color:#3b4b6d;box-shadow:inset 0 calc(var(--u)*.4) calc(var(--u)*.6) #ffffff30,0 calc(var(--u)*1.2) calc(var(--u)*2.5) #000a;transition:transform .08s,box-shadow .15s,color .15s}
#horn{color:#ffc247}#haz{color:#ff8a3d}#low,#dip{color:#72a7ff}
#low.on,#dip.on{color:#fff;background:linear-gradient(#3b82f6,#1d4ed8);box-shadow:0 0 calc(var(--u)*5) #3b82f6}
#mid{background:#0008;border-radius:calc(var(--u)*8);border:1px solid #ffffff12;margin:calc(var(--u)*4) 0}
.pedal{background:repeating-linear-gradient(#aab6cf 0 calc(var(--u)*.8),#4a5672 calc(var(--u)*1.2),#1a2234 calc(var(--u)*3.5) calc(var(--u)*4.5));border:calc(var(--u)*1) solid #66779c}
#wheel{filter:drop-shadow(0 calc(var(--u)*2) calc(var(--u)*2) #000c)}
#right{flex-direction:column;justify-content:flex-end;gap:calc(var(--u)*3)}
#mid{display:grid;grid-template-columns:repeat(3,auto);gap:calc(var(--u)*2.5);margin:0;padding:calc(var(--u)*1.5) calc(var(--u)*3);border-radius:calc(var(--u)*6)}
#mid button,#mid #horn{width:calc(var(--u)*11);height:calc(var(--u)*11)}
#pedals{gap:calc(var(--u)*7);align-items:flex-end}
.pedal#acc{height:calc(var(--u)*40)}
#brake{margin-bottom:0}
</style></head><body>
<div id="app">
<canvas id="road" style="display:none;position:absolute;inset:0;width:100%;height:100%"></canvas><img id="cam" alt="">
<div id="top">
 <div class="row">
  <button id="who" aria-label="Who is in control"></button>
  <span class="stat" id="sig" aria-label="Signal"><svg viewBox="0 0 24 24"><path d="M2 9a15 15 0 0 1 20 0M5.500 13a10 10 0 0 1 13 0M9 17a5 5 0 0 1 6 0M12 20.500v0"/></svg><b>--</b></span>
  <span class="stat" aria-label="Battery"><svg viewBox="0 0 24 24"><path d="M2 8h17v8H2zM22 11v2M5 11v2M8.500 11v2M12 11v2"/></svg><b id="bat">--</b></span>
 </div>
 <div class="row"><i class="tail"></i><svg id="car" role="img" aria-label="Car" viewBox="0 0 56 26" style="width:calc(var(--u)*19);height:calc(var(--u)*9.5);color:var(--on);filter:drop-shadow(0 0 calc(var(--u)*1.2) currentColor)"><path d="M4 17.5v-3.8c0-1.5 1.1-2.4 2.8-2.8l6.2-1.4 5.2-5.2c.9-.9 2-1.3 3.4-1.3h10.8c1.5 0 2.7.5 3.6 1.5l5.8 5.7 6.8 1.3c1.6.3 2.6 1.3 2.6 2.8v3.2c0 1-.7 1.6-1.7 1.6H5.7c-1 0-1.7-.6-1.7-1.6z" fill="currentColor" fill-opacity=".24"/><path d="M19.5 10.2l3.4-4h5.1v4zM30.5 6.2h2.2l4.8 4h-7z"/><circle cx="15" cy="18.5" r="4.6" fill="#0c1220" stroke-width="2"/><circle cx="15" cy="18.5" r="1.6" fill="currentColor"/><circle cx="42" cy="18.5" r="4.6" fill="#0c1220" stroke-width="2"/><circle cx="42" cy="18.5" r="1.6" fill="currentColor"/><path d="M51 12.2h2.2v2.4H51z" fill="#72a7ff" stroke="none"/><path d="M4.8 12.2H7v2.4H4.8z" fill="var(--red)" stroke="none"/></svg><i class="tail"></i></div>
 <div class="row">
  <button id="camb" aria-label="Camera"><svg viewBox="0 0 24 24"><path d="M5 6h8a3 3 0 0 1 3 3v6a3 3 0 0 1-3 3H5a3 3 0 0 1-3-3V9a3 3 0 0 1 3-3z" fill="currentColor" fill-opacity=".25" stroke="none"/><path d="M5 6h8a3 3 0 0 1 3 3v6a3 3 0 0 1-3 3H5a3 3 0 0 1-3-3V9a3 3 0 0 1 3-3zM16 10.5l4.2-2.6c.8-.4 1.8.1 1.8 1v6.200c0 .9-1 1.4-1.800 1L16 13.500"/></svg></button>
  <button id="flash" aria-label="Camera light"><svg viewBox="0 0 24 24"><path d="M7 2.5h10a1 1 0 0 1 1 1V6c0 1.5-2.5 2.800-2.500 4.5v9a2 2 0 0 1-2 2h-3a2 2 0 0 1-2-2v-9C8.500 8.800 6 7.500 6 6V3.5a1 1 0 0 1 1-1z" fill="currentColor" fill-opacity=".25" stroke="none"/><path d="M7 2.5h10a1 1 0 0 1 1 1V6c0 1.5-2.5 2.800-2.500 4.5v9a2 2 0 0 1-2 2h-3a2 2 0 0 1-2-2v-9C8.500 8.800 6 7.500 6 6V3.5a1 1 0 0 1 1-1zM6 6h12M12 11.500v3"/></svg></button>
  <button id="full" aria-label="Full screen"><svg viewBox="0 0 24 24"><path d="M3.5 8.500v-2a3 3 0 0 1 3-3h2M15.500 3.500h2a3 3 0 0 1 3 3v2M20.500 15.500v2a3 3 0 0 1-3 3h-2M8.500 20.500h-2a3 3 0 0 1-3-3v-2"/></svg></button>
 </div>
</div>
<div id="left"><div id="wheel" role="slider" aria-label="Steering"><svg viewBox="0 0 200 200">
 <defs><linearGradient id="m" x1="0" y1="0" x2="0" y2="1"><stop stop-color="#c5d0e6"/><stop offset="1" stop-color="#2b354d"/></linearGradient></defs><circle cx="100" cy="100" r="84" fill="none" stroke="#1c2231" stroke-width="26"/><circle cx="100" cy="100" r="84" fill="none" stroke="#7b8bad" stroke-width="1.5" stroke-dasharray="2 5"/>
 <circle cx="100" cy="100" r="96" fill="none" stroke="#5a6b8c" stroke-width="3"/>
 <path d="M22 92Q100 70 178 92L176 112Q130 112 118 132L112 178H88L82 132Q70 112 24 112Z" fill="url(#m)"/>
 <rect x="95" y="6" width="10" height="21" rx="3" fill="#35d6e8"/>
 <circle cx="100" cy="103" r="24" fill="#1b2436" stroke="#5a6b8c" stroke-width="3"/></svg></div></div>
<div id="right">
<div id="mid">
 <button id="low" aria-label="Headlight"><svg viewBox="0 0 24 24"><path d="M13 5c-3 0-4 3-4 7s1 7 4 7c5 0 8.500-3 8.500-7S18 5 13 5z" fill="currentColor" fill-opacity=".25" stroke="none"/><path d="M13 5c-3 0-4 3-4 7s1 7 4 7c5 0 8.500-3 8.500-7S18 5 13 5zM6 8l-4 1.500M6 12l-4 1.500M6 16l-4 1.500"/></svg></button>
 <button id="horn" aria-label="Horn"><svg viewBox="0 0 24 24"><path d="M4 9.500h3.500L17 4.800c.9-.4 1.500.1 1.500 1v12.400c0 .9-.6 1.4-1.500 1L7.500 14.500H4a1.500 1.500 0 0 1-1.500-1.500v-2A1.500 1.500 0 0 1 4 9.500z" fill="currentColor" fill-opacity=".25" stroke="none"/><path d="M4 9.500h3.500L17 4.800c.9-.4 1.500.1 1.500 1v12.400c0 .9-.6 1.4-1.500 1L7.500 14.500H4a1.500 1.500 0 0 1-1.500-1.500v-2A1.500 1.500 0 0 1 4 9.500zM7 15l1 4.500a1.500 1.500 0 0 0 3-.5l-.6-3M21 9.500q1.500 2.500 0 5"/></svg></button>
 <button id="dip" aria-label="Dipper, hold for high beam"><svg viewBox="0 0 24 24"><path d="M11 5c3 0 4 3 4 7s-1 7-4 7c-5 0-8.500-3-8.500-7S6 5 11 5z" fill="currentColor" fill-opacity=".25" stroke="none"/><path d="M11 5c3 0 4 3 4 7s-1 7-4 7c-5 0-8.500-3-8.500-7S6 5 11 5zM18 8h4M18 12h4M18 16h4"/></svg></button>
 <button id="rev" aria-label="Reverse">R</button>
 <button id="haz" aria-label="Hazard"><svg viewBox="0 0 24 24"><path d="M10.300 4.200a2 2 0 0 1 3.400 0l8 13.800a2 2 0 0 1-1.700 3H4a2 2 0 0 1-1.700-3z" fill="currentColor" fill-opacity=".25" stroke="none"/><path d="M10.300 4.200a2 2 0 0 1 3.400 0l8 13.800a2 2 0 0 1-1.700 3H4a2 2 0 0 1-1.700-3zM12 9.500l-4 7h8z"/></svg></button>
 <button id="gear" aria-label="Speed level">1</button>
</div>
<div class="row" id="pedals">
 <button id="brake" class="pedal" aria-label="Brake"><svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="6"/><path d="M4 5q-5 7 0 14M20 5q5 7 0 14M12 9v4M12 15v0"/></svg></button>
 <button id="acc" class="pedal" aria-label="Accelerate"><svg viewBox="0 0 24 24"><path d="M5 12l7-7 7 7M5 19l7-7 7 7"/></svg></button>
</div>
</div>
</div>
<div id="rot"><svg viewBox="0 0 24 24"><path d="M8 3h8v18H8zM3 8a9 9 0 0 1 3-4M21 16a9 9 0 0 1-3 4"/></svg></div>
<script>
const $=id=>document.getElementById(id),app=$('app'),onCar=location.hostname==='192.168.4.1';
const s={t:0,b:0,s:0,g:1,rev:0,low:0,dip:0,haz:0,horn:0,cl:0};
let nrf=false,ws,cam=false,actx,osc;
const icons={app:'<svg viewBox="0 0 24 24"><path d="M7 2h10v20H7zM11 18h2"/></svg>',nrf:'<svg viewBox="0 0 24 24"><path d="M12 11v10M8 21h8M8 7a5 5 0 0 0 0 8M16 7a5 5 0 0 1 0 8M5 4a10 10 0 0 0 0 14M19 4a10 10 0 0 1 0 14"/></svg>'};
function who(){$('who').innerHTML=icons[nrf?'nrf':'app'];$('who').classList.toggle('on',nrf);app.classList.toggle('locked',nrf);if(nrf)s.t=s.b=s.s=0}
who();$('who').onclick=()=>{if(!onCar){nrf=!nrf;who()}};
function hold(id,key,extra){const el=$(id),set=v=>{s[key]=v;el.classList.toggle('on',!!v);extra&&extra(v)};
 el.onpointerdown=e=>{el.setPointerCapture(e.pointerId);set(1)};
 el.onpointerup=el.onpointercancel=el.onlostpointercapture=()=>set(0);
 el.onkeydown=e=>{if(e.key===' ')set(1)};el.onkeyup=()=>set(0);el.oncontextmenu=e=>e.preventDefault()}
hold('acc','t');hold('brake','b',v=>app.classList.toggle('braking',!!v));hold('dip','dip');
hold('horn','horn',v=>{if(onCar)return;try{if(v&&!osc){actx=actx||new AudioContext();osc=actx.createOscillator();osc.type='square';osc.frequency.value=420;const g=actx.createGain();g.gain.value=.08;osc.connect(g).connect(actx.destination);osc.start()}else if(!v&&osc){osc.stop();osc=null}}catch(e){}});
function tog(id,key){$(id).onclick=()=>{s[key]^=1;$(id).classList.toggle('on',!!s[key])}}
tog('low','low');tog('haz','haz');tog('rev','rev');$('rev').addEventListener('click',()=>{$('car').style.color=s.rev?'var(--amber)':'var(--on)'});tog('flash','cl');$('flash').addEventListener('click',()=>{if(onCar)fetch('http://192.168.4.50/flash?v='+s.cl,{mode:'no-cors'}).catch(()=>{})});
$('gear').onclick=e=>{s.g=s.g%3+1;e.currentTarget.textContent=s.g};
async function lockLandscape(){try{if(screen.orientation&&screen.orientation.lock)await screen.orientation.lock('landscape')}catch(e){}}
lockLandscape();
document.addEventListener('pointerdown',()=>{lockLandscape()},{once:true});
$('full').onclick=async()=>{try{if(document.fullscreenElement)await document.exitFullscreen();else{await document.documentElement.requestFullscreen();await lockLandscape()}}catch(e){}};
const w=$('wheel');let start=null,ang=0;
const at=e=>{const r=w.parentNode.getBoundingClientRect();return Math.atan2(e.clientY-r.top-r.height/2,e.clientX-r.left-r.width/2)*180/Math.PI};
function turn(a){ang=Math.max(-120,Math.min(120,a));w.style.transform=`rotate(${ang}deg)`;s.s=Math.round(ang/1.2)}
w.onpointerdown=e=>{w.setPointerCapture(e.pointerId);start=at(e)-ang;w.style.transition='none'};
w.onpointermove=e=>{if(start===null)return;let d=at(e)-start;d=((d+540)%360)-180;turn(d)};
w.onpointerup=w.onpointercancel=()=>{start=null;w.style.transition='transform .2s';turn(0)};
const road=$('road'),c=road.getContext('2d');let off=0;
function draw(){if(cam&&!onCar){const W=road.width=480,H=road.height=270;c.fillStyle='#18233a';c.fillRect(0,0,W,H);c.fillStyle='#2b303b';c.beginPath();c.moveTo(210,110);c.lineTo(270,110);c.lineTo(470,H);c.lineTo(10,H);c.fill();off=(off+(s.t&&!s.b?.02:0))%.25;c.fillStyle='#ddd';for(let p=off;p<1;p+=.25){const y=110+160*p*p;c.fillRect(240-4*p,y,8*p+1,24*p)}requestAnimationFrame(draw)}}
$('camb').onclick=e=>{cam=!cam;e.currentTarget.classList.toggle('on',cam);if(onCar){$('cam').style.display=cam?'block':'none';if(cam)$('cam').src='http://192.168.4.50:81/stream';else $('cam').removeAttribute('src')}else{road.style.display=cam?'block':'none';draw()}};
function link(ok){$('who').classList.toggle('blink',!ok)}
function connect(){ws=new WebSocket('ws://192.168.4.1:81');ws.onopen=()=>link(true);ws.onclose=()=>{link(false);setTimeout(connect,1000)};
 ws.onmessage=e=>{try{const d=JSON.parse(e.data);if(!!d.nrf!==nrf){nrf=!!d.nrf;who()}$('bat').textContent=d.bat+'%';$('sig').lastElementChild.textContent=Math.round(performance.now()-d.p)+' ms'}catch(x){}}}
if(onCar){link(false);connect();setInterval(()=>{if(ws.readyState===1)ws.send(JSON.stringify({...s,p:Math.round(performance.now())}))},100)}else{$('bat').textContent='82%';$('sig').lastElementChild.textContent='12 ms'}
document.addEventListener('visibilitychange',()=>{if(document.hidden){s.t=s.b=s.horn=s.dip=0;turn(0)}});
</script></body></html>
)rawliteral";
