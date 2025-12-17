# ⚡ ESP32-C6 Ultimate Web Interface

Ein extremes Web-Interface, das die Grenzen des ESP32-C6 auslotet. Enthält 3D-WebGL-Grafik, Echtzeit-Datenvisualisierung und moderne UI-Effekte.

![ESP32-C6](https://img.shields.io/badge/ESP32--C6-Supported-green)
![WebGL](https://img.shields.io/badge/WebGL-3D%20Graphics-blue)
![WebSocket](https://img.shields.io/badge/WebSocket-60fps-orange)

---

## 📋 Übersicht aller Elemente & Effekte

### 🎨 Visuelle Effekte

| # | Name | Typ | Beschreibung |
|---|------|-----|--------------|
| 1 | **Matrix Rain** | Canvas Animation | Fallende grüne Zeichen im Matrix-Stil |
| 2 | **Floating Particles** | CSS Animation | 30 schwebende Partikel |
| 3 | **Animated Orbs** | CSS Animation | 3 große, verschwommene Farbkreise |
| 4 | **Glassmorphism** | CSS Design | Transparente Karten mit Blur-Effekt |
| 5 | **Gradient Text** | CSS Animation | Animierter Farbverlauf im Titel |
| 6 | **Card Shine** | CSS Animation | Wandernder Glanz-Effekt auf Karten |
| 7 | **Card 3D Hover** | CSS Transform | 3D-Neigung bei Hover |
| 8 | **Button Glow** | CSS Animation | Pulsierender Leucht-Effekt |
| 9 | **Pulse Indicator** | CSS Animation | Pulsierende Status-Punkte |
| 10 | **Blink Animation** | CSS Animation | Blinkende Online-Indikatoren |

### 🎮 3D & WebGL

| # | Name | Typ | Beschreibung |
|---|------|-----|--------------|
| 11 | **WebGL Cube** | WebGL 3D | Rotierender 3D-Würfel |
| 12 | **Matrix Math** | JavaScript | Eigene 4x4 Matrix-Berechnungen |
| 13 | **Perspective Projection** | WebGL | 3D zu 2D Projektion |
| 14 | **Vertex Colors** | WebGL | Farbverläufe auf 3D-Flächen |
| 15 | **Depth Buffer** | WebGL | Z-Buffer für korrekte Tiefe |

### 📊 Datenvisualisierung

| # | Name | Typ | Beschreibung |
|---|------|-----|--------------|
| 16 | **Circular Gauges** | SVG Animation | 4 animierte Kreis-Anzeigen |
| 17 | **Gradient Strokes** | SVG | Farbverlauf-Linien in Gauges |
| 18 | **Real-time Chart** | Canvas 2D | Live-Liniendiagramm |
| 19 | **Data History** | JavaScript | 50-Punkte Daten-Buffer |
| 20 | **Data Grid** | HTML/CSS | 2x2 Telemetrie-Kacheln |

### 🔌 Kommunikation

| # | Name | Typ | Beschreibung |
|---|------|-----|--------------|
| 21 | **WebSocket Server** | ESP32 | Bidirektionale Kommunikation |
| 22 | **JSON Streaming** | Protokoll | Strukturierte Datenübertragung |
| 23 | **60fps Updates** | Performance | 16ms Update-Intervall |
| 24 | **Auto-Reconnect** | JavaScript | Automatische Wiederverbindung |

### 🎛️ Interaktive Elemente

| # | Name | Typ | Beschreibung |
|---|------|-----|--------------|
| 25 | **Custom Sliders** | HTML/CSS | Gestylte Range-Inputs |
| 26 | **Glow Buttons** | HTML/CSS | Animierte Aktions-Buttons |
| 27 | **Live Controls** | WebSocket | Echtzeit-Steuerung |

### 📱 Layout & Design

| # | Name | Typ | Beschreibung |
|---|------|-----|--------------|
| 28 | **CSS Grid Layout** | CSS | Responsive Karten-Anordnung |
| 29 | **Responsive Design** | CSS | Mobile-optimiert |
| 30 | **CSS Variables** | CSS | Zentrale Farbdefinitionen |

---

## 🎨 Detaillierte Beschreibung der Effekte

### 1. Matrix Rain (Digital Rain)
```
Typ: Canvas 2D Animation
Inspiration: "The Matrix" (1999)
```

Der ikonische Effekt aus dem Film "The Matrix". Grüne Zeichen fallen wie Regen über den Bildschirm.

**Technische Details:**
- Verwendet HTML5 Canvas für Performance
- Zeichen: `ESP32C6アイウエオカキクケコ01` (Mix aus Text und japanischen Katakana)
- Spaltenbasiertes Rendering
- Transparente Überlagerung für Trail-Effekt
- Update-Rate: 50ms (20fps) - bewusst langsamer für den authentischen Look

**Code-Auszug:**
```javascript
const chars = 'ESP32C6アイウエオカキクケコ01';
ctx.fillStyle = 'rgba(10,10,26,0.05)';  // Trail-Effekt
ctx.fillStyle = '#0f5';                   // Grüne Zeichen
```

---

### 2. Floating Particles
```
Typ: CSS Animation
Anzahl: 30 Partikel
```

Kleine leuchtende Punkte, die von unten nach oben schweben und rotieren.

**Technische Details:**
- Reine CSS-Animation (GPU-beschleunigt)
- Zufällige Startpositionen und Verzögerungen
- 15-25 Sekunden Animationsdauer
- Fade-in/out an den Rändern

**CSS-Eigenschaften:**
```css
@keyframes float {
  0%, 100% { transform: translateY(100vh) rotate(0deg); opacity: 0; }
  10% { opacity: 0.6; }
  90% { opacity: 0.6; }
  100% { transform: translateY(-100vh) rotate(720deg); opacity: 0; }
}
```

---

### 3. Animated Orbs
```
Typ: CSS Animation
Anzahl: 3 Orbs
```

Große, verschwommene Farbkreise, die langsam im Hintergrund schweben.

**Farben:**
- Orb 1: Cyan (`#00f5ff`) - 400px
- Orb 2: Magenta (`#ff00ff`) - 300px
- Orb 3: Gelb (`#ffff00`) - 350px

**Effekt:**
- `filter: blur(60px)` für weichen Look
- 20 Sekunden Animations-Zyklus
- Bewegen sich in unterschiedliche Richtungen

---

### 4. Glassmorphism
```
Typ: CSS Design Pattern
Trend: 2020-2025
```

Modernes Design-Pattern mit halbtransparenten, unscharfen Hintergründen.

**CSS-Eigenschaften:**
```css
background: rgba(255, 255, 255, 0.05);
backdrop-filter: blur(20px);
border: 1px solid rgba(255, 255, 255, 0.1);
```

**Vorteile:**
- Moderne Ästhetik
- Tiefenwirkung ohne echtes 3D
- Funktioniert mit dynamischen Hintergründen

---

### 5. Gradient Text Animation
```
Typ: CSS Animation
Element: Haupttitel
```

Der Titel "ESP32-C6 ULTIMATE" hat einen animierten Farbverlauf, der pulsiert.

**Technik:**
```css
background: linear-gradient(90deg, #00f5ff, #ff00ff, #ffff00);
-webkit-background-clip: text;
-webkit-text-fill-color: transparent;
animation: glow 3s ease-in-out infinite;
```

---

### 6. Card Shine Effect
```
Typ: CSS Animation
Element: Alle Karten
```

Ein diagonaler Lichtstreifen wandert über die Karten.

**Technik:**
- Pseudo-Element `::before`
- 200% Größe mit Rotation
- 6 Sekunden Animations-Zyklus

---

### 7. Card 3D Hover
```
Typ: CSS 3D Transform
Element: 3D WebGL Karte
```

Die Karte neigt sich leicht, wenn man mit der Maus darüber fährt.

**CSS:**
```css
.card-3d {
  transform-style: preserve-3d;
  perspective: 1000px;
}
.card-3d:hover {
  transform: rotateY(5deg) rotateX(5deg);
}
```

---

### 11. WebGL 3D Cube
```
Typ: WebGL 1.0
Vertices: 24 (6 Flächen × 4 Ecken)
Triangles: 12 (6 Flächen × 2)
```

Ein vollständig in WebGL gerendeter 3D-Würfel mit Farbverläufen.

**Komponenten:**
- **Vertex Shader**: Transformiert 3D-Koordinaten
- **Fragment Shader**: Interpoliert Farben
- **Matrix Stack**: Projektion → Translation → Rotation

**Eigene Matrix-Funktionen:**
```javascript
mat4Perspective(fov, aspect, near, far)  // Projektion
mat4RotateX(matrix, angle)               // X-Rotation
mat4RotateY(matrix, angle)               // Y-Rotation
mat4RotateZ(matrix, angle)               // Z-Rotation
mat4Translate(matrix, x, y, z)           // Translation
mat4Multiply(a, b)                       // Matrix-Multiplikation
```

**Interaktivität:**
- Rotation reagiert auf Slider-Wert
- Skalierung basiert auf CPU-Last
- Smooth Animation mit `requestAnimationFrame`

---

### 16. Circular Gauges (SVG)
```
Typ: SVG Animation
Anzahl: 4 Gauges
```

Kreisförmige Fortschrittsanzeigen für System-Metriken.

**Gauges:**
| Gauge | Metrik | Farbverlauf |
|-------|--------|-------------|
| CPU | Prozessorlast | Cyan → Magenta |
| RAM | Speichernutzung | Magenta → Gelb |
| TEMP | Temperatur | Grün → Rot |
| WiFi | Signalstärke | Gelb → Cyan |

**SVG-Technik:**
```svg
<circle stroke-dasharray="251.2" stroke-dashoffset="..."/>
```
- `stroke-dasharray`: Gesamtlänge des Kreisumfangs
- `stroke-dashoffset`: Wie viel "fehlt" (animiert)

---

### 18. Real-time Chart
```
Typ: Canvas 2D
Datenpunkte: 50
Linien: 3 (CPU, RAM, Temp)
```

Live-Liniendiagramm, das die letzten 50 Datenpunkte anzeigt.

**Features:**
- Automatisches Scrolling
- Gitter-Hintergrund
- Drei farbcodierte Linien
- Smooth Rendering

---

### 21. WebSocket Server
```
Port: 81
Protokoll: ws://
Format: JSON
```

Bidirektionale Echtzeit-Kommunikation zwischen ESP32 und Browser.

**Datenstruktur (ESP32 → Browser):**
```json
{
  "cpu": 45.2,
  "mem": 62.1,
  "temp": 48.5,
  "wifi": -52,
  "heap": 245760,
  "uptime": 123456,
  "frames": 7890,
  "fps": 60,
  "pps": 60,
  "latency": 5,
  "ip": "192.168.1.100"
}
```

**Datenstruktur (Browser → ESP32):**
```json
{"led": 75}           // LED Helligkeit
{"effect": 2}         // Effekt-Modus
{"reset": true}       // Reset-Befehl
```

---

## 🔧 Installation

### Voraussetzungen

1. **Arduino IDE** 2.x oder höher
2. **ESP32 Board Package** mit ESP32-C6 Support
3. **Benötigte Libraries:**

| Library | Autor | Version |
|---------|-------|---------|
| WebSockets | Markus Sattler | ≥ 2.4.0 |
| ArduinoJson | Benoit Blanchon | ≥ 6.0.0 |

### Schritt-für-Schritt

1. **Libraries installieren:**
   ```
   Arduino IDE → Sketch → Include Library → Manage Libraries
   → Suche: "WebSockets" → Install
   → Suche: "ArduinoJson" → Install
   ```

2. **WiFi-Daten anpassen:**
   ```cpp
   const char* ssid = "DEIN_WLAN_NAME";
   const char* password = "DEIN_WLAN_PASSWORT";
   ```

3. **Board auswählen:**
   ```
   Tools → Board → ESP32 Arduino → ESP32-C6 Dev Module
   ```

4. **Upload:**
   ```
   Sketch → Upload
   ```

5. **Serial Monitor öffnen** (115200 baud) und IP-Adresse notieren

6. **Browser öffnen:** `http://[IP-ADRESSE]`

---

## 📊 Performance-Daten

| Metrik | Wert |
|--------|------|
| Flash-Verbrauch HTML | ~28 KB |
| RAM-Verbrauch | ~45 KB |
| WebSocket Updates | 60/s |
| Max. Clients | ~4-5 |
| Latenz | 5-15ms |

---

## 🎯 Anpassungsmöglichkeiten

### Farben ändern
```css
:root {
  --primary: #00f5ff;    /* Cyan */
  --secondary: #ff00ff;  /* Magenta */
  --accent: #ffff00;     /* Gelb */
  --bg: #0a0a1a;         /* Hintergrund */
}
```

### Echte Sensoren einbinden
```cpp
// Beispiel: DHT22 Temperatursensor
#include <DHT.h>
DHT dht(4, DHT22);

// In loop():
cpuTemp = dht.readTemperature();
```

### Matrix Rain Zeichen ändern
```javascript
const chars = 'DEINE_ZEICHEN_HIER';
```

---

## 📝 Lizenz

MIT License - Frei verwendbar für private und kommerzielle Projekte.

---

## 🙏 Credits

- **Matrix Rain**: Inspiriert von "The Matrix" (1999) - Warner Bros.
- **Glassmorphism**: Design-Trend popularisiert von Apple (2020)
- **WebGL**: Khronos Group

---

*Erstellt mit ❤️ für die ESP32-Community*
