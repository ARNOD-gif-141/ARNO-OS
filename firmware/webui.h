#pragma once
// ARNO OS web control + setup page (same look as the Arno Link app). Served by the Desk Buddy itself.
const char WEB_PAGE[] PROGMEM = R"HTML(<!doctype html><html><head><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1"><title>Arno OS</title>
<style>
:root{--bg:#08121b;--cd:#102232;--cd2:#16314a;--ac:#1fb5c9;--tx:#e8f1f2;--mu:#8fa6b3}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--tx);font-family:system-ui,sans-serif;padding-bottom:76px}
header{padding:12px 16px;background:var(--cd);display:flex;align-items:center;justify-content:space-between;position:sticky;top:0;z-index:5}
h1{font-size:19px;margin:0}small{color:var(--mu)}.chip{font-size:12px;padding:5px 10px;border-radius:20px;background:#1f9d7833;color:#4fe3b0}
main{max-width:560px;margin:auto;padding:12px}.t{display:none}.t.on{display:block}
.card{background:var(--cd);border-radius:16px;padding:14px;margin:10px 0}h3{margin:14px 4px 8px;font-size:15px}
.g{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}.g4{grid-template-columns:repeat(4,1fr)}
button{border:0;border-radius:12px;background:var(--cd2);color:var(--tx);padding:11px 6px;font-size:13px}button:active{transform:scale(.96)}
.p{background:var(--ac);color:#02222a;font-weight:700}.r{background:#7a2330}
.big{height:96px;font-size:18px;width:100%;border-radius:20px;background:linear-gradient(135deg,var(--ac),#127c8a);color:#fff;font-weight:800}
input,select{width:100%;padding:11px;border-radius:10px;border:1px solid #28435a;background:#0b1b29;color:#fff;font-size:15px;margin:4px 0}
label{font-size:12px;color:var(--mu)}.row{display:flex;gap:8px}.row>*{flex:1}.row .s{flex:0 0 auto}
.kv{display:flex;flex-wrap:wrap;gap:4px 16px;font-size:13px}.kv b{color:var(--mu);font-weight:600}
nav{position:fixed;bottom:0;left:0;right:0;background:var(--cd);display:flex;padding:6px}nav button{flex:1;background:none;font-size:11px;color:var(--mu)}nav button.on{color:var(--ac);font-weight:700}
.f{padding:10px 2px;font-size:11px;line-height:1.25}.f span{font-size:24px;display:block}.f.sel{outline:2px solid var(--ac)}
#log{height:300px;overflow:auto}.m{padding:9px 12px;border-radius:14px;margin:5px 0;max-width:85%;font-size:14px}.me{background:#12506a;margin-left:auto}.ai{background:var(--cd2)}
.ev{display:flex;justify-content:space-between;align-items:center;padding:8px 2px;border-bottom:1px solid #1e3a52}
#ban{background:#7a5a10;border-radius:12px;padding:10px;margin:10px 0;display:none;font-size:13px}
</style></head><body>
<header><div><h1>Arno OS</h1><small>Created By- Arnod</small></div><span class=chip id=chip>...</span></header>
<main>
<div id=ban>First-time setup: type your name, add your WiFi, then press <b>Finish setup</b>.</div>
<section class="t on" id=t0>
<div class=card><div class=kv id=info></div></div>
<h3>Identity</h3><div class=card><label>Your name</label><input id=su maxlength=16><label>Device name</label><input id=sd maxlength=16>
<div class=row><button onclick="c('SU|'+su.value);c('SD|'+sd.value);toast()">Save names</button><button onclick="c('TZ|'+(-new Date().getTimezoneOffset()));toast()">Use my time zone</button></div></div>
<h3>WiFi networks (4)</h3><div class=card id=wf></div><datalist id=nets></datalist><button style="width:100%" id=scb onclick=scan()>Scan WiFi networks</button>
<h3>Weather place</h3><div class=card><small id=wpl></small><div class=row style="margin-top:8px"><button onclick="wl(20.2961,85.8245,'Bhubaneswar')">Bhubaneswar</button><button onclick="wl(22.2594,86.1747,'Rairangpur')">Rairangpur</button><button onclick="c('WL|auto');toast('Automatic')">Auto</button></div>
<label>Or search a city (needs home WiFi)</label><div class=row><input id=wcity placeholder="City name"><button onclick=findCity()>Find</button></div>
<div class=row style="margin-top:8px"><button onclick=gps()>Use this phone's location</button></div><small id=gpsmsg></small></div>
<h3>Gemini AI key</h3><div class=card><input id=gk type=password placeholder="paste new key (leave empty to keep)"><label>Model</label><input id=gm><button class=p style="width:100%" onclick="if(gk.value)c('GK|'+gk.value);c('GM|'+gm.value);gk.value='';toast()">Save</button><button style="width:100%;margin-top:8px" onclick=testAi()>Test AI</button><div id=aiout style="margin-top:8px;font-size:13px"></div></div>
<h3>Device</h3><div class="card row"><button onclick="c('DONE');toast('Setup finished')" class=p>Finish setup</button><button onclick="c('RB')">Restart</button><button class=r onclick="if(confirm('Erase all settings?'))c('ERASE')">Erase</button></div>
<div class=card><small>Control, faces, Buddy AI and OTA updates are in the Arno Link app.</small></div>
</section>
<section class=t id=t1><div class=card><div id=evs></div></div>
<h3>Add event / birthday (repeats every year)</h3><div class=card><input id=evd type=date><input id=evt maxlength=28 placeholder="Title e.g. Arnod Birthday"><button class=p style="width:100%" onclick=addEv()>Add event</button></div></section>
</main>
<nav id=nav></nav>
<script>
const $=i=>document.getElementById(i);let S={},tabs=['Setup','Events'],cur=0,inited=false;
const c=x=>fetch('/api/cmd?c='+encodeURIComponent(x)).then(r=>r.json()).catch(()=>0);
function toast(m){$('chip').textContent=m||'Saved';setTimeout(load,900)}
tabs.forEach((n,i)=>{let b=document.createElement('button');b.textContent=n;b.onclick=()=>show(i);$('nav').appendChild(b)});
function show(i){cur=i;document.querySelectorAll('.t').forEach((e,k)=>e.classList.toggle('on',k==i));[...$('nav').children].forEach((b,k)=>b.classList.toggle('on',k==i))}
function load(){fetch('/api/state').then(r=>r.json()).then(s=>{S=s;
$('chip').textContent=s.wifi!='offline'?'WiFi '+s.wifi:'offline'+(s.bt?' | BT':'');
$('info').innerHTML=[['User',s.user],['Device',s.dev],['OS',s.os],['Firmware',s.fw],['WiFi',s.wifi],['Signal',s.rssi],['Weather place',s.place],['Home IP',s.ip],['Web',s.ap],['RAM',s.ram],['Phone BT',s.bt?'connected':'no'],['By','Arnod']].map(x=>'<span><b>'+x[0]+':</b> '+x[1]+'</span>').join('');
$('wpl').textContent='Now: '+s.place;$('ban').style.display=s.done?'none':'block';
if(!inited){inited=true;$('su').value=s.user;$('sd').value=s.dev;$('gm').value=s.gm;show(0);
$('wf').innerHTML=[0,1,2,3].map(k=>'<label>Slot '+(k+1)+'</label><input id=n'+k+' list=nets value="'+(s.w[k]||'').replace(/"/g,'&quot;')+'" placeholder="Network name"><input id=p'+k+' type=password placeholder="password (empty = keep)"><div class=row><button onclick=sw('+k+')>Save slot '+(k+1)+'</button><button class=r onclick=dw('+k+')>Remove</button></div><hr style="border:0;border-top:1px solid #1e3a52">').join('')}
$('evs').innerHTML=s.ev.length?s.ev.map((e,i)=>'<div class=ev><span>'+e[0]+' &nbsp; '+e[1].replace(/</g,'&lt;')+'</span><button class=r onclick=delEv('+i+')>Delete</button></div>').join(''):'<small>No events yet</small>'}).catch(()=>$('chip').textContent='no link')}
function sw(k){let n=$('n'+k).value.trim();if(!n)return;let p=$('p'+k).value;if(!p&&S.w[k]==n)p='\u0001';c('WS|'+k+'|'+n+'|'+p);$('p'+k).value='';toast('Saved - connecting')}
function dw(k){c('WD|'+k);$('n'+k).value='';toast('Removed')}
function scan(){$('scb').textContent='Scanning...';fetch('/scan').then(r=>r.json()).then(a=>{$('nets').innerHTML=a.map(x=>'<option value="'+x.replace(/"/g,'&quot;')+'">').join('');$('scb').textContent='Found '+a.length+' - tap a network name field'}).catch(()=>$('scb').textContent='Scan failed')}
function evSend(list){c('EV|CLR').then(()=>list.reduce((p,e)=>p.then(()=>c('EV|ADD|'+e[0]+'|'+e[1])),Promise.resolve())).then(load)}
function addEv(){let d=$('evd').value,t=$('evt').value.trim().replace(/\|/g,' ');if(!d||!t)return;evSend(S.ev.concat([[d.slice(5),t]]));$('evt').value=''}
function delEv(i){let l=S.ev.slice();l.splice(i,1);evSend(l)}
function wl(a,b,n){c('WL|'+a+'|'+b+'|'+n);toast('Weather place set')}
function findCity(){let v=$('wcity').value.trim().replace(/\|/g,' ');if(v){c('WC|'+v);toast('Searching...')}}
function gps(){const m=$('gpsmsg');if(!navigator.geolocation){m.textContent='This browser has no location. Use Arno Link > Settings > Use phone location.';return}m.textContent='Asking your phone...';navigator.geolocation.getCurrentPosition(p=>{wl(p.coords.latitude.toFixed(4),p.coords.longitude.toFixed(4),'My location');m.textContent='Done'},()=>{m.textContent='The browser blocks location on this page (it is http). Use Arno Link > Settings > Use phone location.'},{timeout:10000})}
function testAi(){$('aiout').textContent='Testing... (the Desk Buddy needs home WiFi)';c('Q|Say hello in five words');let n=0,iv=setInterval(()=>{fetch('/api/ai').then(r=>r.json()).then(a=>{if(a.s==2||++n>30){clearInterval(iv);$('aiout').textContent=a.s==2?a.a:'No answer - check the home WiFi and the Gemini key'}}).catch(()=>0)},1500)}
show(0);load();setInterval(load,8000);
</script></body></html>)HTML";
