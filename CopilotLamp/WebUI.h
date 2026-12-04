#pragma once

#include <ESP8266WebServer.h>
#include <stdlib.h>
#include <string.h>

void processInputBuffer(char *inputBuffer, char *outputBuffer, bool generateOutput);
void restoreSettings();
void updateSets();

ESP8266WebServer webUI(ESP_HTTP_PORT);
static bool webUIRestartPending = false;
static uint32_t webUIRestartAt = 0U;

static const char WEB_UI_PAGE[] PROGMEM = R"rawliteral(
<!doctype html><html lang="ru"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#f3f6f3">
<title>CopilotLamp</title>
<style>
:root{color-scheme:light;--bg:#f3f6f3;--card:#fff;--text:#202720;--muted:#758078;--line:#e4e9e4;--green:#32a852;--green-dark:#258642;--red:#c34646}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--text);font:15px system-ui,-apple-system,"Segoe UI",sans-serif}
header{position:sticky;top:0;z-index:2;background:rgba(255,255,255,.96);border-bottom:1px solid var(--line);backdrop-filter:blur(8px)}
.head{max-width:980px;margin:auto;padding:12px 16px;display:flex;align-items:center;justify-content:space-between;gap:12px}
.brand{font-size:20px;font-weight:750}.brand small{display:block;color:var(--muted);font-size:12px;font-weight:400}
nav{display:flex;gap:6px}button,select,input{font:inherit}button,select,input[type=number]{border:1px solid var(--line);border-radius:8px;background:#fff;color:var(--text);padding:9px 11px}
button{cursor:pointer}button:active{transform:translateY(1px)}button.primary{background:var(--green);border-color:var(--green);color:white;font-weight:650}button.primary:hover{background:var(--green-dark)}
button.nav{border:0;background:transparent;color:var(--muted)}button.nav.active{background:#e8f5eb;color:var(--green-dark);font-weight:650}
button.danger{color:var(--red);border-color:#f1d8d8}.notice{max-width:980px;margin:10px auto 0;padding:0 16px;color:var(--muted);font-size:13px;min-height:18px}
main{max-width:980px;margin:12px auto 32px;padding:0 16px}.page[hidden]{display:none}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,340px),1fr));gap:14px;align-items:start}
.card{background:var(--card);border:1px solid var(--line);border-radius:13px;padding:16px;margin-bottom:14px;box-shadow:0 2px 8px rgba(28,45,32,.035)}
.card h2{font-size:17px;margin:0;font-weight:700}.cardhead,.row{display:flex;align-items:center;justify-content:space-between;gap:12px}
.row{margin:14px 0 7px}.muted{color:var(--muted);font-size:13px}.strong{font-weight:650}
select{width:100%;margin-top:7px}.range{width:100%;accent-color:var(--green);padding:0;margin:6px 0 12px}
.rangehead{display:flex;justify-content:space-between;align-items:center;margin-top:12px}.rangehead output{color:var(--muted)}
.effect-actions{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:8px;margin-top:8px}.effect-actions button{padding:9px 5px;line-height:1.2}
.fieldgrid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}.field label{display:block;color:var(--muted);font-size:13px;margin:8px 0 5px}
input[type=number]{width:100%}.switch{display:inline-flex;align-items:center;gap:9px;cursor:pointer;user-select:none}.switch input{position:absolute;opacity:0;width:1px;height:1px}.track{width:42px;height:24px;border-radius:20px;background:#d7ded8;position:relative;transition:.18s}
.track:after{content:"";position:absolute;left:3px;top:3px;width:18px;height:18px;border-radius:50%;background:#fff;box-shadow:0 1px 3px #0002;transition:.18s}
.switch input:checked+.track{background:var(--green)}.switch input:checked+.track:after{transform:translateX(18px)}.switch input:focus-visible+.track{outline:2px solid #222;outline-offset:2px}
.switchrow{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:9px 0;border-bottom:1px solid var(--line)}.switchrow:last-child{border-bottom:0}
.actions{display:flex;gap:8px;flex-wrap:wrap;margin-top:12px}.actions button{flex:1}
details{margin-top:12px;border-top:1px solid var(--line);padding-top:10px}summary{cursor:pointer;font-weight:600}.favtools{display:flex;gap:8px;margin:10px 0}.favlist{max-height:300px;overflow:auto;display:grid;grid-template-columns:repeat(auto-fill,minmax(155px,1fr));gap:3px}
.favlist label{display:flex;align-items:center;gap:7px;padding:5px;border-radius:6px;font-size:13px}.favlist label:hover{background:#f3f7f3}.favlist input{accent-color:var(--green)}
.statusbox{background:#f6f8f6;border:1px solid var(--line);border-radius:9px;padding:11px;margin:12px 0}.statusbox p{margin:4px 0}.statusdot{display:inline-block;width:8px;height:8px;border-radius:50%;background:#a7afa8;margin-right:6px}.statusdot.on{background:var(--green)}
.info{display:grid;grid-template-columns:120px 1fr;gap:8px;font-size:14px}.info dt{color:var(--muted)}.info dd{margin:0;overflow-wrap:anywhere}
.hint{font-size:12px;color:var(--muted);line-height:1.45;margin:10px 0 0}.count{color:var(--muted);font-size:12px;font-weight:400}
@media(max-width:520px){.head{padding:10px 12px}.brand{font-size:18px}main{padding:0 12px}.card{padding:14px}.notice{padding:0 12px}.actions button{min-width:calc(50% - 8px)}.effect-actions button{min-width:0}}
</style></head><body>
<header><div class="head"><div class="brand">CopilotLamp<small>веб-управление</small></div>
<nav><button class="nav active" data-page="lampPage">Лампа</button><button class="nav" data-page="settingsPage">Настройки</button></nav></div></header>
<div id="notice" class="notice">Подключение к лампе…</div>

<main id="lampPage" class="page">
<div class="grid">
<section class="card">
<div class="cardhead"><h2>Лампа</h2><label class="switch" aria-label="Питание"><input id="power" type="checkbox"><span class="track"></span></label></div>
<div class="rangehead"><label for="effect">Эффект</label></div><select id="effect"></select>
<div class="effect-actions"><button id="effectPrevious" aria-label="Предыдущий эффект">Предыдущий</button><button id="effectRandom">Случайный</button><button id="effectNext" aria-label="Следующий эффект">Следующий</button></div>
<div class="rangehead"><label for="brightness">Яркость</label><output id="brightnessValue"></output></div><input id="brightness" class="range" type="range" min="1" max="255">
<div class="rangehead"><label for="speed">Скорость</label><output id="speedValue"></output></div><input id="speed" class="range" type="range" min="1" max="255">
<div class="rangehead"><label for="scale">Масштаб</label><output id="scaleValue"></output></div><input id="scale" class="range" type="range" min="1" max="100">
</section>

<section class="card">
<div class="cardhead"><h2>Цикл эффектов</h2><label class="switch" aria-label="Цикл эффектов"><input id="cycleEnabled" type="checkbox"><span class="track"></span></label></div>
<div class="fieldgrid">
<div class="field"><label for="cycleInterval">Интервал, сек</label><input id="cycleInterval" type="number" min="1" max="65535"></div>
<div class="field"><label for="cycleDispersion">Случайный разброс, сек</label><input id="cycleDispersion" type="number" min="0" max="65535"></div>
</div>
<div class="switchrow"><span>Запоминать состояние после перезагрузки</span><label class="switch"><input id="cycleRemember" type="checkbox"><span class="track"></span></label></div>
<details><summary>Эффекты в цикле <span id="favoriteCount" class="count"></span></summary>
<div class="favtools"><button id="selectAll">Выбрать все</button><button id="clearAll">Снять выбор</button></div><div id="favoriteList" class="favlist"></div></details>
<div class="actions"><button id="cycleSave" class="primary">Применить цикл</button></div>
</section>

<section class="card">
<h2>Таймер выключения</h2><div class="fieldgrid">
<div class="field"><label for="minutes">Минуты</label><input id="minutes" type="number" min="1" max="255" value="30"></div>
<div class="field"><label>Состояние</label><div id="timerStatus" class="statusbox">Отключён</div></div></div>
<div class="actions"><button id="timerStart" class="primary">Запустить</button><button id="timerStop">Отключить</button></div>
</section>

<section class="card">
<div class="switchrow"><div><h2>Физическая кнопка</h2><div class="muted">Разрешить управление кнопкой на лампе</div></div>
<label class="switch" aria-label="Физическая кнопка"><input id="buttonEnabled" type="checkbox"><span class="track"></span></label></div>
</section>
</div>
</main>

<main id="settingsPage" class="page" hidden>
<div class="grid">
<section class="card"><h2>WiFi</h2>
<div id="wifiStatus" class="statusbox"><span class="statusdot"></span>Загрузка…</div>
<dl class="info"><dt>Сеть</dt><dd id="wifiSsid">—</dd><dt>Адрес</dt><dd id="wifiIp">—</dd></dl>
<div class="field"><label for="wifiMode">Режим работы</label><select id="wifiMode"><option value="0">Точка доступа</option><option value="1">Клиент через роутер</option></select></div>
<div class="actions"><button id="wifiApply" class="primary">Применить режим</button></div>
<p class="hint">Для подключения к новой сети запустите настройку роутера. Лампа перезагрузится и откроет WiFi Manager.</p>
<div class="actions"><button id="wifiSetup">Настроить новый роутер</button><button id="wifiReset" class="danger">Сбросить WiFi</button></div>
</section>

<section class="card"><h2>Сервис</h2>
<div class="statusbox"><p>IP адрес лампы: <strong id="serviceIp">—</strong></p><p class="muted">Порт веб-интерфейса: 80</p></div>
<div class="actions"><button id="resetEffects" class="danger">Сбросить эффекты</button><button id="restart">Перезагрузить</button></div>
<p class="hint">Сброс эффектов возвращает настройки к значениям по умолчанию. Настройки WiFi при этом сохраняются.</p>
</section>
</div>
</main>

<script>
const $=id=>document.getElementById(id);
let cycleDirty=false;
let favoritesDirty=false;
function notice(text,isError=false){$('notice').textContent=text;$('notice').style.color=isError?'#c34646':'';}
async function post(path,data={}){
  const response=await fetch(path,{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams(data)});
  let result={};
  try{result=await response.json();}catch(_){}
  if(!response.ok)throw new Error(result.error||('HTTP '+response.status));
  return result;
}
async function command(action,value){await post('/api/command',{action,value:String(value)});await refresh();}
async function moveEffect(direction){
  const select=$('effect'),count=select.options.length;
  if(!count)return;
  const nextIndex=(select.selectedIndex+direction+count)%count;
  await command('effect',select.options[nextIndex].value);
}
async function chooseRandomEffect(){
  const select=$('effect'),count=select.options.length;
  if(count<2)return;
  const currentIndex=select.selectedIndex;
  let nextIndex=Math.floor(Math.random()*(count-1));
  if(nextIndex>=currentIndex)nextIndex++;
  await command('effect',select.options[nextIndex].value);
}
function setSlider(id,value){const el=$(id);if(document.activeElement!==el)el.value=value;$(id+'Value').value=value;}
function favoriteMask(){return Array.from($('favoriteList').querySelectorAll('input')).map(el=>el.checked?'1':'0').join('');}
function favoriteCount(){const count=$('favoriteList').querySelectorAll('input:checked').length;$('favoriteCount').textContent='('+count+')';}
function showPage(id){document.querySelectorAll('.page').forEach(el=>el.hidden=el.id!==id);document.querySelectorAll('.nav').forEach(el=>el.classList.toggle('active',el.dataset.page===id));if(id==='settingsPage')refresh().catch(showError);}
function showError(error){notice('Ошибка связи: '+error.message,true);}
async function loadEffects(){
  const response=await fetch('/api/effects',{cache:'no-store'});if(!response.ok)throw new Error('Не удалось загрузить список эффектов');
  const text=await response.text();
  text.split(';').forEach(record=>{
    const match=record.trim().match(/^(\d+)\.\s*(.*?),/);if(!match)return;
    const id=Number(match[1]),name=match[2];
    const option=document.createElement('option');option.value=id;option.textContent=id+'. '+name;$('effect').appendChild(option);
    const label=document.createElement('label'),check=document.createElement('input'),caption=document.createElement('span');
    check.type='checkbox';check.value=id;caption.textContent=id+'. '+name;label.append(check,caption);$('favoriteList').appendChild(label);
  });
}
async function refresh(){
  const response=await fetch('/api/state',{cache:'no-store'});if(!response.ok)throw new Error('Не удалось получить состояние лампы');
  const state=await response.json();
  if(document.activeElement!==$('power'))$('power').checked=state.power;
  if(document.activeElement!==$('effect'))$('effect').value=state.effect;
  setSlider('brightness',state.brightness);setSlider('speed',state.speed);setSlider('scale',state.scale);
  if(!cycleDirty){
    $('cycleEnabled').checked=state.cycleEnabled;$('cycleInterval').value=state.cycleInterval;$('cycleDispersion').value=state.cycleDispersion;$('cycleRemember').checked=state.cycleRemember;
  }
  if(!favoritesDirty&&!document.activeElement.closest('#favoriteList'))state.favorites.forEach((value,index)=>{const checkbox=$('favoriteList').querySelector('input[value="'+index+'"]');if(checkbox)checkbox.checked=value;});
  favoriteCount();if(document.activeElement!==$('buttonEnabled'))$('buttonEnabled').checked=state.buttonEnabled;
  $('timerStatus').textContent=state.timerRunning?'Включён · около '+state.timerRemaining+' мин.':'Отключён';
  $('wifiStatus').innerHTML='<span class="statusdot '+(state.wifiConnected?'on':'')+'"></span>'+(state.wifiConnected?'Подключено':'Нет соединения');
  $('wifiSsid').textContent=state.ssid||'—';$('wifiIp').textContent=state.ip;$('serviceIp').textContent=state.ip;
  if(document.activeElement!==$('wifiMode'))$('wifiMode').value=state.wifiMode;
  notice('Подключено к лампе');
}
async function saveCycle(){
  await post('/api/cycle',{enabled:$('cycleEnabled').checked?'1':'0',interval:$('cycleInterval').value,dispersion:$('cycleDispersion').value,remember:$('cycleRemember').checked?'1':'0',favorites:favoriteMask()});
  cycleDirty=false;favoritesDirty=false;notice('Настройки цикла применены');await refresh();
}
document.querySelectorAll('.nav').forEach(button=>button.addEventListener('click',()=>showPage(button.dataset.page)));
$('power').addEventListener('change',()=>command('power',$('power').checked?'1':'0').catch(showError));
$('effect').addEventListener('change',event=>command('effect',event.target.value).catch(showError));
$('effectPrevious').addEventListener('click',()=>moveEffect(-1).catch(showError));
$('effectRandom').addEventListener('click',()=>chooseRandomEffect().catch(showError));
$('effectNext').addEventListener('click',()=>moveEffect(1).catch(showError));
['brightness','speed','scale'].forEach(id=>{$(id).addEventListener('input',()=>$(id+'Value').value=$(id).value);$(id).addEventListener('change',()=>command(id,$(id).value).catch(showError));});
$('favoriteList').addEventListener('change',()=>{favoritesDirty=true;favoriteCount();});
$('cycleEnabled').addEventListener('change',()=>{cycleDirty=true;});
['cycleInterval','cycleDispersion'].forEach(id=>$(id).addEventListener('input',()=>{cycleDirty=true;}));
$('cycleRemember').addEventListener('change',()=>{cycleDirty=true;});
$('selectAll').addEventListener('click',()=>{favoritesDirty=true;$('favoriteList').querySelectorAll('input').forEach(el=>el.checked=true);favoriteCount();});
$('clearAll').addEventListener('click',()=>{favoritesDirty=true;$('favoriteList').querySelectorAll('input').forEach(el=>el.checked=false);favoriteCount();});
$('cycleSave').addEventListener('click',()=>saveCycle().catch(showError));
$('buttonEnabled').addEventListener('change',async()=>{try{await post('/api/button',{enabled:$('buttonEnabled').checked?'1':'0'});notice('Состояние кнопки сохранено');await refresh();}catch(error){showError(error);}});
$('timerStart').addEventListener('click',async()=>{try{await post('/api/timer',{minutes:$('minutes').value});await refresh();}catch(error){showError(error);}});
$('timerStop').addEventListener('click',async()=>{try{await post('/api/timer',{minutes:'0'});await refresh();}catch(error){showError(error);}});
$('wifiApply').addEventListener('click',async()=>{try{const result=await post('/api/wifi',{action:'mode',mode:$('wifiMode').value});notice(result.restarting?'Режим WiFi сохранён, лампа перезагружается':'Этот режим уже активен');}catch(error){showError(error);}});
$('wifiSetup').addEventListener('click',async()=>{if(!confirm('Стереть сохранённую сеть и перезапустить лампу в режиме настройки роутера?'))return;try{await post('/api/wifi',{action:'setup'});notice('Лампа перезагружается в режиме настройки WiFi');}catch(error){showError(error);}});
$('wifiReset').addEventListener('click',async()=>{if(!confirm('Сбросить сохранённые настройки WiFi?'))return;try{await post('/api/wifi',{action:'reset'});notice('Настройки WiFi сброшены, лампа перезагружается');}catch(error){showError(error);}});
$('resetEffects').addEventListener('click',async()=>{if(!confirm('Сбросить настройки эффектов к значениям по умолчанию?'))return;try{await post('/api/service',{action:'resetEffects'});notice('Настройки эффектов сброшены');await refresh();}catch(error){showError(error);}});
$('restart').addEventListener('click',async()=>{if(!confirm('Перезагрузить лампу?'))return;try{await post('/api/service',{action:'restart'});notice('Лампа перезагружается');}catch(error){showError(error);}});
(async()=>{try{await loadEffects();await refresh();setInterval(()=>refresh().catch(showError),5000);}catch(error){showError(error);}})();
</script></body></html>
)rawliteral";

static void webUIHandleRoot()
{
  webUI.sendHeader("Cache-Control", "no-store, max-age=0");
  webUI.send_P(200, PSTR("text/html; charset=utf-8"), WEB_UI_PAGE);
}

static String webUIJsonEscape(const String& text)
{
  String escaped;
  escaped.reserve(text.length() + 2U);
  for (size_t i = 0; i < text.length(); i++)
  {
    const uint8_t c = static_cast<uint8_t>(text[i]);
    if (c == '"' || c == '\\')
    {
      escaped += '\\';
      escaped += static_cast<char>(c);
    }
    else if (c < 0x20U)
    {
      char encoded[7];
      snprintf(encoded, sizeof(encoded), "\\u%04x", c);
      escaped += encoded;
    }
    else
    {
      escaped += static_cast<char>(c);
    }
  }
  return escaped;
}

static void webUIHandleState()
{
  uint32_t remainingMinutes = 0U;
  if (TimerManager::TimerRunning && TimerManager::TimeToFire > millis())
  {
    remainingMinutes = (uint32_t)((TimerManager::TimeToFire - millis() + 59999ULL) / 60000ULL);
  }

  const IPAddress address = (espMode == 0U) ? WiFi.softAPIP() : WiFi.localIP();
  const String ip = address.toString();
  const String ssid = (espMode == 0U) ? String(AP_NAME) : WiFi.SSID();
  const bool wifiConnected = (espMode == 0U) ? address[0] != 0U : WiFi.status() == WL_CONNECTED;

  String body;
  body.reserve(700U + MODE_AMOUNT * 2U + ssid.length());
  body += F("{\"power\":");
  body += ONflag ? F("true") : F("false");
  body += F(",\"effect\":");
  body += String(currentMode);
  body += F(",\"brightness\":");
  body += String(modes[currentMode].Brightness);
  body += F(",\"speed\":");
  body += String(modes[currentMode].Speed);
  body += F(",\"scale\":");
  body += String(modes[currentMode].Scale);
  body += F(",\"timerRunning\":");
  body += TimerManager::TimerRunning ? F("true") : F("false");
  body += F(",\"timerRemaining\":");
  body += String(remainingMinutes);
  body += F(",\"buttonEnabled\":");
  body += buttonEnabled ? F("true") : F("false");
  body += F(",\"cycleEnabled\":");
  body += FavoritesManager::FavoritesRunning ? F("true") : F("false");
  body += F(",\"cycleInterval\":");
  body += String(FavoritesManager::Interval);
  body += F(",\"cycleDispersion\":");
  body += String(FavoritesManager::Dispersion);
  body += F(",\"cycleRemember\":");
  body += FavoritesManager::UseSavedFavoritesRunning ? F("true") : F("false");
  body += F(",\"wifiMode\":");
  body += String(espMode);
  body += F(",\"wifiConnected\":");
  body += wifiConnected ? F("true") : F("false");
  body += F(",\"ssid\":\"");
  body += webUIJsonEscape(ssid);
  body += F("\",\"ip\":\"");
  body += ip;
  body += F("\",\"favorites\":[");
  for (uint8_t i = 0; i < MODE_AMOUNT; i++)
  {
    if (i > 0U) body += ',';
    body += FavoritesManager::FavoriteModes[i] ? '1' : '0';
  }
  body += F("]}");
  webUI.sendHeader("Cache-Control", "no-store");
  webUI.send(200, "application/json; charset=utf-8", body);
}

static bool webUIParseNumber(const String& text, long minimum, long maximum, long& value)
{
  if (!text.length())
  {
    return false;
  }

  char* end = NULL;
  value = strtol(text.c_str(), &end, 10);
  return end != text.c_str() && *end == '\0' && value >= minimum && value <= maximum;
}

static void webUIHandleEffects()
{
  webUI.setContentLength(CONTENT_LENGTH_UNKNOWN);
  webUI.send(200, "text/plain; charset=utf-8", "");
  webUI.sendContent(efList_1);
  webUI.sendContent(efList_2);
  webUI.sendContent(efList_3);
  webUI.sendContent("");
}

static void webUIHandleCommand()
{
  if (!webUI.hasArg("action") || !webUI.hasArg("value"))
  {
    webUI.send(400, "application/json", "{\"error\":\"action and value are required\"}");
    return;
  }

  const String action = webUI.arg("action");
  const String text = webUI.arg("value");
  long value = 0;
  char command[MAX_UDP_BUFFER_SIZE] = {};

  if (action == "power")
  {
    if (text == "1")
    {
      strcpy_P(command, PSTR("P_ON"));
    }
    else if (text == "0")
    {
      strcpy_P(command, PSTR("P_OFF"));
    }
    else
    {
      webUI.send(400, "application/json", "{\"error\":\"power must be 0 or 1\"}");
      return;
    }
  }
  else
  {
    long minimum = 0;
    long maximum = 0;
    const char* prefix = NULL;

    if (action == "effect")
    {
      maximum = MODE_AMOUNT - 1;
      prefix = PSTR("EFF");
    }
    else if (action == "brightness")
    {
      minimum = 1;
      maximum = 255;
      prefix = PSTR("BRI");
    }
    else if (action == "speed")
    {
      minimum = 1;
      maximum = 255;
      prefix = PSTR("SPD");
    }
    else if (action == "scale")
    {
      minimum = 1;
      maximum = 100;
      prefix = PSTR("SCA");
    }
    else
    {
      webUI.send(400, "application/json", "{\"error\":\"unsupported action\"}");
      return;
    }

    if (!webUIParseNumber(text, minimum, maximum, value))
    {
      webUI.send(400, "application/json", "{\"error\":\"value is out of range\"}");
      return;
    }
    strcpy_P(command, prefix);
    snprintf(command + strlen(command), sizeof(command) - strlen(command), "%ld", value);
  }

  char response[MAX_UDP_BUFFER_SIZE] = {};
  processInputBuffer(command, response, true);
  webUI.send(200, "application/json", "{\"ok\":true}");
}

static void webUIHandleCycle()
{
  long enabled = 0;
  long interval = 0;
  long dispersion = 0;
  long remember = 0;
  if (!webUI.hasArg("enabled") ||
      !webUI.hasArg("interval") ||
      !webUI.hasArg("dispersion") ||
      !webUI.hasArg("remember") ||
      !webUI.hasArg("favorites") ||
      !webUIParseNumber(webUI.arg("enabled"), 0, 1, enabled) ||
      !webUIParseNumber(webUI.arg("interval"), 1, 65535, interval) ||
      !webUIParseNumber(webUI.arg("dispersion"), 0, 65535, dispersion) ||
      !webUIParseNumber(webUI.arg("remember"), 0, 1, remember))
  {
    webUI.send(400, "application/json", "{\"error\":\"invalid cycle settings\"}");
    return;
  }

  const String favoritesText = webUI.arg("favorites");
  if (favoritesText.length() != MODE_AMOUNT)
  {
    webUI.send(400, "application/json", "{\"error\":\"invalid favorites list\"}");
    return;
  }

  uint8_t favorites[MODE_AMOUNT];
  for (uint8_t i = 0; i < MODE_AMOUNT; i++)
  {
    const char value = favoritesText[i];
    if (value != '0' && value != '1')
    {
      webUI.send(400, "application/json", "{\"error\":\"invalid favorites list\"}");
      return;
    }
    favorites[i] = value == '1' ? 1U : 0U;
  }

  FavoritesManager::ConfigureFavorites((uint8_t)enabled, (uint16_t)interval,
                                       (uint16_t)dispersion, (uint8_t)remember, favorites);
  settChanged = true;
  eepromTimeout = millis();
  webUI.send(200, "application/json", "{\"ok\":true}");
}

static void webUIHandleButton()
{
  long enabled = 0;
  if (!webUI.hasArg("enabled") || !webUIParseNumber(webUI.arg("enabled"), 0, 1, enabled))
  {
    webUI.send(400, "application/json", "{\"error\":\"enabled must be 0 or 1\"}");
    return;
  }

  char command[8] = {};
  strcpy_P(command, enabled ? PSTR("BTN ON") : PSTR("BTN OFF"));
  char response[MAX_UDP_BUFFER_SIZE] = {};
  processInputBuffer(command, response, true);
  webUI.send(200, "application/json", "{\"ok\":true}");
}

static void webUIScheduleRestart()
{
  webUIRestartPending = true;
  webUIRestartAt = millis() + 700U;
}

static void webUIHandleWifi()
{
  if (!webUI.hasArg("action"))
  {
    webUI.send(400, "application/json", "{\"error\":\"action is required\"}");
    return;
  }

  const String action = webUI.arg("action");
  if (action == "mode")
  {
    long mode = 0;
    if (!webUI.hasArg("mode") || !webUIParseNumber(webUI.arg("mode"), 0, 1, mode))
    {
      webUI.send(400, "application/json", "{\"error\":\"mode must be 0 or 1\"}");
      return;
    }
    if (espMode == (uint8_t)mode)
    {
      webUI.send(200, "application/json", "{\"ok\":true,\"restarting\":false}");
      return;
    }
    espMode = (uint8_t)mode;
    EepromManager::SaveEspMode(&espMode);
  }
  else if (action == "reset")
  {
    wifiManager.resetSettings();
  }
  else if (action == "setup")
  {
    wifiManager.resetSettings();
    espMode = 1U;
    EepromManager::SaveEspMode(&espMode);
  }
  else
  {
    webUI.send(400, "application/json", "{\"error\":\"unsupported WiFi action\"}");
    return;
  }

  webUI.send(202, "application/json", "{\"ok\":true,\"restarting\":true}");
  webUIScheduleRestart();
}

static void webUIHandleService()
{
  if (!webUI.hasArg("action"))
  {
    webUI.send(400, "application/json", "{\"error\":\"action is required\"}");
    return;
  }

  const String action = webUI.arg("action");
  if (action == "resetEffects")
  {
    restoreSettings();
    updateSets();
    webUI.send(200, "application/json", "{\"ok\":true}");
  }
  else if (action == "restart")
  {
    webUI.send(202, "application/json", "{\"ok\":true,\"restarting\":true}");
    webUIScheduleRestart();
  }
  else
  {
    webUI.send(400, "application/json", "{\"error\":\"unsupported service action\"}");
  }
}

static void webUIHandleTimer()
{
  long minutes = 0;
  if (!webUI.hasArg("minutes") || !webUIParseNumber(webUI.arg("minutes"), 0, 255, minutes))
  {
    webUI.send(400, "application/json", "{\"error\":\"minutes must be between 0 and 255\"}");
    return;
  }

  if (minutes > 0 && !ONflag)
  {
    webUI.send(409, "application/json", "{\"error\":\"turn the lamp on before starting the timer\"}");
    return;
  }

  if (minutes == 0)
  {
    TimerManager::TimerRunning = false;
    TimerManager::TimerHasFired = false;
    TimerManager::TimeToFire = 0ULL;
  }
  else
  {
    TimerManager::TimerRunning = true;
    TimerManager::TimerHasFired = false;
    TimerManager::TimeToFire = millis() + (uint32_t)minutes * 60000UL;

    #if defined(BUTTON_CAN_SET_SLEEP_TIMER) && defined(ESP_USE_BUTTON)
    button_sleep_time = (uint8_t)minutes;
    EepromManager::Save_button_sleep_time(&button_sleep_time);
    #endif
  }

  webUI.send(200, "application/json", "{\"ok\":true}");
}

void webUISetup()
{
  webUI.on("/", HTTP_GET, webUIHandleRoot);
  webUI.on("/api/state", HTTP_GET, webUIHandleState);
  webUI.on("/api/effects", HTTP_GET, webUIHandleEffects);
  webUI.on("/api/command", HTTP_POST, webUIHandleCommand);
  webUI.on("/api/cycle", HTTP_POST, webUIHandleCycle);
  webUI.on("/api/button", HTTP_POST, webUIHandleButton);
  webUI.on("/api/wifi", HTTP_POST, webUIHandleWifi);
  webUI.on("/api/service", HTTP_POST, webUIHandleService);
  webUI.on("/api/timer", HTTP_POST, webUIHandleTimer);
  webUI.onNotFound([]() {
    webUI.send(404, "text/plain; charset=utf-8", "Not found");
  });
  webUI.begin();
}

void webUITick()
{
  webUI.handleClient();
  if (webUIRestartPending && (int32_t)(millis() - webUIRestartAt) >= 0)
  {
    ESP.restart();
  }
}
