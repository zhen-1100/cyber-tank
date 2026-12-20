#include <Arduino.h>
extern const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#03070c">
<title>Cyber Tank</title>
<style>
:root{--bg:#03070c;--panel:rgba(8,19,29,.76);--line:rgba(105,213,255,.16);--cyan:#67e8ff;--pink:#ff6ad5;--muted:#7e96a5;--text:#effbff}
*{box-sizing:border-box}
html,body{margin:0;min-height:100%}
body{min-height:100vh;padding:24px 16px 32px;color:var(--text);font-family:ui-sans-serif,system-ui,-apple-system,"Segoe UI","PingFang SC","Microsoft YaHei",sans-serif;background:radial-gradient(900px 520px at 86% -10%,rgba(255,80,210,.12),transparent 62%),radial-gradient(820px 520px at 6% 4%,rgba(0,130,255,.16),transparent 58%),var(--bg)}
.wrap{max-width:430px;margin:0 auto}
.card{position:relative;overflow:hidden;background:var(--panel);border:1px solid var(--line);border-radius:24px;padding:22px;margin-bottom:14px;box-shadow:0 24px 60px rgba(0,0,0,.35);backdrop-filter:blur(14px)}
.card:after{content:"";position:absolute;inset:0;background:linear-gradient(125deg,rgba(255,255,255,.07),transparent 28%);pointer-events:none}
.top{display:flex;align-items:center;justify-content:space-between;gap:12px}
.kicker{font-size:10px;letter-spacing:2.4px;color:var(--muted);text-transform:uppercase}
.pill{display:inline-flex;align-items:center;gap:6px;border:1px solid rgba(103,232,255,.25);background:rgba(103,232,255,.06);border-radius:999px;padding:6px 10px;font-size:11px;color:#bff6ff}
.dot{width:6px;height:6px;border-radius:50%;background:var(--cyan);box-shadow:0 0 12px var(--cyan)}
h1{margin:16px 0 0;font-size:34px;line-height:1;letter-spacing:3px;color:#eaffff;text-shadow:0 0 24px rgba(103,232,255,.35)}
.sub{margin:10px 0 0;color:var(--muted);font-size:13px;letter-spacing:.4px}
.seg{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:5px;padding:5px;border:1px solid rgba(255,255,255,.055);border-radius:18px;background:rgba(255,255,255,.025)}
.segbtn{width:100%;border:0;border-radius:13px;padding:14px 6px;background:transparent;color:var(--muted);font:inherit;font-size:14px;font-weight:600;cursor:pointer;box-shadow:none;transition:.2s;white-space:nowrap}
.segbtn.on{color:#fff;background:linear-gradient(180deg,rgba(103,232,255,.13),rgba(103,232,255,.035));box-shadow:inset 0 0 0 1px rgba(103,232,255,.3),0 0 20px rgba(103,232,255,.06)}
.segbtn:active{transform:scale(.985)}
#feedCard,#locCard,#gifCard,#imageCard,#customCard{display:none}
.action{width:100%;border:1px solid rgba(255,106,213,.32);border-radius:16px;padding:15px 16px;background:rgba(255,106,213,.055);color:#ffe1fb;font:inherit;font-size:15px;font-weight:600;cursor:pointer;transition:.2s}
.action:active{transform:scale(.985)}
.action:hover{border-color:rgba(255,106,213,.55)}
.lochead{display:flex;align-items:center;justify-content:space-between;gap:12px;margin-bottom:12px;font-size:13px;color:var(--muted)}
.lochead b{color:#dff8ff;font-weight:600}
.provincebtn{width:100%;border:1px solid rgba(105,213,255,.22);border-radius:16px;padding:14px 16px;background:rgba(103,232,255,.05);color:#c9f7ff;font:inherit;font-size:14px;font-weight:600;cursor:pointer;transition:.2s}
.provincebtn:hover{border-color:rgba(105,213,255,.45)}
.provincebtn:active{transform:scale(.985)}
.danger{width:100%;border:1px solid rgba(255,90,90,.35);border-radius:16px;padding:14px 16px;background:rgba(255,70,70,.06);color:#ffd6d6;font:inherit;font-size:14px;font-weight:600;cursor:pointer;transition:.2s}
.danger:hover{border-color:rgba(255,110,110,.6)}
input[type=file]{width:100%;background:rgba(255,255,255,.03);color:#cfeff7;border:1px solid rgba(105,213,255,.22);border-radius:12px;padding:11px 12px;font:inherit;font-size:12px;margin-bottom:10px}
#gifDelete,#imageDelete{margin-top:10px}
.previewCard canvas{display:block;width:100%;max-width:240px;height:auto;aspect-ratio:1/1;margin:0 auto;border-radius:18px;border:1px solid rgba(105,213,255,.18);background:#000;box-shadow:0 0 28px rgba(103,232,255,.08)}
.rotateTools{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
#drawCanvas{display:block;width:100%;max-width:240px;height:auto;aspect-ratio:1/1;margin:0 auto 12px;border-radius:18px;border:1px solid rgba(105,213,255,.22);background:#000;touch-action:none;cursor:crosshair}
.drawTools{display:grid;grid-template-columns:1fr 1fr 1fr;gap:8px}
.toolbtn{width:100%;border:1px solid rgba(105,213,255,.24);border-radius:14px;padding:13px 4px;background:rgba(103,232,255,.05);color:#c9f7ff;font:inherit;font-size:13px;font-weight:600;cursor:pointer;transition:.2s}
.toolbtn:active{transform:scale(.985)}
.toolbtn:disabled{opacity:.35;cursor:default;transform:none}
.toolbtn.on{border-color:rgba(103,232,255,.7);background:rgba(103,232,255,.16);color:#fff}
#customClearBtn{border-color:rgba(255,90,90,.32);background:rgba(255,70,70,.055);color:#ffd6d6}
#customUploadBtn{border-color:rgba(255,106,213,.32);background:rgba(255,106,213,.055);color:#ffe1fb}
.hint{margin:10px 0 0;font-size:11px;color:var(--muted);line-height:1.6}
.footer{display:flex;justify-content:center;align-items:center;gap:8px;color:var(--muted);font-size:11px;letter-spacing:.3px;margin-top:18px}
.footer .dot{width:5px;height:5px}
#toast{position:fixed;left:50%;bottom:28px;transform:translateX(-50%);background:#06131d;border:1px solid var(--cyan);color:var(--text);border-radius:18px;padding:10px 18px;opacity:0;transition:.25s;pointer-events:none;white-space:normal;text-align:center;line-height:1.5;max-width:calc(100vw - 40px)}
#toast.show{opacity:1}
</style>
</head>
<body>
<div class="wrap">
  <div class="card">
    <div class="top"><span class="kicker">DESKTOP AQUARIUM</span><span class="pill"><span class="dot"></span><span id="online">连接中</span></span></div>
    <h1>CYBER TANK</h1>
    <p class="sub">ESP32-S3 · 1.54" 240×240 · 本地控制台</p>
  </div>
  <div class="card">
    <div class="seg">
      <button id="m0" class="segbtn" onclick="setMode(0)">鱼缸</button>
      <button id="m1" class="segbtn" onclick="setMode(1)">时间天气</button>
      <button id="m2" class="segbtn" onclick="setMode(2)">烟花</button>
      <button id="m3" class="segbtn" onclick="setMode(3)">GIF</button>
      <button id="m4" class="segbtn" onclick="setMode(4)">图片</button>
      <button id="m5" class="segbtn" onclick="setMode(5)">自定义</button>
    </div>
  </div>
  <div class="card previewCard" id="previewCard">
    <div class="lochead"><span>实时预览</span><b id="previewState">连接中…</b></div>
    <canvas id="preview" width="120" height="120"></canvas>
    <p class="hint">预览约 2 帧/秒；切到后台会自动暂停。</p>
  </div>
  <div class="card" id="customCard">
    <div class="lochead"><span>自定义</span><b id="customState">检查中…</b></div>
    <canvas id="drawCanvas" width="240" height="240"></canvas>
    <div class="drawTools">
      <button class="toolbtn" id="undoBtn" onclick="undoStroke()">撤回</button>
      <button class="toolbtn" id="customClearBtn" onclick="clearCustom()">一键清空</button>
      <button class="toolbtn" id="customUploadBtn" onclick="uploadCustom()">上传</button>
    </div>
    <p class="hint">在手机屏幕上写，支持多笔。只能保存一张；要换新的，先点“一键清空”。</p>
  </div>
  <div class="card" id="feedCard">
    <button class="action" onclick="feed()">投喂鱼食</button>
  </div>
  <div class="card" id="locCard">
    <div class="lochead"><span>天气定位</span><b id="locName">--</b></div>
    <button class="provincebtn" onclick="setProvince()">重新定位省份（IP）</button>
    <p class="hint">省份由当前公网 IP 自动识别；已关闭城市查询。</p>
  </div>
  <div class="card" id="gifCard">
    <div class="lochead"><span>GIF</span><b id="gifState">检查中…</b></div>
    <div id="gifUploadWrap">
      <input id="gifFile" type="file" accept="image/gif">
      <button class="provincebtn" onclick="uploadGif()">上传 GIF</button>
    </div>
    <button id="gifDelete" class="danger" onclick="deleteGif()" style="display:none">删除当前 GIF</button>
    <p class="hint">只能保存一个 GIF；要换新的，先删除当前。只支持 240×240 以内、4MB 以内的 GIF。</p>
  </div>
  <div class="card" id="imageCard">
    <div class="lochead"><span>图片</span><b id="imageState">检查中…</b></div>
    <div id="imageUploadWrap">
      <input id="imageFile" type="file" accept="image/jpeg,image/png">
      <button class="provincebtn" onclick="uploadImage()">上传图片</button>
    </div>
    <button id="imageDelete" class="danger" onclick="deleteImage()" style="display:none">删除当前图片</button>
    <p class="hint">只能保存一张；支持 JPG/PNG，最大 4MB、2048×2048，会自动缩放到 240×240。</p>
  </div>
  <div class="card" id="rotateCard">
    <div class="lochead"><span>旋转镜像</span><b id="rotationState">0°</b></div>
    <div class="rotateTools">
      <button class="toolbtn" id="rot0" onclick="setRotation(0)">0°</button>
      <button class="toolbtn" id="rot1" onclick="setRotation(1)">90°</button>
      <button class="toolbtn" id="rot2" onclick="setRotation(2)">180°</button>
      <button class="toolbtn" id="rot3" onclick="setRotation(3)">270°</button>
    </div>
    <button class="toolbtn" id="mirrorBtn" onclick="toggleMirror()" style="margin-top:8px">镜像：关</button>
    <p class="hint">只作用于显示屏；手机实时预览不跟随旋转或镜像。</p>
  </div>
  <p class="footer"><span class="dot"></span><span id="mem">连接中</span> · 自动刷新</p>
</div>
<div id="toast"></div>
<script>
const $=id=>document.getElementById(id);
let toastTimer;
let gifUploading=false;
let imageUploading=false;
let customUploading=false;
let previewBusy=false;
let previewImageData=null;
let previewActive=true;
let customExists=false;
let customStrokes=false;
let savedCustomImage=null;
let customImageRequested=false;
let customImageError=false;
let pageCustomMode=false;
let pageModeId=0;
let rotation=0;
let mirror=false;
let customReplayActive=false;
let customReplayToken=0;
let customReplayTimer=null;
let customReplayWaitTimer=null;
let customReplayStrokes=null;
let customReplayStrokeIndex=0;
let customReplayPointIndex=0;
let customReplayPrev=null;
let drawing=false;
let currentStroke=null;
let strokes=[];
const dcanvas=$('drawCanvas');
const dctx=dcanvas.getContext('2d');
const CUSTOM_MAX_POINTS=10000;

function toast(t){const e=$('toast');e.textContent=t;e.classList.add('show');clearTimeout(toastTimer);toastTimer=setTimeout(()=>e.classList.remove('show'),1800)}
async function feed(){try{const r=await fetch('/api/feed',{method:'POST'});const j=await r.json();toast(j.fed?('已投喂 '+j.fed+' 颗鱼食'):'水里鱼食太多了，等一下')}catch(e){toast('连接失败')}}
async function setMode(m){try{const r=await fetch('/api/mode?m='+m,{cache:'no-store'});const j=await r.json();toast('已切换到 '+j.mode);refresh()}catch(e){toast('切换失败')}}
function applyRotation(){
  $('rotationState').textContent=(rotation*90)+'°'+(mirror?' + 镜像':'');
  for(let i=0;i<4;i++)$('rot'+i).classList.toggle('on',rotation===i);
  const mb=$('mirrorBtn');if(mb){mb.textContent='镜像：'+(mirror?'开':'关');mb.classList.toggle('on',mirror)}
}
async function sendOrientation(r,m){try{const res=await fetch('/api/rotation?r='+r+'&m='+(m?1:0),{cache:'no-store'});const j=await res.json();if(!res.ok||!j.ok)throw 0;rotation=j.rotation;mirror=j.mirror===true;applyRotation();toast('屏幕方向已更新');refresh()}catch(e){toast('设置失败')}}
function setRotation(v){return sendOrientation(v,mirror)}
function toggleMirror(){return sendOrientation(rotation,!mirror)}
async function setProvince(){toast('正在按 IP 定位省份…');try{const r=await fetch('/api/location?mode=auto',{cache:'no-store'});const j=await r.json();if(!r.ok||!j.ok)throw 0;toast('定位：'+j.name);refresh()}catch(e){toast('IP 定位失败，保留当前地点');refresh()}}
function uploadGif(){const f=$('gifFile').files[0];if(!f){toast('请选择 GIF 文件');return}if(gifUploading)return;if(f.size>4*1024*1024){toast('GIF 超过 4MB，不能上传');return}gifUploading=true;const r=new FileReader();r.onload=()=>{const b=new Uint8Array(r.result);if(b.length<10){gifUploading=false;toast('不是有效 GIF');return}const sig=String.fromCharCode(b[0],b[1],b[2],b[3],b[4],b[5]);if(sig!=='GIF87a'&&sig!=='GIF89a'){gifUploading=false;toast('不是有效 GIF');return}const w=b[6]|(b[7]<<8),h=b[8]|(b[9]<<8);if(w>240||h>240){gifUploading=false;toast('GIF 尺寸是 '+w+'×'+h+'，超过 240×240，请先缩小再上传');return}startGifUpload(f)};r.onerror=()=>{gifUploading=false;toast('读取文件失败')};r.readAsArrayBuffer(f.slice(0,10))}
function startGifUpload(f){toast('上传中…');const fd=new FormData();fd.append('file',f);const xhr=new XMLHttpRequest();xhr.open('POST','/api/gif/upload');xhr.timeout=60000;xhr.upload.onprogress=e=>{if(e.lengthComputable)$('gifState').textContent='上传中 '+Math.round(e.loaded/e.total*100)+'%'};xhr.onload=()=>{gifUploading=false;if(xhr.status===200){toast('GIF 已保存');$('gifFile').value='';refresh()}else{let e='上传失败';try{const j=JSON.parse(xhr.responseText);if(j.error)e=j.error}catch(_){}toast(e);refresh()}};xhr.onerror=()=>{gifUploading=false;toast('上传失败，检查连接');refresh()};xhr.ontimeout=()=>{gifUploading=false;toast('上传超时，请重试');refresh()};xhr.send(fd)}
async function deleteGif(){if(!confirm('删除当前 GIF？'))return;try{const r=await fetch('/api/gif/delete',{method:'POST',cache:'no-store'});const j=await r.json();if(!r.ok||!j.ok)throw 0;toast('已删除');refresh()}catch(e){toast('删除失败')}}
function uploadImage(){const f=$('imageFile').files[0];if(!f){toast('请选择图片');return}if(imageUploading)return;if(f.size>4*1024*1024){toast('图片超过 4MB，不能上传');return}if(f.type&&!/^image\/(jpeg|jpg|png)$/.test(f.type)){toast('只支持 JPG/PNG');return}imageUploading=true;const url=URL.createObjectURL(f);const img=new Image();img.onload=()=>{URL.revokeObjectURL(url);const w=img.naturalWidth,h=img.naturalHeight;if(w>2048||h>2048){imageUploading=false;toast('图片尺寸是 '+w+'×'+h+'，超过 2048×2048，请先缩小');return}startImageUpload(f)};img.onerror=()=>{URL.revokeObjectURL(url);imageUploading=false;toast('不是有效 JPG/PNG')};img.src=url}
function startImageUpload(f){toast('上传中…');const fd=new FormData();fd.append('file',f);const xhr=new XMLHttpRequest();xhr.open('POST','/api/image/upload');xhr.timeout=60000;xhr.upload.onprogress=e=>{if(e.lengthComputable)$('imageState').textContent='上传中 '+Math.round(e.loaded/e.total*100)+'%'};xhr.onload=()=>{imageUploading=false;if(xhr.status===200){toast('图片已保存');$('imageFile').value='';refresh()}else{let e='上传失败';try{const j=JSON.parse(xhr.responseText);if(j.error)e=j.error}catch(_){}toast(e);refresh()}};xhr.onerror=()=>{imageUploading=false;toast('上传失败，检查连接');refresh()};xhr.ontimeout=()=>{imageUploading=false;toast('上传超时，请重试');refresh()};xhr.send(fd)}
async function deleteImage(){if(!confirm('删除当前图片？'))return;try{const r=await fetch('/api/image/delete',{method:'POST',cache:'no-store'});const j=await r.json();if(!r.ok||!j.ok)throw 0;toast('已删除');refresh()}catch(e){toast('删除失败')}}
function customPos(e){const r=dcanvas.getBoundingClientRect();let x=(e.clientX-r.left)*240/r.width,y=(e.clientY-r.top)*240/r.height;x=Math.max(0,Math.min(240,x));y=Math.max(0,Math.min(240,y));return{x,y}}
function redrawCustom(){
  if(customReplayActive)return;
  dctx.fillStyle='#000';dctx.fillRect(0,0,240,240);
  dctx.strokeStyle='#eaffff';dctx.fillStyle='#eaffff';dctx.lineWidth=6;dctx.lineCap='round';dctx.lineJoin='round';
  if(!customExists||!savedCustomImage){
    for(const s of strokes){
      if(s.length===1){dctx.beginPath();dctx.arc(s[0].x,s[0].y,3,0,Math.PI*2);dctx.fill();}
      else{dctx.beginPath();dctx.moveTo(s[0].x,s[0].y);for(let i=1;i<s.length;i++)dctx.lineTo(s[i].x,s[i].y);dctx.stroke();}
    }
  }
  if(customExists){
    if(savedCustomImage){dctx.drawImage(savedCustomImage,0,0,240,240);}
    else if(strokes.length===0){
      dctx.fillStyle='#7e96a5';dctx.textAlign='center';dctx.font='16px sans-serif';
      dctx.fillText(customImageError?'读取画面失败':'正在读取自定义画面…',120,116);
      if(customImageError)dctx.fillText('点“一键清空”后重画',120,142);
      dctx.textAlign='left';
    }
  }
}
function loadSavedCustom(){
  if(!customExists||customImageRequested)return;
  customImageRequested=true;customImageError=false;
  const img=new Image();
  img.onload=()=>{savedCustomImage=img;customImageError=false;redrawCustom()};
  img.onerror=()=>{customImageRequested=false;customImageError=true;redrawCustom()};
  img.src='/api/custom/file?t='+Date.now();
}
function parseCustomReplay(buf){
  if(buf.byteLength<6)return null;
  const dv=new DataView(buf);
  if(dv.getUint8(0)!==0x43||dv.getUint8(1)!==0x54||dv.getUint8(2)!==0x44||dv.getUint8(3)!==0x31)return null;
  const count=dv.getUint16(4,true);
  if(count<1||count>1024)return null;
  let o=6,total=0;const out=[];
  for(let i=0;i<count;i++){
    if(o+2>buf.byteLength)return null;
    const pc=dv.getUint16(o,true);o+=2;
    if(total+pc>10000||o+pc*2>buf.byteLength)return null;
    const s=[];
    for(let j=0;j<pc;j++){s.push({x:dv.getUint8(o),y:dv.getUint8(o+1)});o+=2}
    out.push(s);total+=pc;
  }
  return o===buf.byteLength?out:null;
}
function stopPageCustomReplay(){
  customReplayToken++;
  if(customReplayTimer){clearTimeout(customReplayTimer);customReplayTimer=null}
  if(customReplayWaitTimer){clearTimeout(customReplayWaitTimer);customReplayWaitTimer=null}
  customReplayActive=false;customReplayStrokes=null;customReplayStrokeIndex=0;customReplayPointIndex=0;customReplayPrev=null;
}
function pageCustomReplayStep(token){
  if(token!==customReplayToken||!customReplayActive)return;
  if(customReplayStrokeIndex>=customReplayStrokes.length){
    customReplayActive=false;customReplayStrokes=null;customReplayTimer=null;
    if(savedCustomImage)redrawCustom();
    return;
  }
  const s=customReplayStrokes[customReplayStrokeIndex];
  if(customReplayPointIndex>=s.length){
    customReplayStrokeIndex++;customReplayPointIndex=0;customReplayPrev=null;
    customReplayTimer=setTimeout(()=>pageCustomReplayStep(token),150);
    return;
  }
  if(s.length===0){
    customReplayStrokeIndex++;customReplayPointIndex=0;customReplayPrev=null;
    customReplayTimer=setTimeout(()=>pageCustomReplayStep(token),150);
    return;
  }
  const p=s[customReplayPointIndex];
  if(customReplayPointIndex===0){
    dctx.fillStyle='#eaffff';dctx.beginPath();dctx.arc(p.x,p.y,3,0,Math.PI*2);dctx.fill();
  }else{
    dctx.strokeStyle='#eaffff';dctx.lineWidth=6;dctx.lineCap='round';dctx.lineJoin='round';
    dctx.beginPath();dctx.moveTo(customReplayPrev.x,customReplayPrev.y);dctx.lineTo(p.x,p.y);dctx.stroke();
  }
  customReplayPrev=p;customReplayPointIndex++;
  customReplayTimer=setTimeout(()=>pageCustomReplayStep(token),12);
}
function startPageCustomReplay(){
  if(!pageCustomMode||!customExists||!customStrokes)return;
  stopPageCustomReplay();
  const token=customReplayToken;
  customReplayActive=true;
  dctx.fillStyle='#000';dctx.fillRect(0,0,240,240);
  fetch('/api/custom/strokes',{cache:'no-store'}).then(r=>{if(!r.ok)throw 0;return r.arrayBuffer()}).then(buf=>{
    if(token!==customReplayToken||!customExists)return;
    const data=parseCustomReplay(buf);
    if(!data||!data.length){customReplayActive=false;if(savedCustomImage)redrawCustom();return}
    customReplayStrokes=data;customReplayStrokeIndex=0;customReplayPointIndex=0;customReplayPrev=null;
    customReplayWaitTimer=setTimeout(()=>{
      if(token!==customReplayToken)return;
      customReplayWaitTimer=null;
      pageCustomReplayStep(token);
    },1000);
  }).catch(()=>{
    if(token!==customReplayToken)return;
    customReplayActive=false;
    if(savedCustomImage)redrawCustom();
  });
}
function updateCustomTools(){
  const locked=customExists;
  dcanvas.style.pointerEvents=(locked||customUploading)?'none':'auto';
  dcanvas.style.opacity=customUploading?'.55':'1';
  $('undoBtn').disabled=locked||customUploading||strokes.length===0;
  $('customUploadBtn').disabled=locked||customUploading||strokes.length===0;
  $('customClearBtn').disabled=customUploading||(!customExists&&strokes.length===0);
}
function undoStroke(){if(customExists||customUploading||strokes.length===0)return;strokes.pop();redrawCustom();updateCustomTools()}
async function clearCustom(){
  if(customUploading)return;
  stopPageCustomReplay();
  if(customExists){
    try{toast('正在清空…');const r=await fetch('/api/custom/delete',{method:'POST',cache:'no-store'});const j=await r.json();if(!r.ok||!j.ok)throw 0;customExists=false;savedCustomImage=null;customImageRequested=false;customImageError=false;strokes=[];redrawCustom();updateCustomTools();toast('已清空');refresh()}catch(e){toast('清空失败')}
  }else{strokes=[];redrawCustom();updateCustomTools()}
}
function buildCustomStrokes(){
  const count=strokes.length;let total=0;for(const s of strokes)total+=s.length;
  const buf=new ArrayBuffer(6+count*2+total*2);const dv=new DataView(buf);
  dv.setUint8(0,0x43);dv.setUint8(1,0x54);dv.setUint8(2,0x44);dv.setUint8(3,0x31);dv.setUint16(4,count,true);
  let o=6;
  for(const s of strokes){
    dv.setUint16(o,s.length,true);o+=2;
    for(const p of s){dv.setUint8(o,Math.max(0,Math.min(239,Math.round(p.x))));o++;dv.setUint8(o,Math.max(0,Math.min(239,Math.round(p.y))));o++}
  }
  return new Blob([buf],{type:'application/octet-stream'});
}
function uploadCustom(){
  if(customExists||customUploading||strokes.length===0)return;
  let totalPoints=0;for(const s of strokes)totalPoints+=s.length;
  if(totalPoints>CUSTOM_MAX_POINTS){toast('笔画太多，请先清空重画');return}
  customUploading=true;updateCustomTools();toast('上传中…');
  const strokeBlob=buildCustomStrokes();
  dcanvas.toBlob(blob=>{
    if(!blob){customUploading=false;updateCustomTools();toast('生成图片失败');return}
    const fd=new FormData();fd.append('file',blob,'custom.png');fd.append('strokes',strokeBlob,'custom.strokes');
    const xhr=new XMLHttpRequest();xhr.open('POST','/api/custom/upload');xhr.timeout=60000;
    xhr.upload.onprogress=e=>{if(e.lengthComputable)$('customState').textContent='上传中 '+Math.round(e.loaded/e.total*100)+'%'};
    xhr.onload=()=>{customUploading=false;if(xhr.status===200){customExists=true;customStrokes=true;savedCustomImage=null;customImageRequested=false;customImageError=false;toast('已保存到显示屏');updateCustomTools();refresh();if(pageCustomMode)startPageCustomReplay()}else{let e='上传失败';try{const j=JSON.parse(xhr.responseText);if(j.error)e=j.error}catch(_){}toast(e);updateCustomTools();refresh()}};
    xhr.onerror=()=>{customUploading=false;toast('上传失败，检查连接');updateCustomTools();refresh()};
    xhr.ontimeout=()=>{customUploading=false;toast('上传超时，请重试');updateCustomTools();refresh()};
    xhr.send(fd);
  },'image/png');
}
dcanvas.addEventListener('pointerdown',e=>{
  if(customExists||customUploading||e.isPrimary===false)return;
  e.preventDefault();const p=customPos(e);drawing=true;currentStroke=[p];strokes.push(currentStroke);dcanvas.setPointerCapture(e.pointerId);redrawCustom();updateCustomTools();
});
dcanvas.addEventListener('pointermove',e=>{
  if(!drawing||!currentStroke)return;e.preventDefault();currentStroke.push(customPos(e));redrawCustom();
});
function endStroke(){drawing=false;currentStroke=null;updateCustomTools()}
dcanvas.addEventListener('pointerup',endStroke);
dcanvas.addEventListener('pointercancel',endStroke);
dcanvas.addEventListener('lostpointercapture',endStroke);
redrawCustom();updateCustomTools();applyRotation();
async function refreshPreview(){
  if(document.hidden||previewBusy||!previewActive||gifUploading||imageUploading||customUploading)return;
  previewBusy=true;
  try{
    const r=await fetch(location.protocol+'//'+location.hostname+':81/frame',{cache:'no-store'});
    if(!r.ok)throw 0;
    const size=parseInt(r.headers.get('X-Preview-Size')||'120',10)||120;
    const b=new Uint8Array(await r.arrayBuffer());
    if(b.length!==size*size*2)throw 0;
    const c=$('preview'),ctx=c.getContext('2d');
    if(c.width!==size||c.height!==size){c.width=size;c.height=size;previewImageData=null}
    if(!previewImageData)previewImageData=ctx.createImageData(size,size);
    const d=previewImageData.data;
    for(let i=0,j=0;i<size*size;i++,j+=2){
      const v=b[j]|(b[j+1]<<8);
      const k=i*4;
      d[k]=((v>>11)&31)*255/31|0;
      d[k+1]=((v>>5)&63)*255/63|0;
      d[k+2]=(v&31)*255/31|0;
      d[k+3]=255
    }
    ctx.putImageData(previewImageData,0,0);
    $('previewState').textContent='实时'
  }catch(e){$('previewState').textContent='预览离线'}
  previewBusy=false
}
async function refresh(){try{const r=await fetch('/api/status',{cache:'no-store'});if(!r.ok)throw 0;const j=await r.json();pageModeId=j.modeId;rotation=j.rotation||0;mirror=j.mirror===true;applyRotation();const wasPageCustomMode=pageCustomMode;pageCustomMode=j.modeId===5;if(j.modeId!==5)stopPageCustomReplay();$('locName').textContent=j.locName;$('mem').textContent='在线 · '+Math.round(j.heap/1024)+' KB 空闲';$('online').textContent='在线';$('feedCard').style.display=j.modeId===0?'block':'none';$('locCard').style.display=j.modeId===1?'block':'none';$('gifCard').style.display=j.modeId===3?'block':'none';$('imageCard').style.display=j.modeId===4?'block':'none';$('previewCard').style.display=j.modeId===5?'none':'block';previewActive=j.modeId!==5;$('customCard').style.display=j.modeId===5?'block':'none';if(!gifUploading){$('gifState').textContent=j.gifExists?('已保存 · '+Math.max(1,Math.round(j.gifSize/1024))+' KB'):'未上传';$('gifUploadWrap').style.display=j.gifExists?'none':'block';$('gifDelete').style.display=j.gifExists?'block':'none'}if(!imageUploading){$('imageState').textContent=j.imageExists?('已保存 · '+Math.max(1,Math.round(j.imageSize/1024))+' KB'):'未上传';$('imageUploadWrap').style.display=j.imageExists?'none':'block';$('imageDelete').style.display=j.imageExists?'block':'none'}if(!customUploading){const was=customExists;customExists=j.customExists;customStrokes=j.customStrokes===true;$('customState').textContent=customExists?('已保存 · '+Math.max(1,Math.round(j.customSize/1024))+' KB'):'未保存';if(customExists){if(!savedCustomImage&&!customImageRequested)loadSavedCustom()}else{savedCustomImage=null;customImageRequested=false;customImageError=false;stopPageCustomReplay()}if(!customStrokes&&customReplayActive)stopPageCustomReplay();if(pageCustomMode&&customExists&&customStrokes&&(!wasPageCustomMode||!was))startPageCustomReplay();if(!drawing&&was!==customExists)redrawCustom();updateCustomTools()}$('m0').classList.toggle('on',j.modeId===0);$('m1').classList.toggle('on',j.modeId===1);$('m2').classList.toggle('on',j.modeId===2);$('m3').classList.toggle('on',j.modeId===3);$('m4').classList.toggle('on',j.modeId===4);$('m5').classList.toggle('on',j.modeId===5)}catch(e){$('online').textContent='离线';$('mem').textContent='无法连接设备'}}
setInterval(refresh,3000);refresh();function previewTick(){refreshPreview().finally(()=>setTimeout(previewTick,500))}setTimeout(previewTick,500);refreshPreview();document.addEventListener('visibilitychange',()=>{if(!document.hidden)refreshPreview()});
</script>
</body>
</html>
)rawliteral";
