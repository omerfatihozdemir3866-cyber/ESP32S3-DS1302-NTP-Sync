#pragma once
#include <WiFiManager.h>

static const char rtcSetupPage[] PROGMEM = R"RTCPAGE(<!doctype html>
<html lang="tr"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>RTC · Wi-Fi</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#eef2ed;color:#16352f;font:15px/1.45 system-ui,sans-serif;min-height:100vh;display:grid;place-items:center;padding:28px 16px}main{width:min(880px,100%);display:grid;grid-template-columns:39% 61%;background:#fff;border-radius:26px;overflow:hidden;box-shadow:0 22px 64px #173c3014,0 2px 5px #173c3008}aside{color:#f5fff8;padding:36px;background:radial-gradient(ellipse at 55% 40%,#1b6055,#0b3d37 72%);display:flex;flex-direction:column;align-items:center;justify-content:space-between;gap:18px}header,.row,.brand,.tabs,.net,.field,.foot{display:flex;align-items:center}header,.row,.foot{justify-content:space-between;gap:10px}.brand{gap:10px;letter-spacing:2px;font-size:17px;font-weight:800;align-self:flex-start}.brand svg{width:30px;height:30px;color:#baf39a}.dial{height:auto;aspect-ratio:1;width:100%;max-width:280px;overflow:visible}.device{align-self:stretch;padding-top:20px;border-top:1px solid #ffffff30}.device small{color:#bbd5cd;font-size:12px}.device b{display:block;font-size:16px;letter-spacing:.3px;margin-top:5px}section{padding:34px 42px}button,input{font:inherit;color:inherit}button{cursor:pointer;background:none;border:0;padding:0;font-weight:600}button:focus-visible,input:focus-visible{outline:3px solid #69bf99;outline-offset:2px}button:disabled{opacity:.65;cursor:wait}.tabs{padding:3px;background:#eff3ef;border-radius:10px}.tabs button{padding:6px 12px;border-radius:8px;font-size:12px;color:#48635c}.tabs [aria-pressed=true]{background:white;color:#114b3e;box-shadow:0 1px 4px #1232}.freq{display:flex;align-items:center;gap:6px;font-size:13px;font-weight:600;color:#347565}svg{width:19px;height:19px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}h1{letter-spacing:-1.25px;line-height:1.16;font-size:32px;margin:24px 0 8px}p{margin:0 0 22px;color:#5d716c;font-size:14px}.row,label{font-size:14px;font-weight:650}.action{font-size:13px;color:#116956;display:flex;align-items:center;gap:5px}.action svg{width:15px}#list,.field{margin:10px 0;border:1px solid #d6e0db;border-radius:13px;overflow:auto}#list{max-height:165px}.net{width:100%;padding:14px;gap:12px;min-height:51px;font-size:14px;font-weight:550;text-align:left}.net+.net{border-top:1px solid #e7ede9}.net:hover{background:#f3f8f4}.net[aria-pressed=true]{color:#105c4b;background:#e7f6ed;box-shadow:inset 3px 0 #158165}.net span{overflow-wrap:anywhere;flex:1;white-space:pre-wrap}.net svg{flex:none}.net svg:last-child{width:16px}.field{overflow:visible;gap:6px;padding:0 14px}.field:focus-within{border-color:#16765e;box-shadow:0 0 0 3px #218c7017}.field input{min-width:0;flex:1;background:none;border:none;outline:none;padding:13px 0;font-size:16px}.field button{display:grid;place-items:center;min-height:38px}.field svg{color:#56746c}.space{margin-top:18px}#connect{background:#116453;color:white;padding:14px;width:100%;border-radius:13px;display:flex;align-items:center;justify-content:center;gap:10px;margin-top:20px}#connect:hover{background:#0b5041}.foot{font-size:12px;color:#62776f;margin-top:14px;justify-content:center;gap:6px}.foot svg{width:15px;flex:none}#status{color:#08664c;font-size:14px;margin-top:10px}#status:empty{display:none}[hidden]{display:none!important}
@media(max-width:730px){body{padding:12px}main{display:block;max-width:490px;border-radius:20px}aside{padding:20px 22px;position:relative;align-items:flex-start;gap:12px}.dial{width:90px;position:absolute;right:17px;top:15px}.brand{font-size:14px}.brand svg{width:22px;height:22px}.device{border:0;padding:0}.device b{font-size:13px;margin:1px 0 0}.device small{font-size:11px}section{padding:20px 22px 24px}h1{font-size:26px;margin-top:14px}p{margin-bottom:16px}.net{min-height:45px;padding:11px}#list{max-height:145px}}
</style></head>
<body><main>
<aside><div class="brand"><svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="10"/><path d="M12 6v6l4 2"/></svg>RTC CLOCK</div>
<svg class="dial" viewBox="-130 -130 260 260" aria-hidden="true">
<circle r="126" stroke="#659888" opacity=".36" stroke-dasharray="1 7"/>
<circle r="112" stroke="#92c4ac" opacity=".45" stroke-width="1"/>
<circle r="100" fill="#103e39" stroke="#6e9e8d" stroke-width="1"/>
<g id="ticks"></g>
<g fill="#f6ffef" stroke="none" font-size="14" font-weight="600" text-anchor="middle"><text y="-67">12</text><text x="72" y="5">3</text><text y="77">6</text><text x="-72" y="5">9</text></g>
<path id="hour" d="M0 0V-44" stroke="#fff" stroke-width="7"/><path id="minute" d="M0 0V-65" stroke="#c0f69b" stroke-width="5"/><path id="second" d="M0 16V-82" stroke="#ffad80" stroke-width="2"/><circle r="5" fill="#ffad80" stroke="#143e38" stroke-width="2"/>
</svg>
<div class="device"><small data-t="device"></small><b id="device">RTC-Clock-Setup</b></div></aside>
<section><header><div class="freq"><svg viewBox="0 0 24 24"><path d="M2 8Q12 0 22 8M5 12Q12 6 19 12M8 16Q12 12 16 16M12 20h.01"/></svg>2.4 GHz</div><div class="tabs"><button id="tr" lang="tr">TR</button><button id="en" lang="en">EN</button></div></header>
<h1 data-t="title"></h1><p data-t="intro"></p>
<form id="form" autocomplete="off" method="post" action="/wifisave">
<div class="row"><span data-t="networks"></span><button type="button" class="action" id="refresh"><svg viewBox="0 0 24 24"><path d="M20 10a8 8 0 1 0 0 5M20 4v6h-6"/></svg><span data-t="refresh"></span></button></div>
<div id="list"></div>
<button type="button" id="manual" class="action" data-t="manual"></button>
<div id="other" class="space" hidden><label for="ssid" data-t="name"></label><div class="field"><input id="ssid" maxlength="32" autocomplete="off" spellcheck="false"></div></div>
<div class="space"><label for="pw" data-t="pass"></label><div class="field"><svg viewBox="0 0 24 24"><rect x="5" y="10" width="14" height="11" rx="2"/><path d="M8 10V7a4 4 0 0 1 8 0v3M12 15v2"/></svg><input id="pw" type="password" maxlength="64" autocomplete="new-password"><button type="button" id="eye"><svg viewBox="0 0 24 24"><path d="M2 12Q12 -3 22 12Q12 27 2 12Z"/><circle cx="12" cy="12" r="3"/><path id="slash" d="M3 3L21 21" style="display:none"/></svg></button></div></div>
<button id="connect"><span data-t="connect"></span><svg viewBox="0 0 24 24"><path d="M4 12h16m-6-6 6 6-6 6"/></svg></button>
<div id="status" role="status"></div>
<div class="foot"><svg viewBox="0 0 24 24"><path d="M12 2 3 6v6q0 6 9 10 9-4 9-10V6Z M8 12l3 3 5-6"/></svg><span data-t="note"></span></div></form>
<noscript>JavaScript gerekli. JavaScript is required.</noscript></section></main>
<script>
const demo=false,$=id=>document.getElementById(id);
let lang=demo?0:(navigator.language||'').toLowerCase().startsWith('tr')?0:1;
const words={
device:['Kurulum ağı','Setup network'],title:['Wi-Fi kurulumu','Wi-Fi setup'],intro:['Saatinizi internete bağlamak için bir ağ seçin.','Choose a network to connect your clock to the internet.'],networks:['Yakındaki ağlar','Nearby networks'],refresh:['Yenile','Refresh'],manual:['Başka bir ağa bağlan','Join another network'],name:['Ağ adı (SSID)','Network name (SSID)'],pass:['Wi-Fi parolası','Wi-Fi password'],hint:['Ağ parolasını girin','Enter network password'],show:['Parolayı göster','Show password'],hide:['Parolayı gizle','Hide password'],connect:['Bağlan','Connect'],note:demo?['Önizleme · Gerçek parola girmeyin.','Preview · Do not enter a real password.']:['Ağ bilgileri ESP32 üzerinde saklanır.','Network details are stored on the ESP32.'],
scan:['Ağlar aranıyor…','Scanning for networks…'],empty:['Ağ bulunamadı. Adını elle girebilirsiniz.','No networks found. Enter a name manually.'],choose:['Önce bir ağ seçin veya ağ adını girin.','Choose a network or enter its name first.'],invalid:['Ağ adı en fazla 32 bayt olabilir.','Network name must be at most 32 bytes.'],need:['Bu ağ için parola gerekli.','This network requires a password.'],open:['Açık ağ','Open network'],fail:['Cihaza ulaşılamadı. Kurulum ağına yeniden bağlanın.','Device unreachable. Rejoin the setup network.'],working:['Ağ ayarları gönderiliyor…','Sending network settings…'],sent:['Ayarlar gönderildi. Saat ağa bağlanınca kurulum ağı kapanır.','Settings sent. The setup network closes when the clock connects.'],mock:['Önizleme tamamlandı. Hiçbir bilgi gönderilmedi.','Preview complete. No data was sent.'],retry:['Bağlantı kurulamadı. Ağ adını ve parolayı kontrol edin.','Connection failed. Check the network name and password.']};
let rows=[],selected='',state='',busy=false,scanning=false;
const t=k=>words[k][lang];
function statusText(k){state=k;$('status').textContent=k?t(k):''}
function translate(l){
lang=l;document.documentElement.lang=l?'en':'tr';document.title='RTC · '+t('title');
document.querySelectorAll('[data-t]').forEach(e=>e.textContent=t(e.dataset.t));
['tr','en'].forEach((key,i)=>$(key).setAttribute('aria-pressed',String(l===i)));
$('eye').setAttribute('aria-label',t($('pw').type==='password'?'show':'hide'));
statusText(state);render()
}
function render(){
const list=$('list');list.textContent='';
if(scanning||!rows.length){const e=document.createElement('div');e.className='net';e.textContent=t(scanning?'scan':'empty');list.append(e)}
for(const [name,strength,locked] of rows){
const b=document.createElement('button');b.type='button';b.className='net';b.disabled=busy;
const active=selected===name;b.setAttribute('aria-pressed',String(active));
const strengthIcon='<svg viewBox="0 0 24 24">'+[0,1,2,3].map(i=>'<rect fill="currentColor" stroke="none" rx="1" x="'+(2+i*5)+'" y="'+(16-i*4)+'" width="3" height="'+(5+i*4)+'" opacity="'+(i<strength?1:.19)+'"/>').join('')+'</svg>';
b.innerHTML=strengthIcon+'<span></span><svg viewBox="0 0 24 24">'+(active?'<path d="M4 12l5 5L20 6" stroke-width="3"/>':locked?'<rect x="5" y="10" width="14" height="11" rx="2"/><path d="M8 10V7a4 4 0 0 1 8 0v3"/>':'')+'</svg>';
b.querySelector('span').textContent=name;
b.onclick=()=>{if(selected!==name)$('pw').value='';selected=name;$('other').hidden=true;statusText('');render();if(locked)$('pw').focus()};list.append(b)
}
const open=rows.some(a=>a[0]===selected&&!a[2]);
$('pw').disabled=busy||open;$('pw').placeholder=t(open?'open':'hint');
$('refresh').disabled=busy||scanning;$('connect').disabled=busy||scanning;$('manual').disabled=busy;$('ssid').disabled=busy
}
const wait=ms=>new Promise(resolve=>setTimeout(resolve,ms));
async function scan(){
scanning=true;statusText('');render();
try{
if(demo){await wait(350);rows=[['Home_2.4G',4,true],['Studio WiFi',3,true],['Guest Network',2,false]];$('device').textContent='RTC-Clock-Setup-A71F02'}
else{
rows=[];for(let i=0;i<20;i++){
const res=await fetch('/rtc-networks'+(i?'':'?start=1'),{cache:'no-store'});
if(res.status===202){await wait(550);continue}
if(!res.ok)throw Error();
const data=await res.json();$('device').textContent=data.ap;rows=[];
for(const [s,n,k] of data.nets){try{const name=decodeURIComponent(s);if(name&&!rows.some(r=>r[0]===name))rows.push([name,n,k])}catch(e){}}
break
}
}
if(rows.some(r=>r[0]===selected&&!r[2]))$('pw').value='';if(selected&&!rows.some(r=>r[0]===selected)){selected='';$('pw').value=''}
}catch(e){statusText('fail')}finally{scanning=false;render()}
}
$('tr').onclick=()=>translate(0);$('en').onclick=()=>translate(1);$('refresh').onclick=scan;
$('manual').onclick=()=>{selected='';$('pw').value='';$('other').hidden=false;statusText('');render();$('ssid').focus()};
$('eye').onclick=()=>{const show=$('pw').type==='password';$('pw').type=show?'text':'password';$('slash').style.display=show?'':'none';$('eye').setAttribute('aria-label',t(show?'hide':'show'))};
$('form').onsubmit=async e=>{
e.preventDefault();if(busy||scanning)return;
const name=$('other').hidden?selected:$('ssid').value;
if(!name)return statusText('choose');
if(encodeURIComponent(name).replace(/%../g,'x').length>32)return statusText('invalid');
if(rows.some(r=>r[0]===name&&r[2])&&!$('pw').value)return statusText('need');
const password=$('pw').disabled?'':$('pw').value;
busy=true;render();statusText('working');
try{
if(demo){await wait(500);statusText('mock')}
else{
const r=await fetch('/wifisave',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'s='+encodeURIComponent(name)+'&p='+encodeURIComponent(password)});
if(!r.ok)throw Error();
statusText('sent');await wait(16000);
try{const check=await fetch('/rtc-alive',{cache:'no-store'});if(check.ok&&(await check.text())==='active')statusText('retry')}catch(e){}
}
}catch(e){statusText('fail')}finally{$('pw').value='';busy=false;render()}
};
for(let i=0;i<60;i++)$('ticks').innerHTML+='<path transform="rotate('+6*i+')" d="M0 -93v'+(i%5?3:8)+'" stroke="'+(i%5?'#739c90':'#c6e7d8')+'"/>';
function tick(){const d=new Date();[d.getHours()*30+d.getMinutes()/2,d.getMinutes()*6,d.getSeconds()*6].forEach((a,i)=>$(['hour','minute','second'][i]).setAttribute('transform','rotate('+a+')'))}
tick();setInterval(tick,1000);translate(lang);scan()
</script></body></html>)RTCPAGE";

