#include "AutoConnectIoT.h"

#if defined(ARDUINO_ARCH_ESP32)
  #include <WiFi.h>
  #include <WebServer.h>
  #include <DNSServer.h>
  #include <Preferences.h>
  static WebServer acServer(80);
  static Preferences acPrefs;
#elif defined(ESP8266)
  #include <ESP8266WiFi.h>
  #include <ESP8266WebServer.h>
  #include <DNSServer.h>
  #include <EEPROM.h>
  static ESP8266WebServer acServer(80);
#else
  #error "AutoConnectIoT 0.4.0 supports ESP32 and ESP8266 only."
#endif

static DNSServer acDns;
static const uint8_t AC_DNS_PORT = 53;
static const int AC_EEPROM_SIZE = 256;
static const char AC_MAGIC[4] = {'A','C','0','2'};

// The portal is embedded in flash so no external web hosting or filesystem is needed.
static const char AC_PAGE[] PROGMEM = R"ACHTML(
<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><meta name="theme-color" content="#14213d"><title>AutoConnectIoT | Device Setup</title>
<style>
:root{--navy:#14213d;--blue:#2563eb;--pale:#eff6ff;--ink:#172033;--muted:#64748b;--line:#e2e8f0;--bg:#f4f7fb;--green:#15803d}*{box-sizing:border-box}body{margin:0;background:var(--bg);font-family:Inter,system-ui,-apple-system,Segoe UI,Roboto,Arial,sans-serif;color:var(--ink)}.top{background:linear-gradient(120deg,#14213d,#244b86);color:white;padding:22px 18px 48px}.topinner{max-width:760px;margin:auto;display:flex;align-items:center;gap:13px}.mark{height:46px;width:46px;border-radius:14px;background:#ffffff20;display:grid;place-items:center;font-size:24px;font-weight:800}.brand{font-weight:750;font-size:19px;letter-spacing:.2px}.tag{font-size:12px;color:#dbeafe;margin-top:3px}.wrap{max-width:760px;margin:-30px auto 36px;padding:0 15px}.card{background:white;border:1px solid #e8edf5;border-radius:20px;box-shadow:0 12px 35px #14213d12;padding:22px}.status{display:flex;align-items:center;gap:10px;padding:13px 14px;border-radius:12px;background:#f8fafc;border:1px solid var(--line);font-size:13px;color:var(--muted);margin-bottom:22px}.dot{width:9px;height:9px;border-radius:50%;background:#f59e0b;flex:none}.dot.ok{background:#16a34a}.sectionhead{display:flex;justify-content:space-between;align-items:center;gap:10px;margin:18px 0 12px}.sectionhead h2{font-size:16px;margin:0}.hint{font-size:12px;color:var(--muted);line-height:1.5}.btn{border:0;border-radius:11px;padding:12px 16px;font-weight:700;font-size:13px;cursor:pointer}.btn.primary{background:var(--blue);color:white}.btn.light{background:var(--pale);color:#1d4ed8}.btn:disabled{opacity:.55;cursor:wait}.networklist{display:grid;gap:8px;margin-top:12px}.network{width:100%;display:flex;align-items:center;justify-content:space-between;gap:12px;padding:13px;border:1px solid var(--line);background:white;border-radius:12px;text-align:left;cursor:pointer;color:var(--ink)}.network:hover,.network.selected{border-color:#60a5fa;background:#f5f9ff}.netname{font-weight:650;font-size:14px;overflow-wrap:anywhere}.netmeta{font-size:11px;color:var(--muted);margin-top:4px}.signal{font-size:12px;color:var(--muted);white-space:nowrap}.empty{padding:18px;border:1px dashed #cbd5e1;border-radius:12px;text-align:center;color:var(--muted);font-size:13px;line-height:1.5}.field{margin-top:15px}.field label{display:block;font-size:13px;font-weight:650;margin-bottom:7px}.field input{width:100%;padding:13px 14px;border:1px solid #cbd5e1;border-radius:11px;font:inherit;font-size:14px;outline:none}.field input:focus{border-color:#60a5fa;box-shadow:0 0 0 3px #dbeafe}.actions{margin-top:18px}.actions .btn{width:100%;padding:14px}.message{min-height:22px;margin-top:12px;font-size:13px;color:#1d4ed8}.foot{text-align:center;color:#94a3b8;font-size:11px;padding:18px}.pill{font-size:10px;padding:4px 7px;border-radius:20px;background:#f1f5f9;color:#475569;margin-left:6px} .tabs{display:flex;gap:8px;margin:0 0 14px}.tab{flex:1;border:1px solid var(--line);border-radius:11px;padding:12px;background:white;color:var(--ink);font-weight:700;cursor:pointer}.tab.active{background:var(--blue);color:white;border-color:var(--blue)}.sensorgrid{display:grid;grid-template-columns:repeat(auto-fit,minmax(190px,1fr));gap:12px}.sensorcard{border:1px solid var(--line);border-radius:14px;padding:17px;background:#fff}.sensorname{font-size:13px;color:var(--muted);font-weight:650}.sensorvalue{font-size:30px;font-weight:800;margin:10px 0 4px;color:var(--navy);overflow-wrap:anywhere}.sensorstate{font-size:11px;color:var(--muted)}.sensorstate.ok{color:var(--green)}.dashmeta{font-size:12px;color:var(--muted);margin:8px 0 16px}.hidden{display:none!important}@media(min-width:600px){.card{padding:28px}.top{padding-bottom:58px}.wrap{margin-top:-36px}}
</style></head><body>
<header class="top"><div class="topinner"><div class="mark">A</div><div><div class="brand">AutoConnectIoT</div><div class="tag">Simple and secure device Wi-Fi setup</div></div></div></header>
<main class="wrap">
<div class="tabs"><button id="wifiTab" class="tab active" onclick="showPage('wifi')">Wi-Fi Setup</button><button id="sensorTab" class="tab" onclick="showPage('sensors')">Sensor Dashboard</button></div>
<div id="wifiPage"><section class="card">
<div class="status"><span id="dot" class="dot"></span><span id="status">Checking device status…</span></div>
<div class="sectionhead"><h2>1. Choose a Wi-Fi network</h2><button id="scanBtn" class="btn light" onclick="scanNetworks()">↻ Scan networks</button></div>
<p class="hint">The device scans nearby 2.4 GHz Wi-Fi networks. Select your network below, or enter its name manually.</p>
<div id="networks" class="networklist"><div class="empty">Tap “Scan networks” to find nearby Wi-Fi.</div></div>
<div class="sectionhead" style="margin-top:25px"><h2>2. Enter network password</h2></div>
<div class="field"><label for="ssid">Wi-Fi name (SSID)</label><input id="ssid" maxlength="32" autocomplete="off" placeholder="Select a network or type its name"></div>
<div class="field"><label for="password">Wi-Fi password</label><input id="password" type="password" maxlength="63" autocomplete="off" placeholder="Enter Wi-Fi password"></div>
<div class="actions"><button id="saveBtn" class="btn primary" onclick="saveNetwork()">Save and connect</button></div>
<div id="message" class="message" role="status"></div>
<div class="hint">If your phone hotspot does not appear, enable its 2.4 GHz compatibility option. ESP32 and ESP8266 cannot detect 5 GHz-only networks.</div>
</section></div>
<div id="sensorPage" class="hidden"><section class="card">
<div class="sectionhead"><h2>Live sensor readings</h2><span class="pill" id="refreshLabel">Refresh: 2s</span></div>
<div class="dashmeta" id="sensorSummary">Waiting for sensor data…</div>
<div id="sensorGrid" class="sensorgrid"><div class="empty">No sensors registered yet. Register sensors in your sketch and publish readings.</div></div>
<p class="hint" style="margin-top:16px">Readings update automatically. A sensor shows “Waiting for reading” until your sketch publishes a valid value.</p>
</section></div>
<div class="foot">Powered by AutoConnectIoT · Local device portal</div></main>
<script>
const $=id=>document.getElementById(id);
function esc(s){return String(s).replace(/[&<>\"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','\"':'&quot;',"'":'&#39;'}[c]));}
function signalLabel(r){if(r>=-55)return 'Excellent';if(r>=-67)return 'Good';if(r>=-75)return 'Fair';return 'Weak';}
async function scanNetworks(){const b=$('scanBtn'),box=$('networks');b.disabled=true;b.textContent='Scanning…';box.innerHTML='<div class="empty">Scanning nearby networks. This may take a few seconds…</div>';$('message').textContent='';try{const r=await fetch('/api/scan',{cache:'no-store'});const data=await r.json();if(!r.ok||!Array.isArray(data))throw new Error(data.error||'Scan request failed');box.innerHTML='';if(!data.length){box.innerHTML='<div class="empty">No visible 2.4 GHz networks found.<br>Try again, move closer to the router, or enter the SSID manually.</div>';return;}data.sort((a,b)=>b.rssi-a.rssi);data.forEach(n=>{const btn=document.createElement('button');btn.type='button';btn.className='network';const left=document.createElement('span');const name=document.createElement('span');name.className='netname';name.textContent=n.ssid||'(Hidden network)';const meta=document.createElement('div');meta.className='netmeta';meta.textContent=(n.secure?'Password protected':'Open network')+' · '+signalLabel(n.rssi);left.append(name,meta);const right=document.createElement('span');right.className='signal';right.textContent=n.rssi+' dBm';btn.append(left,right);btn.onclick=()=>{document.querySelectorAll('.network').forEach(x=>x.classList.remove('selected'));btn.classList.add('selected');$('ssid').value=n.ssid;};box.appendChild(btn);});$('message').textContent=data.length+' network(s) found.';}catch(e){box.innerHTML='<div class="empty">Could not complete Wi-Fi scan. Please try again.</div>';$('message').textContent=e.message;}finally{b.disabled=false;b.textContent='↻ Scan networks';}}
async function saveNetwork(){const ssid=$('ssid').value.trim(),password=$('password').value;if(!ssid){$('message').textContent='Please select or enter a Wi-Fi name.';return;}const b=$('saveBtn');b.disabled=true;$('message').textContent='Saving credentials and connecting…';try{const body=new URLSearchParams({ssid,password});const r=await fetch('/api/save',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});const j=await r.json();if(!r.ok)throw new Error(j.message||'Could not save credentials');$('message').textContent=j.message;}catch(e){$('message').textContent=e.message;}finally{b.disabled=false;}}
async function updateStatus(){try{const r=await fetch('/api/status',{cache:'no-store'});const j=await r.json();$('status').textContent=j.connected?'Connected to '+j.ssid+' · IP '+j.ip:'Not connected to a router yet';$('dot').className=j.connected?'dot ok':'dot';}catch(e){$('status').textContent='Device status unavailable';}}
function showPage(page){const wifi=page==='wifi';$('wifiPage').classList.toggle('hidden',!wifi);$('sensorPage').classList.toggle('hidden',wifi);$('wifiTab').classList.toggle('active',wifi);$('sensorTab').classList.toggle('active',!wifi);if(!wifi)loadSensors();}
function renderSensors(data){const grid=$('sensorGrid'),items=data.sensors||[];$('refreshLabel').textContent='Refresh: '+(data.refreshMs/1000)+'s';$('sensorSummary').textContent=items.length+' sensor(s) registered · Last update '+new Date().toLocaleTimeString();if(!items.length){grid.innerHTML='<div class="empty">No sensors registered. Use addSensor() in your sketch.</div>';return;}grid.innerHTML='';items.forEach(s=>{const card=document.createElement('article');card.className='sensorcard';const name=document.createElement('div');name.className='sensorname';name.textContent=s.label;const value=document.createElement('div');value.className='sensorvalue';value.textContent=s.valid?(Number(s.value).toFixed(2)+' '+s.unit):'--';const state=document.createElement('div');state.className='sensorstate '+(s.valid?'ok':'');state.textContent=s.valid?('Updated '+Math.max(0,Math.round(s.ageMs/1000))+'s ago'):'Waiting for reading';card.append(name,value,state);grid.append(card);});}
async function loadSensors(){try{const r=await fetch('/api/sensors',{cache:'no-store'});if(!r.ok)throw new Error('Sensor API unavailable');renderSensors(await r.json());}catch(e){$('sensorSummary').textContent=e.message;}}
updateStatus();setInterval(updateStatus,4000);setInterval(loadSensors,2000);
</script></body></html>
)ACHTML";

static String jsonEscape(const String& input) {
  String out; out.reserve(input.length()+8);
  for (size_t i=0;i<input.length();++i) {
    char c=input[i];
    if (c=='\\') out += "\\\\";
    else if (c=='\"') out += "\\\"";
    else if (c=='\n') out += "\\n";
    else if (c=='\r') out += "\\r";
    else if (c=='\t') out += "\\t";
    else if ((uint8_t)c >= 0x20) out += c;
  }
  return out;
}

AutoConnectIoT::AutoConnectIoT()
: _started(false), _portalStarted(false), _connectionPending(false),
  _connectStartedAt(0), _lastReconnectAt(0) {}

bool AutoConnectIoT::begin() { return begin(AutoConnectConfig()); }

bool AutoConnectIoT::begin(const AutoConnectConfig& config) {
  _config=config;
  if (_config.setupPassword.length()<8) {
    Serial.println(F("[AutoConnectIoT] ERROR: setupPassword must be at least 8 characters."));
    return false;
  }
#if defined(ARDUINO_ARCH_ESP32)
  WiFi.mode(WIFI_AP_STA);
  WiFi.setSleep(false);
  uint64_t mac=ESP.getEfuseMac();
  String suffix=String((uint32_t)(mac & 0xFFFFFF),HEX);
#elif defined(ESP8266)
  WiFi.mode(WIFI_AP_STA);
  String suffix=String(ESP.getChipId(),HEX);
#endif
  suffix.toUpperCase();
  _setupSSID=_config.setupSSIDPrefix+suffix;
  loadCredentials();
  _started=true;
  startPortal();
  if (_savedSSID.length()>0) startConnection(_savedSSID,_savedPassword);
  Serial.println();
  Serial.println(F("[AutoConnectIoT] Ready"));
  Serial.print(F("Setup SSID: ")); Serial.println(_setupSSID);
  Serial.print(F("Setup password: ")); Serial.println(_config.setupPassword);
  Serial.print(F("Portal URL: http://")); Serial.println(getSetupIP());
  return _portalStarted;
}

void AutoConnectIoT::loop() {
  if (!_started) return;
  if (_portalStarted) { acDns.processNextRequest(); acServer.handleClient(); }
  if (isConnected()) {
    _connectionPending=false; _connectStartedAt=0;
    if (!_config.keepPortalActive && _portalStarted) stopPortal();
  } else if (_connectionPending && millis()-_connectStartedAt >= _config.connectTimeoutMs) {
    Serial.println(F("[AutoConnectIoT] Connection attempt timed out."));
#if defined(ARDUINO_ARCH_ESP32)
    WiFi.disconnect(false,false);
#else
    WiFi.disconnect(false);
#endif
    _connectionPending=false; _connectStartedAt=0; _lastReconnectAt=millis();
  } else if (_config.autoReconnect && !_connectionPending && _savedSSID.length() &&
             millis()-_lastReconnectAt >= _config.reconnectIntervalMs) {
    startConnection(_savedSSID,_savedPassword);
  }
  if (!_portalStarted && _config.startPortalOnFailure && !isConnected()) startPortal();
}

bool AutoConnectIoT::isConnected() const { return WiFi.status()==WL_CONNECTED; }
String AutoConnectIoT::getSSID() const { return isConnected()?WiFi.SSID():String(); }
String AutoConnectIoT::getIP() const { return isConnected()?WiFi.localIP().toString():String(); }
String AutoConnectIoT::getSetupIP() const { return WiFi.softAPIP().toString(); }
String AutoConnectIoT::getSetupSSID() const { return _setupSSID; }

void AutoConnectIoT::loadCredentials() {
#if defined(ARDUINO_ARCH_ESP32)
  acPrefs.begin("autoconn",true); _savedSSID=acPrefs.getString("ssid",""); _savedPassword=acPrefs.getString("pass",""); acPrefs.end();
#else
  EEPROM.begin(AC_EEPROM_SIZE);
  char magic[4]; for(int i=0;i<4;i++) magic[i]=(char)EEPROM.read(i);
  if(memcmp(magic,AC_MAGIC,4)==0){
    char ssid[33]={0},pass[64]={0};
    for(int i=0;i<32;i++) ssid[i]=(char)EEPROM.read(4+i);
    for(int i=0;i<63;i++) pass[i]=(char)EEPROM.read(36+i);
    _savedSSID=String(ssid); _savedPassword=String(pass);
  }
  EEPROM.end();
#endif
}

void AutoConnectIoT::saveCredentials(const String& ssid,const String& password) {
  _savedSSID=ssid; _savedPassword=password;
#if defined(ARDUINO_ARCH_ESP32)
  acPrefs.begin("autoconn",false); acPrefs.putString("ssid",ssid); acPrefs.putString("pass",password); acPrefs.end();
#else
  EEPROM.begin(AC_EEPROM_SIZE);
  for(int i=0;i<AC_EEPROM_SIZE;i++) EEPROM.write(i,0);
  for(int i=0;i<4;i++) EEPROM.write(i,AC_MAGIC[i]);
  for(unsigned int i=0;i<ssid.length() && i<32;i++) EEPROM.write(4+i,ssid[i]);
  for(unsigned int i=0;i<password.length() && i<63;i++) EEPROM.write(36+i,password[i]);
  EEPROM.commit(); EEPROM.end();
#endif
}

void AutoConnectIoT::clearCredentials() {
  _savedSSID=""; _savedPassword="";
#if defined(ARDUINO_ARCH_ESP32)
  acPrefs.begin("autoconn",false); acPrefs.clear(); acPrefs.end();
#else
  EEPROM.begin(AC_EEPROM_SIZE); for(int i=0;i<AC_EEPROM_SIZE;i++) EEPROM.write(i,0); EEPROM.commit(); EEPROM.end();
#endif
}

void AutoConnectIoT::startConnection(const String& ssid,const String& password) {
  if(ssid.length()==0 || _connectionPending) return;
  Serial.print(F("[AutoConnectIoT] Starting connection to: ")); Serial.println(ssid);
#if defined(ARDUINO_ARCH_ESP32)
  WiFi.disconnect(false,false);
#else
  WiFi.disconnect(false);
#endif
  delay(80);
  WiFi.begin(ssid.c_str(),password.c_str());
  _connectionPending=true; _connectStartedAt=millis(); _lastReconnectAt=millis();
}

void AutoConnectIoT::startPortal() {
  if(_portalStarted) return;
  Serial.println(F("[AutoConnectIoT] Starting setup access point..."));
  bool ok=WiFi.softAP(_setupSSID.c_str(),_config.setupPassword.c_str(),1,false,4);
  if(!ok){Serial.println(F("[AutoConnectIoT] ERROR: softAP start failed."));return;}
  delay(250);
  IPAddress apIP=WiFi.softAPIP();
  Serial.print(F("[AutoConnectIoT] AP IP: ")); Serial.println(apIP);
  acDns.start(AC_DNS_PORT,"*",apIP);
  registerRoutes(); acServer.begin(); _portalStarted=true;
  Serial.println(F("[AutoConnectIoT] Web portal started."));
}

void AutoConnectIoT::stopPortal(){acServer.stop();acDns.stop();WiFi.softAPdisconnect(true);_portalStarted=false;}

void AutoConnectIoT::registerRoutes(){
  acServer.on("/",HTTP_GET,[this](){handleRoot();});
  acServer.on("/api/scan",HTTP_GET,[this](){handleScan();});
  acServer.on("/api/save",HTTP_POST,[this](){handleSave();});
  acServer.on("/api/status",HTTP_GET,[this](){handleStatus();});\n  acServer.on("/api/sensors",HTTP_GET,[this](){handleSensors();});
  // Compatibility with older portal clients.
  acServer.on("/scan",HTTP_GET,[this](){handleScan();});
  acServer.on("/save",HTTP_POST,[this](){handleSave();});
  acServer.on("/status",HTTP_GET,[this](){handleStatus();});
  acServer.onNotFound([this](){handleNotFound();});
}

void AutoConnectIoT::handleRoot(){
#if defined(ESP8266)
  acServer.send_P(200,"text/html",AC_PAGE);
#else
  acServer.send(200,"text/html",AC_PAGE);
#endif
}

void AutoConnectIoT::handleScan(){
  Serial.println(F("[AutoConnectIoT] Wi-Fi scan requested."));
  // Do not call WiFi.begin() again here. The station scan is performed while
  // AP+STA mode is active; this avoids repeatedly resetting the STA interface.
  int count=WiFi.scanNetworks(false,true);
  Serial.print(F("[AutoConnectIoT] Scan result: ")); Serial.println(count);
  if(count<0){
    String msg="{\"error\":\"Scan failed (code "+String(count)+"). Retry, or enter the SSID manually.\"}";
    acServer.send(503,"application/json",msg); WiFi.scanDelete(); return;
  }
  String json="["; json.reserve((size_t)count*100+4);
  for(int i=0;i<count;i++){
    if(i) json+=",";
    String ssid=WiFi.SSID(i);
#if defined(ARDUINO_ARCH_ESP32)
    bool secure=(WiFi.encryptionType(i)!=WIFI_AUTH_OPEN);
#else
    bool secure=(WiFi.encryptionType(i)!=ENC_TYPE_NONE);
#endif
    json+="{\"ssid\":\""+jsonEscape(ssid)+"\",\"rssi\":"+String(WiFi.RSSI(i))+",\"secure\":"+(secure?"true":"false")+"}";
  }
  json+="]"; acServer.send(200,"application/json",json); WiFi.scanDelete();
}

void AutoConnectIoT::handleSave(){
  String ssid=acServer.arg("ssid"); String password=acServer.arg("password");
  if(ssid.length()==0 || ssid.length()>32 || password.length()>63){
    acServer.send(400,"application/json","{\"message\":\"SSID must be 1-32 characters and password must be 0-63 characters.\"}"); return;
  }
  saveCredentials(ssid,password);
  _connectionPending=false; _connectStartedAt=0;
#if defined(ARDUINO_ARCH_ESP32)
  WiFi.disconnect(false,false);
#else
  WiFi.disconnect(false);
#endif
  delay(100); startConnection(_savedSSID,_savedPassword);
  acServer.send(200,"application/json","{\"message\":\"Wi-Fi details saved. The device is now connecting.\"}");
}

void AutoConnectIoT::handleStatus(){
  String json="{\"connected\":"; json+=(isConnected()?"true":"false");
  json+=",\"ssid\":\""+jsonEscape(getSSID())+"\",\"ip\":\""+getIP()+"\"}";
  acServer.send(200,"application/json",json);
}

void AutoConnectIoT::handleSensors(){
  String json="{\\"refreshMs\\":"+String(_dashboardRefreshMs)+",\\"sensors\\":[";
  bool first=true;
  for(uint8_t i=0;i<MAX_SENSORS;i++){
    if(!_sensors[i].used) continue;
    if(!first) json+=",";
    first=false;
    json+="{\\"id\\":\\""+jsonEscape(_sensors[i].id)+"\\",";
    json+="\\"label\\":\\""+jsonEscape(_sensors[i].label)+"\\",";
    json+="\\"unit\\":\\""+jsonEscape(_sensors[i].unit)+"\\",";
    json+="\\"valid\\":"+String(_sensors[i].valid?"true":"false")+",";
    json+="\\"value\\":"+String(_sensors[i].valid?_sensors[i].value:0.0f,2)+",";
    json+="\\"ageMs\\":"+String(millis()-_sensors[i].updatedAt)+"}";
  }
  json+="]}";
  acServer.sendHeader("Cache-Control","no-store");
  acServer.send(200,"application/json",json);
}

bool AutoConnectIoT::addSensor(const char* id,const char* label,const char* unit){
  if(!id || !label || !unit || !*id) return false;
  for(uint8_t i=0;i<MAX_SENSORS;i++){
    if(_sensors[i].used && _sensors[i].id==id) return true;
  }
  for(uint8_t i=0;i<MAX_SENSORS;i++){
    if(!_sensors[i].used){
      _sensors[i].id=id; _sensors[i].label=label; _sensors[i].unit=unit;
      _sensors[i].value=0; _sensors[i].valid=false; _sensors[i].updatedAt=0;
      _sensors[i].used=true; return true;
    }
  }
  return false;
}

bool AutoConnectIoT::updateSensor(const char* id,float value,bool valid){
  if(!id) return false;
  for(uint8_t i=0;i<MAX_SENSORS;i++){
    if(_sensors[i].used && _sensors[i].id==id){
      _sensors[i].value=value; _sensors[i].valid=valid; _sensors[i].updatedAt=millis();
      return true;
    }
  }
  return false;
}

void AutoConnectIoT::setDashboardRefreshMs(uint32_t intervalMs){
  if(intervalMs<500) intervalMs=500;
  if(intervalMs>60000) intervalMs=60000;
  _dashboardRefreshMs=intervalMs;
}

void AutoConnectIoT::handleNotFound(){
  acServer.sendHeader("Location",String("http://")+WiFi.softAPIP().toString()+"/",true);
  acServer.send(302,"text/plain","");
}

void AutoConnectIoT::resetSettings(){clearCredentials();_connectionPending=false;_connectStartedAt=0;
#if defined(ARDUINO_ARCH_ESP32)
  WiFi.disconnect(false,false);
#else
  WiFi.disconnect(false);
#endif
  if(_config.startPortalOnFailure && !_portalStarted) startPortal();
}
