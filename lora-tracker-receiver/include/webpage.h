// ============================================================
// webpage.h — LoRa Tracker Dashboard
// IndexedDB (7 días) + vista Ubicación/Recorrido + CARTO dark
// ============================================================
#ifndef WEBPAGE_H
#define WEBPAGE_H

const char WEBPAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1, shrink-to-fit=no">
<title>LoRa Tracker · Monitoreo de activos</title>
<link rel="stylesheet" href="https://stackpath.bootstrapcdn.com/bootstrap/4.3.1/css/bootstrap.min.css">
<link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0/css/all.min.css">
<link rel="stylesheet" href="https://unpkg.com/leaflet/dist/leaflet.css"/>
<link href="https://fonts.googleapis.com/css2?family=Poppins:wght@300;400;600;700&display=swap" rel="stylesheet">
<script src="https://unpkg.com/leaflet/dist/leaflet.js"></script>
<style>
  * { margin: 0; padding: 0; box-sizing: border-box; }
  body { font-family: 'Poppins', sans-serif; background: linear-gradient(135deg, #0b1a2a, #1d2f3f); min-height: 100vh; padding: 20px; color: #fff; }
  h1, h2, h3, h4, h5 { font-weight: 600; }
  .app-wrap { max-width: 1400px; margin: 0 auto; }
  .page-header { text-align: center; margin-bottom: 24px; }
  .page-header h1 { font-size: 1.8rem; letter-spacing: 0.5px; margin-bottom: 4px; }
  .page-header h1 i { color: #4facfe; margin-right: 8px; }
  .page-header p { color: rgba(255,255,255,0.55); font-size: 0.9rem; margin: 0; }
  .card { background: rgba(255,255,255,0.07); backdrop-filter: blur(4px); border: 1px solid rgba(255,255,255,0.15); border-radius: 24px; padding: 20px 18px; margin-bottom: 20px; box-shadow: 0 12px 30px rgba(0,0,0,0.5); transition: transform 0.25s; }
  .card:hover { transform: translateY(-3px); }
  .panel-accion { background: rgba(255,255,255,0.03); border-radius: 12px; padding: 12px 16px; margin-bottom: 14px; border-left: 3px solid #4facfe; }
  .panel-accion .titulo { font-weight: 600; color: #4facfe; font-size: 0.95rem; }
  .panel-accion .titulo i { margin-right: 6px; }
  .panel-accion p { color: rgba(255,255,255,0.55); font-size: 0.78rem; margin: 4px 0 0 0; }
  .status-row { display: flex; flex-wrap: wrap; gap: 12px; margin-bottom: 16px; }
  .status-pill { display: inline-flex; align-items: center; gap: 8px; background: rgba(79,172,254,0.15); border: 1px solid rgba(79,172,254,0.4); color: #4facfe; padding: 6px 14px; border-radius: 30px; font-size: 0.78rem; font-weight: 600; transition: 0.25s; }
  .status-pill .dot { width: 8px; height: 8px; border-radius: 50%; background: #2ed573; box-shadow: 0 0 8px #2ed573; animation: blink 1.4s infinite; }
  .status-pill.warn { background: rgba(255,165,0,0.15); border-color: rgba(255,165,0,0.4); color: #ffa500; }
  .status-pill.warn .dot { background: #ffa500; box-shadow: 0 0 8px #ffa500; }
  .status-pill.error { background: rgba(255,71,87,0.15); border-color: rgba(255,71,87,0.4); color: #ff4757; }
  .status-pill.error .dot { background: #ff4757; box-shadow: 0 0 8px #ff4757; }
  .status-pill.ok { background: rgba(46,213,115,0.15); border-color: rgba(46,213,115,0.4); color: #2ed573; }
  .status-pill.ok .dot { background: #2ed573; box-shadow: 0 0 8px #2ed573; }
  @keyframes blink { 0%,100% { opacity: 1; } 50% { opacity: 0.25; } }
  .stat-card { background: rgba(255,255,255,0.05); border-radius: 18px; padding: 16px 18px; border: 1px solid rgba(255,255,255,0.1); transition: 0.25s; }
  .stat-card:hover { border-color: rgba(79,172,254,0.4); background: rgba(79,172,254,0.08); }
  .stat-card .stat-key { font-size: 0.7rem; letter-spacing: 1.5px; text-transform: uppercase; color: rgba(255,255,255,0.5); font-weight: 600; margin-bottom: 4px; }
  .stat-card .stat-val { font-size: 1.6rem; font-weight: 700; color: #4facfe; line-height: 1.1; font-variant-numeric: tabular-nums; }
  .stat-card .stat-val.green { color: #2ed573; }
  .stat-card .stat-val.red { color: #ff4757; }
  .stat-card .stat-val.amber { color: #ffa500; }
  .stat-card .stat-sub { font-size: 0.72rem; color: rgba(255,255,255,0.4); margin-top: 2px; }
  #map { width: 100%; height: 460px; border-radius: 18px; overflow: hidden; border: 1px solid rgba(255,255,255,0.12); }
  @media (max-width: 768px) { #map { height: 320px; } }
  #log-area { max-height: 200px; overflow-y: auto; font-size: 0.78rem; line-height: 1.7; color: rgba(255,255,255,0.7); }
  #log-area::-webkit-scrollbar { width: 6px; }
  #log-area::-webkit-scrollbar-thumb { background: rgba(79,172,254,0.3); border-radius: 3px; }
  .log-line { border-left: 2px solid rgba(79,172,254,0.3); padding: 2px 0 2px 10px; margin-bottom: 2px; }
  .log-line .log-time { color: #4facfe; font-weight: 600; margin-right: 6px; }
  .signal-bars { display: flex; align-items: flex-end; gap: 4px; height: 32px; margin-top: 8px; }
  .signal-bars span { width: 12px; background: linear-gradient(180deg, #00c6fb, #005bea); border-radius: 3px; animation: sigpulse 2s ease-in-out infinite; transition: opacity 0.3s; }
  .signal-bars span:nth-child(1) { height: 30%; animation-delay: 0s; }
  .signal-bars span:nth-child(2) { height: 50%; animation-delay: .15s; }
  .signal-bars span:nth-child(3) { height: 70%; animation-delay: .3s; }
  .signal-bars span:nth-child(4) { height: 90%; animation-delay: .45s; }
  .signal-bars span:nth-child(5) { height: 100%; animation-delay: .6s; }
  @keyframes sigpulse { 0%,100% { opacity: 0.95; } 50% { opacity: 0.35; } }
  .coord-display { font-size: 1.3rem; font-weight: 700; color: #4facfe; font-variant-numeric: tabular-nums; letter-spacing: 0.5px; }
  .coord-label { font-size: 0.7rem; color: rgba(255,255,255,0.45); letter-spacing: 2px; text-transform: uppercase; font-weight: 600; }
  .leaflet-control-zoom { border: 1px solid rgba(255,255,255,0.15) !important; border-radius: 12px !important; overflow: hidden; box-shadow: 0 4px 12px rgba(0,0,0,0.4) !important; }
  .leaflet-control-zoom a { background: rgba(11,26,42,0.9) !important; color: #4facfe !important; border-bottom: 1px solid rgba(255,255,255,0.1) !important; width: 32px !important; height: 32px !important; line-height: 32px !important; font-weight: 600; }
  .leaflet-control-zoom a:hover { background: rgba(79,172,254,0.2) !important; }
  .leaflet-control-attribution { background: rgba(11,26,42,0.7) !important; color: rgba(255,255,255,0.4) !important; font-size: 10px !important; }
  .leaflet-control-attribution a { color: #4facfe !important; }
  .footer-info { margin-top: 20px; padding: 12px; text-align: center; font-size: 0.78rem; color: rgba(255,255,255,0.45); border-top: 1px solid rgba(255,255,255,0.05); }
  .footer-info i { margin-right: 5px; color: #4facfe; }

  /* ===== Botones de vista del mapa ===== */
  .map-controls { display: flex; gap: 8px; margin-bottom: 12px; flex-wrap: wrap; }
  .map-btn { background: rgba(255,255,255,0.06); border: 1px solid rgba(79,172,254,0.35); color: rgba(255,255,255,0.75); padding: 8px 14px; border-radius: 30px; font-size: 0.8rem; font-weight: 600; cursor: pointer; transition: 0.2s; display: inline-flex; align-items: center; gap: 6px; }
  .map-btn:hover { background: rgba(79,172,254,0.18); color: #fff; }
  .map-btn.active { background: rgba(79,172,254,0.25); border-color: #4facfe; color: #4facfe; box-shadow: 0 0 10px rgba(79,172,254,0.3); }
  .map-btn i { font-size: 0.85rem; }
</style>
</head>
<body>
<div class="app-wrap">
  <div class="page-header">
    <h1><i class="fas fa-satellite-dish"></i> LoRa Tracker</h1>
    <p>Monitoreo de activos en tiempo real · Hospital Metropolitano</p>
  </div>

  <div class="status-row justify-content-center">
    <span class="status-pill" id="pill-signal-container">
      <span class="dot" id="dot-signal"></span>
      <span id="pill-signal">SEÑAL LORA</span>
    </span>
    <span class="status-pill warn" id="pill-gps-container">
      <span class="dot" id="dot-gps"></span>
      <span id="pill-gps">ESPERANDO GPS</span>
    </span>
    <span class="status-pill error" id="pill-tx-container">
      <span class="dot" id="dot-tx"></span>
      <span id="pill-tx">TRANSMITIENDO</span>
    </span>
    <span class="status-pill" id="pill-time">
      <span class="dot" id="dot-time"></span>
      <span id="timestamp">--:--:--</span>
    </span>
  </div>

  <div class="row">
    <div class="col-6 col-md-3 mb-3">
      <div class="stat-card">
        <div class="stat-key"><i class="fas fa-map-pin"></i> Puntos</div>
        <div class="stat-val" id="stat-points">0</div>
        <div class="stat-sub">posiciones registradas</div>
      </div>
    </div>
    <div class="col-6 col-md-3 mb-3">
      <div class="stat-card">
        <div class="stat-key"><i class="fas fa-route"></i> Distancia</div>
        <div class="stat-val" id="stat-dist">0.0 <small style="font-size:0.8rem;">m</small></div>
        <div class="stat-sub">recorrido acumulado</div>
      </div>
    </div>
    <div class="col-6 col-md-3 mb-3">
      <div class="stat-card">
        <div class="stat-key"><i class="fas fa-clock"></i> Última act.</div>
        <div class="stat-val" id="stat-update" style="font-size:1.1rem;">---</div>
        <div class="stat-sub">timestamp del paquete</div>
      </div>
    </div>
    <div class="col-6 col-md-3 mb-3">
      <div class="stat-card">
        <div class="stat-key"><i class="fas fa-circle"></i> Estado</div>
        <div class="stat-val green" id="stat-status" style="font-size:1.1rem;">ONLINE</div>
        <div class="stat-sub">enlace LoRa</div>
      </div>
    </div>
  </div>

  <div class="row">
    <div class="col-lg-8 mb-3">
      <div class="card">
        <div class="panel-accion">
          <div class="titulo"><i class="fas fa-map"></i> Ubicación y recorrido</div>
          <p>Alterna entre seguir la posición actual o ver todo el recorrido guardado (7 días).</p>
        </div>
        <div class="map-controls">
          <button id="btn-current" class="map-btn active" title="Centrar en la ubicación actual">
            <i class="fas fa-location-dot"></i> Ubicación actual
          </button>
          <button id="btn-route" class="map-btn" title="Ver recorrido completo">
            <i class="fas fa-route"></i> Recorrido completo
          </button>
        </div>
        <div id="map"></div>
      </div>
    </div>
    <div class="col-lg-4 mb-3">
      <div class="card">
        <div class="panel-accion" style="border-left-color: #2ed573;">
          <div class="titulo"><i class="fas fa-crosshairs"></i> Coordenadas</div>
        </div>
        <div class="mb-2">
          <div class="coord-label">Latitud</div>
          <div class="coord-display" id="disp-lat">---.------</div>
        </div>
        <div>
          <div class="coord-label">Longitud</div>
          <div class="coord-display" id="disp-lon">---.------</div>
        </div>
      </div>
      <div class="card">
        <div class="panel-accion" style="border-left-color: #00c6fb;">
          <div class="titulo"><i class="fas fa-signal"></i> Señal LoRa</div>
        </div>
        <div class="signal-bars"><span></span><span></span><span></span><span></span><span></span></div>
        <div id="signal-sub" style="font-size:0.75rem;color:rgba(255,255,255,0.45);margin-top:8px;">915 MHz · esperando datos</div>
      </div>
      <div class="card">
        <div class="panel-accion" style="border-left-color: #ffa500;">
          <div class="titulo"><i class="fas fa-list"></i> Registro</div>
        </div>
        <div id="log-area"></div>
      </div>
    </div>
  </div>

  <div class="footer-info">
    <i class="fas fa-satellite-dish"></i> LoRa Tracker · ESP32 + RYLR998 + RYS352A
    <br>
    <i class="fas fa-info-circle"></i> Datos actualizados cada 1 segundo · Historial local de 7 días
  </div>
</div>

<script>
// ============================================================
// ===== ESTADO =====
// ============================================================
let lat = 28.6139, lon = 77.2090;
let pointCount = 0, totalDist = 0;
let prevLat = null, prevLon = null;
let lastSavedTs = 0;

// ============================================================
// ===== MAPA LEAFLET (CARTO dark con API key) =====
// ============================================================
const map_obj = L.map('map', { zoomControl: true }).setView([lat, lon], 17);

// Estilo oscuro (dark_all) con tu API key:
L.tileLayer('https://basemaps.cartocdn.com/rastertiles/dark_all/{z}/{x}/{y}.png?key=cb1_5ivj_1_af69e98dde44d035a746e6b7', {
  maxZoom: 19,
  attribution: '© OpenStreetMap · © CARTO'
}).addTo(map_obj);

const marker = L.circleMarker([lat, lon], { radius: 10, fillColor: '#4facfe', color: '#fff', weight: 2, opacity: 1, fillOpacity: 0.9 }).addTo(map_obj);
const polyline = L.polyline([], { color: '#4facfe', weight: 3, opacity: 0 }).addTo(map_obj); // Inicia invisible
let pathCoordinates = [];

// ============================================================
// ===== CONTROL DE VISTA DEL MAPA =====
// ============================================================
let mapMode = 'current'; // 'current' | 'route'

const btnCurrent = document.getElementById('btn-current');
const btnRoute   = document.getElementById('btn-route');

function setMapMode(mode) {
  mapMode = mode;
  btnCurrent.classList.toggle('active', mode === 'current');
  btnRoute.classList.toggle('active', mode === 'route');

  if (mode === 'current') {
    map_obj.setView([lat, lon], 17, { animate: true });
    polyline.setStyle({ opacity: 0 }); // Ocultar recorrido
    addLog('VISTA · Ubicación actual');
  } else {
    polyline.setStyle({ opacity: 0.7 }); // Mostrar recorrido
    if (pathCoordinates.length > 1) {
      map_obj.fitBounds(polyline.getBounds(), { padding: [30, 30], animate: true });
      addLog('VISTA · Recorrido completo (' + pathCoordinates.length + ' puntos)');
    } else {
      addLog('VISTA · Aún no hay recorrido suficiente');
      map_obj.setView([lat, lon], 17, { animate: true });
    }
  }
}

btnCurrent.addEventListener('click', () => setMapMode('current'));
btnRoute.addEventListener('click',   () => setMapMode('route'));

// ============================================================
// ===== HAVERSINE =====
// ============================================================
function haversine(lat1, lon1, lat2, lon2) {
  const R = 6371000;
  const dLat = (lat2 - lat1) * Math.PI / 180;
  const dLon = (lon2 - lon1) * Math.PI / 180;
  const a = Math.sin(dLat/2)**2 + Math.cos(lat1*Math.PI/180) * Math.cos(lat2*Math.PI/180) * Math.sin(dLon/2)**2;
  return R * 2 * Math.atan2(Math.sqrt(a), Math.sqrt(1-a));
}

// ============================================================
// ===== LOG =====
// ============================================================
const logLines = [];
function addLog(msg) {
  const t = new Date().toTimeString().split(' ')[0];
  logLines.unshift({ t, msg });
  if (logLines.length > 20) logLines.pop();
  document.getElementById('log-area').innerHTML = logLines.map(l =>
    '<div class="log-line"><span class="log-time">' + l.t + '</span>' + l.msg + '</div>').join('');
}

// ============================================================
// ===== TIMESTAMP =====
// ============================================================
setInterval(() => {
  document.getElementById('timestamp').textContent = new Date().toTimeString().split(' ')[0];
}, 1000);

// ============================================================
// ===== HELPERS: PÍLDORAS =====
// ============================================================
function setPillState(prefix, state) {
  const container = document.getElementById('pill-' + prefix + '-container');
  if (!container) return;
  container.classList.remove('warn', 'error', 'ok');
  if (state === 'warn')  container.classList.add('warn');
  if (state === 'error') container.classList.add('error');
  if (state === 'ok')    container.classList.add('ok');
}

// ============================================================
// ===== INDEXEDDB =====
// ============================================================
let db = null;
const DB_NAME = 'loraTrackerDB';
const DB_VERSION = 1;
const STORE = 'positions';
const RETENTION_MS = 7 * 24 * 60 * 60 * 1000; // 7 días

function openDB() {
  return new Promise((resolve, reject) => {
    const req = indexedDB.open(DB_NAME, DB_VERSION);
    req.onupgradeneeded = (e) => {
      const d = e.target.result;
      if (!d.objectStoreNames.contains(STORE)) {
        const store = d.createObjectStore(STORE, { keyPath: 'id', autoIncrement: true });
        store.createIndex('by_ts', 'ts', { unique: false });
      }
    };
    req.onsuccess = (e) => { db = e.target.result; resolve(db); };
    req.onerror = (e) => reject(e.target.error);
  });
}

function savePosition(lat, lon, rssi, snr) {
  return new Promise((resolve, reject) => {
    const tx = db.transaction(STORE, 'readwrite');
    const store = tx.objectStore(STORE);
    store.add({ lat, lon, rssi, snr, ts: Date.now() });
    tx.oncomplete = () => resolve();
    tx.onerror = (e) => reject(e.target.error);
  });
}

function cleanupOld() {
  return new Promise((resolve, reject) => {
    const cutoff = Date.now() - RETENTION_MS;
    const tx = db.transaction(STORE, 'readwrite');
    const store = tx.objectStore(STORE);
    const idx = store.index('by_ts');
    const range = IDBKeyRange.upperBound(cutoff);
    const req = idx.openCursor(range);
    req.onsuccess = (e) => {
      const cursor = e.target.result;
      if (cursor) { cursor.delete(); cursor.continue(); }
    };
    tx.oncomplete = () => resolve();
    tx.onerror = (e) => reject(e.target.error);
  });
}

function loadHistory() {
  return new Promise((resolve, reject) => {
    const tx = db.transaction(STORE, 'readonly');
    const store = tx.objectStore(STORE);
    const req = store.getAll();
    req.onsuccess = () => resolve(req.result);
    req.onerror = (e) => reject(e.target.error);
  });
}

// ============================================================
// ===== POLLING /gps =====
// ============================================================
async function updateGPS() {
  try {
    const res = await fetch('/gps', { cache: 'no-store' });
    const text = (await res.text()).trim();

    if (text === 'STALE' || text === 'WAIT') {
      document.getElementById('stat-status').textContent = 'NO SIGNAL';
      document.getElementById('stat-status').className = 'stat-val red';
      document.getElementById('pill-gps').textContent = 'SIN GPS';
      setPillState('gps', 'error');
      return;
    }

    const parts = text.split(',');
    if (parts.length >= 2) {
      const nLat = parseFloat(parts[0]);
      const nLon = parseFloat(parts[1]);

      const valid = !isNaN(nLat) && !isNaN(nLon) &&
        nLat >= -90 && nLat <= 90 && nLon >= -180 && nLon <= 180 &&
        !(nLat === 0 && nLon === 0);

      if (valid) {
        if (prevLat !== null) totalDist += haversine(prevLat, prevLon, nLat, nLon);

        const moved = (prevLat === null) ||
                      (Math.abs(nLat - prevLat) > 1e-6) ||
                      (Math.abs(nLon - prevLon) > 1e-6);
        const now = Date.now();
        const elapsed = now - lastSavedTs;

        prevLat = nLat; prevLon = nLon; lat = nLat; lon = nLon; pointCount++;

        document.getElementById('disp-lat').textContent = lat.toFixed(6);
        document.getElementById('disp-lon').textContent = lon.toFixed(6);
        document.getElementById('stat-points').textContent = pointCount;
        document.getElementById('stat-dist').innerHTML = totalDist.toFixed(1) + ' <small style="font-size:0.8rem;">m</small>';
        document.getElementById('stat-update').textContent = new Date().toTimeString().split(' ')[0];

        marker.setLatLng([lat, lon]);
        if (mapMode === 'current') {
          map_obj.panTo([lat, lon], { animate: true, duration: 0.4 });
        }
        pathCoordinates.push([lat, lon]);
        polyline.setLatLngs(pathCoordinates);

        document.getElementById('pill-gps').textContent = 'GPS LOCK';
        setPillState('gps', 'ok');
        document.getElementById('stat-status').textContent = 'ONLINE';
        document.getElementById('stat-status').className = 'stat-val green';

        addLog('POS · ' + lat.toFixed(5) + ', ' + lon.toFixed(5));

        // Guardado inteligente: solo si cambió o pasaron ≥5 s
        if (db && (moved || elapsed >= 5000)) {
          savePosition(lat, lon, 0, 0).then(() => { lastSavedTs = Date.now(); }).catch(e => {
            addLog('DB SAVE ERROR · ' + e.message);
          });
        }
      }
    }
  } catch (e) {
    document.getElementById('stat-status').textContent = 'NO SIGNAL';
    document.getElementById('stat-status').className = 'stat-val red';
    addLog('SEÑAL PERDIDA');
  }
}

// ============================================================
// ===== POLLING /status =====
// ============================================================
let prevPacketsOk = null;

async function updateStatusPills() {
  try {
    const res  = await fetch('/status', { cache: 'no-store' });
    const data = await res.json();

    // ---- SEÑAL LORA ----
    if (prevPacketsOk === null) {
      document.getElementById('pill-signal').textContent = 'SEÑAL LORA';
      setPillState('signal', 'warn');
    } else if (data.packetsOk > prevPacketsOk && data.ageMs < 10000) {
      document.getElementById('pill-signal').textContent = 'SEÑAL OK';
      setPillState('signal', 'ok');
    } else if (data.ageMs > 10000) {
      document.getElementById('pill-signal').textContent = 'SIN SEÑAL';
      setPillState('signal', 'error');
    } else {
      document.getElementById('pill-signal').textContent = 'SIN DATOS';
      setPillState('signal', 'warn');
    }
    prevPacketsOk = data.packetsOk;

    // ---- TRANSMITIENDO ----
    if (data.ageMs < 10000) {
      document.getElementById('pill-tx').textContent = 'TRANSMITIENDO';
      setPillState('tx', 'ok');
    } else if (data.ageMs < 30000) {
      document.getElementById('pill-tx').textContent = 'TRANSMISIÓN LENTA';
      setPillState('tx', 'warn');
    } else {
      document.getElementById('pill-tx').textContent = 'SIN TRANSMISIÓN';
      setPillState('tx', 'error');
    }

    // ---- RSSI / SNR ----
    const sigSub = document.getElementById('signal-sub');
    if (sigSub) {
      if (data.rssi !== 0) {
        sigSub.textContent = '915 MHz · RSSI ' + data.rssi + ' dBm · SNR ' + data.snr + ' dB';
        const bars = document.querySelectorAll('.signal-bars span');
        const level = data.rssi > -80 ? 5 : data.rssi > -95 ? 4 : data.rssi > -105 ? 3 : data.rssi > -115 ? 2 : 1;
        bars.forEach((b, i) => { b.style.opacity = i < level ? '1' : '0.2'; });
      } else {
        sigSub.textContent = '915 MHz · esperando datos';
        const bars = document.querySelectorAll('.signal-bars span');
        bars.forEach(b => { b.style.opacity = '0.2'; });
      }
    }
  } catch (e) {
    document.getElementById('pill-signal').textContent = 'ESP32 OFFLINE';
    setPillState('signal', 'error');
    document.getElementById('pill-tx').textContent = 'ESP32 OFFLINE';
    setPillState('tx', 'error');
    setPillState('gps', 'error');
  }
}

// ============================================================
// ===== INIT =====
// ============================================================
addLog('SISTEMA INICIADO');
addLog('ESPERANDO DATOS LoRa…');

// Abrir DB y cargar historial de 7 días
openDB()
  .then(() => loadHistory())
  .then((rows) => {
    rows.forEach(r => {
      if (prevLat !== null) totalDist += haversine(prevLat, prevLon, r.lat, r.lon);
      prevLat = r.lat; prevLon = r.lon;
      pathCoordinates.push([r.lat, r.lon]);
      pointCount++;
    });
    polyline.setLatLngs(pathCoordinates);
    if (pathCoordinates.length) {
      const last = pathCoordinates[pathCoordinates.length - 1];
      marker.setLatLng(last);
      lat = last[0]; lon = last[1];
      document.getElementById('disp-lat').textContent = lat.toFixed(6);
      document.getElementById('disp-lon').textContent = lon.toFixed(6);
      document.getElementById('stat-points').textContent = pointCount;
      document.getElementById('stat-dist').innerHTML = totalDist.toFixed(1) + ' <small style="font-size:0.8rem;">m</small>';
      map_obj.setView(last, 17);
    }
    addLog('HISTORIAL · ' + pointCount + ' puntos cargados (7 días)');
    lastSavedTs = Date.now();
    // Limpieza inicial + periódica cada hora
    cleanupOld().catch(e => addLog('DB CLEAN ERROR'));
    setInterval(() => cleanupOld().catch(e => addLog('DB CLEAN ERROR')), 60 * 60 * 1000);
  })
  .catch(e => addLog('DB ERROR · ' + e.message));

setInterval(updateGPS, 1000);
setInterval(updateStatusPills, 2000);
updateGPS();
updateStatusPills();
</script>
</body>
</html>
)rawliteral";

#endif