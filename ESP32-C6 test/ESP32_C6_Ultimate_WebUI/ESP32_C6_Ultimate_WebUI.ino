/*
 * ESP32-C6 ULTIMATE WEB INTERFACE - PUSHING THE LIMITS!
 * 
 * Features:
 * - WebGL 3D rotating cube with real-time sensor data
 * - Particle system animation
 * - Real-time gauges and charts
 * - CSS 3D transforms and animations
 * - WebSocket for live updates (60fps target)
 * - Touch-friendly responsive UI
 * - Glassmorphism design
 * - Interactive controls with haptic feedback simulation
 */

#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>

// WiFi Credentials - HIER ANPASSEN!
const char* ssid = "test";
const char* password = "12345678";

WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

// Sensor simulation variables
float cpuTemp = 45.0;
float cpuLoad = 0.0;
float memUsage = 35.0;
float wifiStrength = -50.0;
unsigned long frameCount = 0;
unsigned long lastUpdate = 0;
float fps = 0;

// Animation variables
float animPhase = 0;
float particlePhase = 0;

// HTML/CSS/JS - Komprimiert und optimiert
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="de">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>ESP32-C6 ULTIMATE</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
:root{--primary:#00f5ff;--secondary:#ff00ff;--accent:#ffff00;--bg:#0a0a1a;--glass:rgba(255,255,255,0.05)}
body{font-family:'Segoe UI',sans-serif;background:var(--bg);color:#fff;overflow-x:hidden;min-height:100vh}
.bg-animation{position:fixed;top:0;left:0;width:100%;height:100%;z-index:-1;background:linear-gradient(135deg,#0a0a1a 0%,#1a0a2a 50%,#0a1a2a 100%)}
.particles{position:fixed;top:0;left:0;width:100%;height:100%;z-index:-1;pointer-events:none}
.particle{position:absolute;width:4px;height:4px;background:var(--primary);border-radius:50%;animation:float 15s infinite;opacity:0.6}
@keyframes float{0%,100%{transform:translateY(100vh) rotate(0deg);opacity:0}10%{opacity:0.6}90%{opacity:0.6}100%{transform:translateY(-100vh) rotate(720deg);opacity:0}}
header{padding:20px;text-align:center;background:var(--glass);backdrop-filter:blur(20px);border-bottom:1px solid rgba(255,255,255,0.1)}
h1{font-size:2.5em;background:linear-gradient(90deg,var(--primary),var(--secondary),var(--accent));-webkit-background-clip:text;-webkit-text-fill-color:transparent;animation:glow 3s ease-in-out infinite;text-shadow:0 0 30px rgba(0,245,255,0.5)}
@keyframes glow{0%,100%{filter:brightness(1)}50%{filter:brightness(1.3)}}
.stats-bar{display:flex;justify-content:center;gap:30px;padding:10px;flex-wrap:wrap}
.stat{font-size:0.9em;color:var(--primary)}
.container{display:grid;grid-template-columns:repeat(auto-fit,minmax(350px,1fr));gap:20px;padding:20px;max-width:1600px;margin:0 auto}
.card{background:var(--glass);backdrop-filter:blur(20px);border-radius:20px;padding:20px;border:1px solid rgba(255,255,255,0.1);transition:all 0.3s ease;position:relative;overflow:hidden}
.card::before{content:'';position:absolute;top:-50%;left:-50%;width:200%;height:200%;background:linear-gradient(45deg,transparent,rgba(0,245,255,0.03),transparent);transform:rotate(45deg);animation:shine 6s infinite}
@keyframes shine{0%{transform:translateX(-100%) rotate(45deg)}100%{transform:translateX(100%) rotate(45deg)}}
.card:hover{transform:translateY(-5px);box-shadow:0 20px 40px rgba(0,245,255,0.2);border-color:var(--primary)}
.card-title{font-size:1.2em;margin-bottom:15px;color:var(--primary);display:flex;align-items:center;gap:10px}
.card-title::before{content:'';width:8px;height:8px;background:var(--primary);border-radius:50%;animation:pulse 2s infinite}
@keyframes pulse{0%,100%{opacity:1;transform:scale(1)}50%{opacity:0.5;transform:scale(1.2)}}

/* 3D Canvas Container */
#canvas-container{width:100%;height:300px;position:relative;border-radius:15px;overflow:hidden;background:radial-gradient(circle,rgba(0,245,255,0.1) 0%,transparent 70%)}
#webgl-canvas{width:100%;height:100%;display:block}

/* Gauges */
.gauges{display:grid;grid-template-columns:repeat(2,1fr);gap:20px}
.gauge{position:relative;width:100%;padding-top:100%}
.gauge svg{position:absolute;top:0;left:0;width:100%;height:100%;transform:rotate(-90deg)}
.gauge-bg{fill:none;stroke:rgba(255,255,255,0.1);stroke-width:8}
.gauge-fill{fill:none;stroke-width:8;stroke-linecap:round;transition:stroke-dashoffset 0.5s ease}
.gauge-cpu{stroke:url(#cpuGrad)}
.gauge-mem{stroke:url(#memGrad)}
.gauge-temp{stroke:url(#tempGrad)}
.gauge-wifi{stroke:url(#wifiGrad)}
.gauge-value{position:absolute;top:50%;left:50%;transform:translate(-50%,-50%);text-align:center}
.gauge-value .num{font-size:2em;font-weight:bold}
.gauge-value .label{font-size:0.8em;opacity:0.7}

/* Chart */
#chart-container{width:100%;height:200px;position:relative}
#chart{width:100%;height:100%}

/* Controls */
.controls{display:flex;flex-direction:column;gap:15px}
.slider-group{display:flex;flex-direction:column;gap:5px}
.slider-group label{display:flex;justify-content:space-between}
input[type="range"]{-webkit-appearance:none;width:100%;height:8px;border-radius:4px;background:rgba(255,255,255,0.1);outline:none}
input[type="range"]::-webkit-slider-thumb{-webkit-appearance:none;width:20px;height:20px;border-radius:50%;background:linear-gradient(135deg,var(--primary),var(--secondary));cursor:pointer;box-shadow:0 0 20px var(--primary)}
.btn{padding:15px 30px;border:none;border-radius:10px;font-size:1em;cursor:pointer;transition:all 0.3s ease;position:relative;overflow:hidden}
.btn-primary{background:linear-gradient(135deg,var(--primary),var(--secondary));color:#000}
.btn-primary:hover{transform:scale(1.05);box-shadow:0 10px 30px rgba(0,245,255,0.4)}
.btn-glow{animation:btnGlow 2s infinite}
@keyframes btnGlow{0%,100%{box-shadow:0 0 20px var(--primary)}50%{box-shadow:0 0 40px var(--secondary)}}

/* 3D Card Effect */
.card-3d{transform-style:preserve-3d;perspective:1000px}
.card-3d:hover{transform:rotateY(5deg) rotateX(5deg)}

/* Live Data Grid */
.data-grid{display:grid;grid-template-columns:repeat(2,1fr);gap:10px}
.data-item{padding:15px;background:rgba(0,245,255,0.05);border-radius:10px;text-align:center;border:1px solid rgba(0,245,255,0.2)}
.data-item .value{font-size:1.5em;font-weight:bold;color:var(--primary)}
.data-item .label{font-size:0.8em;opacity:0.7}

/* Animated Background Orbs */
.orb{position:fixed;border-radius:50%;filter:blur(60px);opacity:0.3;z-index:-1;animation:orbFloat 20s infinite}
.orb1{width:400px;height:400px;background:var(--primary);top:10%;left:10%;animation-delay:0s}
.orb2{width:300px;height:300px;background:var(--secondary);top:60%;right:10%;animation-delay:-5s}
.orb3{width:350px;height:350px;background:var(--accent);bottom:10%;left:30%;animation-delay:-10s}
@keyframes orbFloat{0%,100%{transform:translate(0,0)}25%{transform:translate(50px,-50px)}50%{transform:translate(-30px,30px)}75%{transform:translate(-50px,-30px)}}

/* Matrix Rain Effect */
#matrix{position:fixed;top:0;left:0;width:100%;height:100%;z-index:-1;opacity:0.1;pointer-events:none}

/* Status Indicators */
.status-row{display:flex;gap:10px;flex-wrap:wrap}
.status-indicator{padding:8px 15px;border-radius:20px;font-size:0.8em;display:flex;align-items:center;gap:5px}
.status-online{background:rgba(0,255,100,0.2);color:#0f6}
.status-indicator::before{content:'';width:8px;height:8px;border-radius:50%;background:currentColor;animation:blink 1s infinite}
@keyframes blink{0%,100%{opacity:1}50%{opacity:0.3}}

/* Responsive */
@media(max-width:768px){
.container{grid-template-columns:1fr;padding:10px}
h1{font-size:1.8em}
.gauges{grid-template-columns:1fr 1fr}
}
</style>
</head>
<body>
<div class="bg-animation"></div>
<div class="orb orb1"></div>
<div class="orb orb2"></div>
<div class="orb orb3"></div>
<canvas id="matrix"></canvas>
<div class="particles" id="particles"></div>

<header>
<h1>⚡ ESP32-C6 ULTIMATE ⚡</h1>
<div class="stats-bar">
<span class="stat">🔄 FPS: <span id="fps">0</span></span>
<span class="stat">📡 WebSocket: <span id="ws-status">Verbinde...</span></span>
<span class="stat">⏱️ Uptime: <span id="uptime">0s</span></span>
<span class="stat">📊 Frames: <span id="frames">0</span></span>
</div>
</header>

<div class="container">
<!-- 3D WebGL Card -->
<div class="card card-3d">
<div class="card-title">🎮 3D WebGL Visualisierung</div>
<div id="canvas-container">
<canvas id="webgl-canvas"></canvas>
</div>
<div class="status-row" style="margin-top:15px">
<span class="status-indicator status-online">WebGL Aktiv</span>
<span class="status-indicator status-online">60 FPS Target</span>
</div>
</div>

<!-- Gauges Card -->
<div class="card">
<div class="card-title">📊 System Monitoring</div>
<svg style="position:absolute;width:0;height:0">
<defs>
<linearGradient id="cpuGrad" x1="0%" y1="0%" x2="100%" y2="0%">
<stop offset="0%" style="stop-color:#00f5ff"/>
<stop offset="100%" style="stop-color:#ff00ff"/>
</linearGradient>
<linearGradient id="memGrad" x1="0%" y1="0%" x2="100%" y2="0%">
<stop offset="0%" style="stop-color:#ff00ff"/>
<stop offset="100%" style="stop-color:#ffff00"/>
</linearGradient>
<linearGradient id="tempGrad" x1="0%" y1="0%" x2="100%" y2="0%">
<stop offset="0%" style="stop-color:#00ff00"/>
<stop offset="100%" style="stop-color:#ff0000"/>
</linearGradient>
<linearGradient id="wifiGrad" x1="0%" y1="0%" x2="100%" y2="0%">
<stop offset="0%" style="stop-color:#ffff00"/>
<stop offset="100%" style="stop-color:#00f5ff"/>
</linearGradient>
</defs>
</svg>
<div class="gauges">
<div class="gauge">
<svg viewBox="0 0 100 100">
<circle class="gauge-bg" cx="50" cy="50" r="40"/>
<circle class="gauge-fill gauge-cpu" cx="50" cy="50" r="40" id="cpu-gauge" stroke-dasharray="251.2" stroke-dashoffset="251.2"/>
</svg>
<div class="gauge-value"><span class="num" id="cpu-val">0</span>%<br><span class="label">CPU</span></div>
</div>
<div class="gauge">
<svg viewBox="0 0 100 100">
<circle class="gauge-bg" cx="50" cy="50" r="40"/>
<circle class="gauge-fill gauge-mem" cx="50" cy="50" r="40" id="mem-gauge" stroke-dasharray="251.2" stroke-dashoffset="251.2"/>
</svg>
<div class="gauge-value"><span class="num" id="mem-val">0</span>%<br><span class="label">RAM</span></div>
</div>
<div class="gauge">
<svg viewBox="0 0 100 100">
<circle class="gauge-bg" cx="50" cy="50" r="40"/>
<circle class="gauge-fill gauge-temp" cx="50" cy="50" r="40" id="temp-gauge" stroke-dasharray="251.2" stroke-dashoffset="251.2"/>
</svg>
<div class="gauge-value"><span class="num" id="temp-val">0</span>°C<br><span class="label">TEMP</span></div>
</div>
<div class="gauge">
<svg viewBox="0 0 100 100">
<circle class="gauge-bg" cx="50" cy="50" r="40"/>
<circle class="gauge-fill gauge-wifi" cx="50" cy="50" r="40" id="wifi-gauge" stroke-dasharray="251.2" stroke-dashoffset="251.2"/>
</svg>
<div class="gauge-value"><span class="num" id="wifi-val">0</span>dBm<br><span class="label">WiFi</span></div>
</div>
</div>
</div>

<!-- Live Chart -->
<div class="card">
<div class="card-title">📈 Echtzeit Daten</div>
<div id="chart-container">
<canvas id="chart"></canvas>
</div>
</div>

<!-- Controls -->
<div class="card">
<div class="card-title">🎛️ Steuerung</div>
<div class="controls">
<div class="slider-group">
<label>LED Helligkeit <span id="led-val">50</span>%</label>
<input type="range" id="led-slider" min="0" max="100" value="50">
</div>
<div class="slider-group">
<label>Animation Speed <span id="speed-val">50</span>%</label>
<input type="range" id="speed-slider" min="0" max="100" value="50">
</div>
<div class="slider-group">
<label>3D Rotation <span id="rot-val">50</span>%</label>
<input type="range" id="rot-slider" min="0" max="100" value="50">
</div>
<button class="btn btn-primary btn-glow" onclick="toggleEffect()">🌟 Effekt Umschalten</button>
<button class="btn btn-primary" onclick="resetAll()">🔄 Reset</button>
</div>
</div>

<!-- Data Grid -->
<div class="card">
<div class="card-title">📡 Live Telemetrie</div>
<div class="data-grid">
<div class="data-item"><div class="value" id="heap">0</div><div class="label">Free Heap (KB)</div></div>
<div class="data-item"><div class="value" id="rssi">0</div><div class="label">RSSI (dBm)</div></div>
<div class="data-item"><div class="value" id="packets">0</div><div class="label">Pakete/s</div></div>
<div class="data-item"><div class="value" id="latency">0</div><div class="label">Latenz (ms)</div></div>
</div>
</div>

<!-- Info Card -->
<div class="card">
<div class="card-title">ℹ️ System Info</div>
<div class="data-grid">
<div class="data-item"><div class="value">ESP32-C6</div><div class="label">Chip</div></div>
<div class="data-item"><div class="value">160 MHz</div><div class="label">CPU Freq</div></div>
<div class="data-item"><div class="value" id="ip">-</div><div class="label">IP Adresse</div></div>
<div class="data-item"><div class="value">WiFi 6</div><div class="label">Protokoll</div></div>
</div>
</div>
</div>

<script>
// WebSocket Connection
let ws;
let connected = false;
let frameCount = 0;
let lastFpsTime = Date.now();
let currentFps = 0;
let dataHistory = {cpu:[],mem:[],temp:[]};
const maxHistory = 50;
let effectMode = 0;
let animSpeed = 1;
let rotSpeed = 1;

function initWebSocket() {
  ws = new WebSocket('ws://' + location.hostname + ':81/');
  ws.onopen = () => {
    connected = true;
    document.getElementById('ws-status').textContent = 'Verbunden ✓';
    document.getElementById('ws-status').style.color = '#0f6';
  };
  ws.onclose = () => {
    connected = false;
    document.getElementById('ws-status').textContent = 'Getrennt ✗';
    document.getElementById('ws-status').style.color = '#f00';
    setTimeout(initWebSocket, 2000);
  };
  ws.onmessage = (e) => {
    try {
      const d = JSON.parse(e.data);
      updateUI(d);
    } catch(err) {}
  };
}

function updateUI(d) {
  frameCount++;
  const now = Date.now();
  if (now - lastFpsTime >= 1000) {
    currentFps = frameCount;
    frameCount = 0;
    lastFpsTime = now;
    document.getElementById('fps').textContent = currentFps;
  }
  
  document.getElementById('frames').textContent = d.frames || 0;
  document.getElementById('uptime').textContent = Math.floor((d.uptime||0)/1000) + 's';
  
  // Update Gauges
  updateGauge('cpu', d.cpu || 0);
  updateGauge('mem', d.mem || 0);
  updateGauge('temp', d.temp || 0, 100);
  updateGauge('wifi', Math.abs(d.wifi || -50), 100);
  
  document.getElementById('cpu-val').textContent = Math.round(d.cpu || 0);
  document.getElementById('mem-val').textContent = Math.round(d.mem || 0);
  document.getElementById('temp-val').textContent = Math.round(d.temp || 0);
  document.getElementById('wifi-val').textContent = Math.round(d.wifi || 0);
  
  // Update Data Grid
  document.getElementById('heap').textContent = Math.round((d.heap || 0) / 1024);
  document.getElementById('rssi').textContent = d.wifi || 0;
  document.getElementById('packets').textContent = d.pps || 0;
  document.getElementById('latency').textContent = d.latency || 0;
  document.getElementById('ip').textContent = d.ip || '-';
  
  // Update History
  dataHistory.cpu.push(d.cpu || 0);
  dataHistory.mem.push(d.mem || 0);
  dataHistory.temp.push(d.temp || 0);
  if (dataHistory.cpu.length > maxHistory) {
    dataHistory.cpu.shift();
    dataHistory.mem.shift();
    dataHistory.temp.shift();
  }
  
  // Update 3D with sensor data
  if (cube) {
    cube.sensorData = {cpu: d.cpu, mem: d.mem, temp: d.temp};
  }
}

function updateGauge(id, value, max = 100) {
  const gauge = document.getElementById(id + '-gauge');
  const circumference = 251.2;
  const offset = circumference - (value / max) * circumference;
  gauge.style.strokeDashoffset = offset;
}

// WebGL 3D Cube
let gl, cube, program;

function initWebGL() {
  const canvas = document.getElementById('webgl-canvas');
  gl = canvas.getContext('webgl') || canvas.getContext('experimental-webgl');
  if (!gl) return;
  
  canvas.width = canvas.offsetWidth;
  canvas.height = canvas.offsetHeight;
  gl.viewport(0, 0, canvas.width, canvas.height);
  
  // Shaders
  const vsSource = `
    attribute vec4 aPos;
    attribute vec4 aColor;
    uniform mat4 uMVP;
    varying vec4 vColor;
    void main() {
      gl_Position = uMVP * aPos;
      vColor = aColor;
    }
  `;
  const fsSource = `
    precision mediump float;
    varying vec4 vColor;
    void main() {
      gl_FragColor = vColor;
    }
  `;
  
  const vs = gl.createShader(gl.VERTEX_SHADER);
  gl.shaderSource(vs, vsSource);
  gl.compileShader(vs);
  
  const fs = gl.createShader(gl.FRAGMENT_SHADER);
  gl.shaderSource(fs, fsSource);
  gl.compileShader(fs);
  
  program = gl.createProgram();
  gl.attachShader(program, vs);
  gl.attachShader(program, fs);
  gl.linkProgram(program);
  gl.useProgram(program);
  
  // Cube vertices with colors
  const vertices = new Float32Array([
    // Front face
    -1,-1, 1, 0,1,1,1,  1,-1, 1, 1,0,1,1,  1, 1, 1, 1,1,0,1, -1, 1, 1, 0,1,0,1,
    // Back face  
    -1,-1,-1, 1,0,0,1,  1,-1,-1, 0,1,0,1,  1, 1,-1, 0,0,1,1, -1, 1,-1, 1,1,0,1,
    // Top face
    -1, 1,-1, 1,0,1,1,  1, 1,-1, 0,1,1,1,  1, 1, 1, 1,1,0,1, -1, 1, 1, 0,1,0,1,
    // Bottom face
    -1,-1,-1, 0,0,1,1,  1,-1,-1, 1,0,0,1,  1,-1, 1, 0,1,1,1, -1,-1, 1, 1,1,1,1,
    // Right face
     1,-1,-1, 0,1,1,1,  1, 1,-1, 1,0,1,1,  1, 1, 1, 1,1,0,1,  1,-1, 1, 0,1,0,1,
    // Left face
    -1,-1,-1, 1,0,0,1, -1, 1,-1, 0,0,1,1, -1, 1, 1, 1,0,1,1, -1,-1, 1, 0,1,1,1
  ]);
  
  const indices = new Uint16Array([
    0,1,2, 0,2,3, 4,5,6, 4,6,7, 8,9,10, 8,10,11,
    12,13,14, 12,14,15, 16,17,18, 16,18,19, 20,21,22, 20,22,23
  ]);
  
  const vbo = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, vbo);
  gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);
  
  const ibo = gl.createBuffer();
  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, ibo);
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, indices, gl.STATIC_DRAW);
  
  const aPos = gl.getAttribLocation(program, 'aPos');
  const aColor = gl.getAttribLocation(program, 'aColor');
  
  gl.vertexAttribPointer(aPos, 3, gl.FLOAT, false, 28, 0);
  gl.enableVertexAttribArray(aPos);
  gl.vertexAttribPointer(aColor, 4, gl.FLOAT, false, 28, 12);
  gl.enableVertexAttribArray(aColor);
  
  gl.enable(gl.DEPTH_TEST);
  gl.clearColor(0, 0, 0, 0);
  
  cube = {
    rotation: {x: 0, y: 0, z: 0},
    sensorData: {cpu: 0, mem: 0, temp: 0}
  };
}

function mat4Perspective(fov, aspect, near, far) {
  const f = 1.0 / Math.tan(fov / 2);
  return new Float32Array([
    f/aspect, 0, 0, 0,
    0, f, 0, 0,
    0, 0, (far+near)/(near-far), -1,
    0, 0, (2*far*near)/(near-far), 0
  ]);
}

function mat4Multiply(a, b) {
  const r = new Float32Array(16);
  for (let i = 0; i < 4; i++) {
    for (let j = 0; j < 4; j++) {
      r[i*4+j] = a[i*4]*b[j] + a[i*4+1]*b[j+4] + a[i*4+2]*b[j+8] + a[i*4+3]*b[j+12];
    }
  }
  return r;
}

function mat4RotateX(m, a) {
  const c = Math.cos(a), s = Math.sin(a);
  const r = new Float32Array([1,0,0,0, 0,c,s,0, 0,-s,c,0, 0,0,0,1]);
  return mat4Multiply(m, r);
}

function mat4RotateY(m, a) {
  const c = Math.cos(a), s = Math.sin(a);
  const r = new Float32Array([c,0,-s,0, 0,1,0,0, s,0,c,0, 0,0,0,1]);
  return mat4Multiply(m, r);
}

function mat4RotateZ(m, a) {
  const c = Math.cos(a), s = Math.sin(a);
  const r = new Float32Array([c,s,0,0, -s,c,0,0, 0,0,1,0, 0,0,0,1]);
  return mat4Multiply(m, r);
}

function mat4Translate(m, x, y, z) {
  const t = new Float32Array([1,0,0,0, 0,1,0,0, 0,0,1,0, x,y,z,1]);
  return mat4Multiply(m, t);
}

function renderWebGL() {
  if (!gl || !cube) return;
  
  gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
  
  const canvas = document.getElementById('webgl-canvas');
  const aspect = canvas.width / canvas.height;
  
  // Update rotation based on sensor data
  cube.rotation.x += 0.01 * rotSpeed;
  cube.rotation.y += 0.015 * rotSpeed;
  cube.rotation.z += 0.005 * rotSpeed;
  
  // Scale based on CPU load
  const scale = 0.8 + (cube.sensorData.cpu / 200);
  
  let mvp = mat4Perspective(Math.PI/4, aspect, 0.1, 100);
  mvp = mat4Translate(mvp, 0, 0, -5);
  mvp = mat4RotateX(mvp, cube.rotation.x);
  mvp = mat4RotateY(mvp, cube.rotation.y);
  mvp = mat4RotateZ(mvp, cube.rotation.z);
  
  const uMVP = gl.getUniformLocation(program, 'uMVP');
  gl.uniformMatrix4fv(uMVP, false, mvp);
  
  gl.drawElements(gl.TRIANGLES, 36, gl.UNSIGNED_SHORT, 0);
}

// Chart
let chartCtx;

function initChart() {
  const canvas = document.getElementById('chart');
  canvas.width = canvas.offsetWidth;
  canvas.height = canvas.offsetHeight;
  chartCtx = canvas.getContext('2d');
}

function renderChart() {
  if (!chartCtx) return;
  const c = chartCtx;
  const w = c.canvas.width;
  const h = c.canvas.height;
  
  c.clearRect(0, 0, w, h);
  
  // Grid
  c.strokeStyle = 'rgba(255,255,255,0.1)';
  c.lineWidth = 1;
  for (let i = 0; i <= 4; i++) {
    const y = (h / 4) * i;
    c.beginPath();
    c.moveTo(0, y);
    c.lineTo(w, y);
    c.stroke();
  }
  
  // Draw lines
  const drawLine = (data, color) => {
    if (data.length < 2) return;
    c.strokeStyle = color;
    c.lineWidth = 2;
    c.beginPath();
    for (let i = 0; i < data.length; i++) {
      const x = (w / maxHistory) * i;
      const y = h - (data[i] / 100) * h;
      if (i === 0) c.moveTo(x, y);
      else c.lineTo(x, y);
    }
    c.stroke();
  };
  
  drawLine(dataHistory.cpu, '#00f5ff');
  drawLine(dataHistory.mem, '#ff00ff');
  drawLine(dataHistory.temp, '#ffff00');
}

// Matrix Rain
function initMatrix() {
  const canvas = document.getElementById('matrix');
  const ctx = canvas.getContext('2d');
  canvas.width = window.innerWidth;
  canvas.height = window.innerHeight;
  
  const chars = 'ESP32C6アイウエオカキクケコ01';
  const fontSize = 14;
  const cols = Math.floor(canvas.width / fontSize);
  const drops = Array(cols).fill(1);
  
  setInterval(() => {
    ctx.fillStyle = 'rgba(10,10,26,0.05)';
    ctx.fillRect(0, 0, canvas.width, canvas.height);
    ctx.fillStyle = '#0f5';
    ctx.font = fontSize + 'px monospace';
    
    for (let i = 0; i < drops.length; i++) {
      const char = chars[Math.floor(Math.random() * chars.length)];
      ctx.fillText(char, i * fontSize, drops[i] * fontSize);
      if (drops[i] * fontSize > canvas.height && Math.random() > 0.975) {
        drops[i] = 0;
      }
      drops[i]++;
    }
  }, 50);
}

// Particles
function initParticles() {
  const container = document.getElementById('particles');
  for (let i = 0; i < 30; i++) {
    const p = document.createElement('div');
    p.className = 'particle';
    p.style.left = Math.random() * 100 + '%';
    p.style.animationDelay = Math.random() * 15 + 's';
    p.style.animationDuration = (10 + Math.random() * 10) + 's';
    container.appendChild(p);
  }
}

// Controls
document.getElementById('led-slider').oninput = function() {
  document.getElementById('led-val').textContent = this.value;
  if (ws && connected) ws.send(JSON.stringify({led: this.value}));
};

document.getElementById('speed-slider').oninput = function() {
  document.getElementById('speed-val').textContent = this.value;
  animSpeed = this.value / 50;
};

document.getElementById('rot-slider').oninput = function() {
  document.getElementById('rot-val').textContent = this.value;
  rotSpeed = this.value / 50;
};

function toggleEffect() {
  effectMode = (effectMode + 1) % 3;
  if (ws && connected) ws.send(JSON.stringify({effect: effectMode}));
}

function resetAll() {
  document.getElementById('led-slider').value = 50;
  document.getElementById('speed-slider').value = 50;
  document.getElementById('rot-slider').value = 50;
  document.getElementById('led-val').textContent = 50;
  document.getElementById('speed-val').textContent = 50;
  document.getElementById('rot-val').textContent = 50;
  animSpeed = 1;
  rotSpeed = 1;
  if (ws && connected) ws.send(JSON.stringify({reset: true}));
}

// Animation Loop
function animate() {
  renderWebGL();
  renderChart();
  requestAnimationFrame(animate);
}

// Init
window.onload = () => {
  initWebSocket();
  initWebGL();
  initChart();
  initMatrix();
  initParticles();
  animate();
};

window.onresize = () => {
  const canvas = document.getElementById('webgl-canvas');
  canvas.width = canvas.offsetWidth;
  canvas.height = canvas.offsetHeight;
  if (gl) gl.viewport(0, 0, canvas.width, canvas.height);
  
  initChart();
};
</script>
</body>
</html>
)rawliteral";

void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  switch(type) {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Disconnected!\n", num);
      break;
    case WStype_CONNECTED:
      {
        IPAddress ip = webSocket.remoteIP(num);
        Serial.printf("[%u] Connected from %s\n", num, ip.toString().c_str());
      }
      break;
    case WStype_TEXT:
      {
        // Parse incoming JSON
        StaticJsonDocument<256> doc;
        DeserializationError error = deserializeJson(doc, payload);
        if (!error) {
          if (doc.containsKey("led")) {
            int ledVal = doc["led"];
            // Hier LED PWM setzen
            Serial.printf("LED: %d%%\n", ledVal);
          }
          if (doc.containsKey("effect")) {
            int effect = doc["effect"];
            Serial.printf("Effect Mode: %d\n", effect);
          }
          if (doc.containsKey("reset")) {
            Serial.println("Reset requested");
          }
        }
      }
      break;
  }
}

void handleRoot() {
  server.send_P(200, "text/html", index_html);
}

void setup() {
  Serial.begin(115200);
  Serial.println("\n\n🚀 ESP32-C6 ULTIMATE WEB INTERFACE");
  Serial.println("====================================");
  
  // Connect to WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  Serial.print("Verbinde mit WiFi");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✓ WiFi verbunden!");
    Serial.print("IP Adresse: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal Stärke: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    Serial.println("\n✗ WiFi Verbindung fehlgeschlagen!");
    // Starte im AP Modus als Fallback
    WiFi.mode(WIFI_AP);
    WiFi.softAP("ESP32-C6-Ultimate", "12345678");
    Serial.print("AP Mode - IP: ");
    Serial.println(WiFi.softAPIP());
  }
  
  // Setup Web Server
  server.on("/", handleRoot);
  server.begin();
  Serial.println("✓ HTTP Server gestartet auf Port 80");
  
  // Setup WebSocket
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  Serial.println("✓ WebSocket Server gestartet auf Port 81");
  
  Serial.println("\n====================================");
  Serial.println("🌐 Öffne im Browser:");
  Serial.print("   http://");
  Serial.println(WiFi.localIP());
  Serial.println("====================================\n");
}

void loop() {
  server.handleClient();
  webSocket.loop();
  
  // Update data every 16ms (~60fps)
  unsigned long currentMillis = millis();
  if (currentMillis - lastUpdate >= 16) {
    lastUpdate = currentMillis;
    frameCount++;
    
    // Simulate sensor data with animations
    animPhase += 0.05;
    particlePhase += 0.02;
    
    // CPU Load Simulation (mit Sinus-Welle für interessante Animation)
    cpuLoad = 30 + 40 * sin(animPhase) + 20 * sin(animPhase * 2.5) + random(-5, 5);
    cpuLoad = constrain(cpuLoad, 0, 100);
    
    // Memory Usage (langsamer variierend)
    memUsage = 45 + 25 * sin(particlePhase) + random(-2, 2);
    memUsage = constrain(memUsage, 0, 100);
    
    // Temperature (mit Trend)
    cpuTemp = 40 + 15 * sin(animPhase * 0.5) + cpuLoad * 0.1 + random(-1, 1);
    cpuTemp = constrain(cpuTemp, 30, 80);
    
    // WiFi Strength
    wifiStrength = WiFi.RSSI();
    
    // Calculate FPS
    static unsigned long fpsLastTime = 0;
    static int fpsCounter = 0;
    fpsCounter++;
    if (currentMillis - fpsLastTime >= 1000) {
      fps = fpsCounter;
      fpsCounter = 0;
      fpsLastTime = currentMillis;
    }
    
    // Create JSON payload
    StaticJsonDocument<512> doc;
    doc["cpu"] = cpuLoad;
    doc["mem"] = memUsage;
    doc["temp"] = cpuTemp;
    doc["wifi"] = wifiStrength;
    doc["heap"] = ESP.getFreeHeap();
    doc["uptime"] = currentMillis;
    doc["frames"] = frameCount;
    doc["fps"] = fps;
    doc["pps"] = fps; // Packets per second = fps in this case
    doc["latency"] = random(1, 10);
    doc["ip"] = WiFi.localIP().toString();
    
    String output;
    serializeJson(doc, output);
    
    // Broadcast to all connected clients
    webSocket.broadcastTXT(output);
  }
  
  // Keep WiFi alive
  if (WiFi.status() != WL_CONNECTED) {
    static unsigned long lastReconnect = 0;
    if (currentMillis - lastReconnect > 10000) {
      lastReconnect = currentMillis;
      Serial.println("WiFi reconnecting...");
      WiFi.reconnect();
    }
  }
}
