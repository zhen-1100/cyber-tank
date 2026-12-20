#include <Arduino.h>

extern const char WIFI_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#03070c">
<title>Cyber Tank WiFi Setup</title>
<style>
:root{--bg:#03070c;--panel:rgba(8,19,29,.82);--line:rgba(105,213,255,.18);--cyan:#67e8ff;--muted:#7e96a5;--text:#effbff;--pink:#ff6ad5}
*{box-sizing:border-box}
html,body{margin:0;min-height:100%}
body{min-height:100vh;padding:24px 16px 32px;color:var(--text);font-family:ui-sans-serif,system-ui,-apple-system,"Segoe UI","PingFang SC","Microsoft YaHei",sans-serif;background:radial-gradient(900px 520px at 86% -10%,rgba(255,80,210,.12),transparent 62%),radial-gradient(820px 520px at 6% 4%,rgba(0,130,255,.16),transparent 58%),var(--bg)}
.wrap{max-width:430px;margin:0 auto}
.card{position:relative;overflow:hidden;background:var(--panel);border:1px solid var(--line);border-radius:24px;padding:22px;margin-bottom:14px;box-shadow:0 24px 60px rgba(0,0,0,.35);backdrop-filter:blur(14px)}
.kicker{font-size:10px;letter-spacing:2.4px;color:var(--muted);text-transform:uppercase}
h1{margin:16px 0 0;font-size:32px;line-height:1.1;letter-spacing:2px;color:#eaffff;text-shadow:0 0 24px rgba(103,232,255,.35)}
.sub{margin:10px 0 0;color:var(--muted);font-size:13px;line-height:1.6}
label{display:block;margin:18px 0 8px;color:#b7d7e2;font-size:13px}
select,input{width:100%;border:1px solid rgba(105,213,255,.22);border-radius:14px;background:rgba(255,255,255,.035);color:var(--text);padding:13px 14px;font:inherit;font-size:15px;outline:none}
select option{background:#08131d;color:var(--text)}
.row{display:flex;gap:8px}
.row select{flex:1;min-width:0}
button{width:100%;border:1px solid rgba(105,213,255,.28);border-radius:16px;padding:14px 16px;background:rgba(103,232,255,.07);color:#c9f7ff;font:inherit;font-size:15px;font-weight:600;cursor:pointer;transition:.2s;margin-top:16px}
button:hover{border-color:rgba(105,213,255,.55)}
button:disabled{opacity:.45;cursor:default}
.mini{width:auto;min-width:88px;margin:0;padding:0 14px;font-size:13px}
.hint{margin:14px 0 0;color:var(--muted);font-size:11px;line-height:1.7}
.msg{min-height:22px;margin-top:14px;color:#bff6ff;font-size:13px;line-height:1.6}
.msg.err{color:#ffb3b3}
.foot{text-align:center;color:var(--muted);font-size:11px;margin-top:16px;line-height:1.7}
</style>
</head>
<body>
<div class="wrap">
  <div class="card">
    <div class="kicker">CYBER TANK SETUP</div>
    <h1>连接 WiFi</h1>
    <p class="sub">手机已经连上设备热点 <b>CyberTank-Setup</b>。在这里选择家里的 2.4GHz WiFi，保存后设备会自动重启并连接。</p>
  </div>
  <div class="card">
    <label for="networks">扫描到的 WiFi</label>
    <div class="row">
      <select id="networks"><option value="">正在扫描…</option></select>
      <button class="mini" onclick="scan()">刷新</button>
    </div>
    <label for="ssid">WiFi 名称</label>
    <input id="ssid" autocomplete="off" maxlength="32" placeholder="选择上面的网络，或手动输入">
    <label for="pass">WiFi 密码</label>
    <input id="pass" type="password" autocomplete="off" maxlength="64" placeholder="没有密码就留空">
    <button id="saveBtn" onclick="save()">保存并重启</button>
    <div id="msg" class="msg"></div>
    <p class="hint">只支持 2.4GHz WiFi；5GHz 网络无法连接。校园网/酒店网如果要求网页登录，通常无法使用。保存后设备会重启，请把手机切到同一个 WiFi，再打开控制页。</p>
  </div>
  <p class="foot">Cyber Tank · ESP32-S3 · WiFi Setup</p>
</div>
<script>
const $=id=>document.getElementById(id);
function msg(t,err){const e=$('msg');e.textContent=t;e.className='msg'+(err?' err':'')}
async function scan(){
  const sel=$('networks'); sel.innerHTML='<option value="">正在扫描…</option>';
  try{
    const r=await fetch('/api/wifi/scan',{cache:'no-store'});
    if(!r.ok) throw 0;
    const j=await r.json();
    sel.innerHTML='<option value="">选择 WiFi（或手动输入）</option>';
    (j.networks||[]).forEach(n=>{
      const o=document.createElement('option');
      o.value=n.ssid;
      o.textContent=n.ssid+(n.rssi?('  '+(n.rssi> -60?'强':n.rssi> -75?'中':'弱')):'');
      sel.appendChild(o);
    });
    if(!j.networks||!j.networks.length) msg('没扫描到网络，可以手动输入 WiFi 名称',true);
  }catch(e){sel.innerHTML='<option value="">扫描失败</option>';msg('扫描失败，可以手动输入 WiFi 名称',true)}
}
$('networks').addEventListener('change',()=>{if($('networks').value)$('ssid').value=$('networks').value});
async function save(){
  const ssid=$('ssid').value.trim();
  const pass=$('pass').value;
  if(!ssid){msg('请填写 WiFi 名称',true);return}
  const btn=$('saveBtn'); btn.disabled=true; msg('正在保存…');
  try{
    const body=new URLSearchParams({ssid,pass});
    const r=await fetch('/api/wifi/save',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});
    const j=await r.json();
    if(!r.ok||!j.ok) throw new Error((j&&j.error)||'保存失败');
    msg('保存成功，设备正在重启。请把手机切到这个 WiFi，再打开控制页。');
  }catch(e){btn.disabled=false;msg(e.message||'保存失败',true)}
}
scan();
</script>
</body>
</html>
)rawliteral";