// Register before WiFiManager's default handlers. WiFiManager keeps
// responsibility for captive DNS, credential storage and POST /wifisave.
static void installClockPortal(WiFiManager &wm, const char *apName) {
  wm.setWebServerCallback([&wm, apName]() {
    auto *web = wm.server.get();
    auto page = [web]() {
      web->sendHeader("Cache-Control", "no-store");
      web->send_P(200, "text/html; charset=utf-8", rtcSetupPage);
    };
    web->on("/", HTTP_GET, page);
    web->on("/wifi", HTTP_GET, page);
    web->on("/0wifi", HTTP_GET, page);
    web->on("/rtc-alive", HTTP_GET, [web]() {
      web->sendHeader("Cache-Control", "no-store");
      web->send(200, "text/plain", "active");
    });
    web->on("/rtc-networks", HTTP_GET, [web, apName]() {
      web->sendHeader("Cache-Control", "no-store");
      int count = WiFi.scanComplete();
      if (web->hasArg("start") && count != WIFI_SCAN_RUNNING) {
        WiFi.scanDelete();
        count = WiFi.scanNetworks(true);
      }
      if (count == WIFI_SCAN_RUNNING) {
        web->send(202, "text/plain", "scanning");
        return;
      }
      if (count < 0) {
        web->send(503, "text/plain", "scan unavailable");
        return;
      }
      String result = "{\"ap\":\"";
      result += apName;
      result += "\",\"nets\":[";
      const char hex[] = "0123456789ABCDEF";
      int added = 0;
      for (int i = 0; i < count && added < 24; ++i) {
        const String ssid = WiFi.SSID(i);
        if (!ssid.length()) continue;
        if (added++) result += ',';
        result += "[\"";
        for (size_t j = 0; j < ssid.length(); ++j) {
          uint8_t ch = uint8_t(ssid[j]);
          result += '%';
          result += hex[ch >> 4];
          result += hex[ch & 15];
        }
        const int db = WiFi.RSSI(i);
        result += "\",";
        result += String(db >= -55 ? 4 : db >= -67 ? 3 : db >= -78 ? 2 : 1);
        result += (WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? ",false]" : ",true]");
      }
      result += "]}";
      web->send(200, "application/json", result);
    });
  });
}
