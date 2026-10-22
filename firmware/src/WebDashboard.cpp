#include "WebDashboard.h"

// Embedded Offline Webpage (Self-contained, zero internet dependencies)
static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Yantra-Pulse - Offline Machine Health</title>
  <style>
    :root {
      --bg: #090d16;
      --card-bg: rgba(18, 25, 43, 0.85);
      --border: rgba(255, 255, 255, 0.08);
      --emerald: #10b981;
      --amber: #f59e0b;
      --crimson: #ef4444;
      --cyan: #06b6d4;
      --text: #f1f5f9;
      --subtext: #94a3b8;
    }
    * { box-sizing: border-box; margin: 0; padding: 0; font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; }
    body { background: var(--bg); color: var(--text); padding: 16px; min-height: 100vh; }
    .header { display: flex; justify-content: space-between; align-items: center; padding-bottom: 16px; border-bottom: 1px solid var(--border); margin-bottom: 20px; }
    .logo { font-size: 1.3rem; font-weight: 700; background: linear-gradient(135deg, #38bdf8, #818cf8); -webkit-background-clip: text; -webkit-text-fill-color: transparent; }
    .status-badge { padding: 6px 14px; border-radius: 20px; font-weight: 600; font-size: 0.85rem; text-transform: uppercase; letter-spacing: 0.5px; }
    .badge-normal { background: rgba(16, 185, 129, 0.15); color: var(--emerald); border: 1px solid var(--emerald); }
    .badge-alert { background: rgba(245, 158, 11, 0.15); color: var(--amber); border: 1px solid var(--amber); }
    .badge-trip { background: rgba(239, 68, 68, 0.2); color: var(--crimson); border: 1px solid var(--crimson); animation: pulse 1s infinite alternate; }
    @keyframes pulse { from { opacity: 0.7; } to { opacity: 1; } }
    
    .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(280px, 1fr)); gap: 16px; margin-bottom: 20px; }
    .card { background: var(--card-bg); border: 1px solid var(--border); border-radius: 14px; padding: 18px; backdrop-filter: blur(10px); }
    .card-title { font-size: 0.85rem; color: var(--subtext); text-transform: uppercase; margin-bottom: 8px; font-weight: 600; }
    .metric-value { font-size: 2.2rem; font-weight: 800; }
    .metric-unit { font-size: 0.95rem; font-weight: 400; color: var(--subtext); margin-left: 4px; }
    .metric-sub { font-size: 0.8rem; color: var(--subtext); margin-top: 6px; }

    canvas { width: 100%; height: 180px; background: rgba(0,0,0,0.3); border-radius: 8px; margin-top: 10px; }
    
    .config-card input, .config-card select { width: 100%; padding: 10px; background: rgba(255,255,255,0.05); border: 1px solid var(--border); border-radius: 8px; color: #fff; margin-top: 6px; margin-bottom: 12px; }
    .btn { display: inline-block; width: 100%; padding: 12px; border: none; border-radius: 8px; font-weight: 600; cursor: pointer; transition: 0.2s; font-size: 0.9rem; margin-top: 6px; }
    .btn-primary { background: linear-gradient(135deg, #0284c7, #2563eb); color: #fff; }
    .btn-secondary { background: rgba(255,255,255,0.1); color: #fff; }
    .btn-danger { background: rgba(239, 68, 68, 0.2); color: var(--crimson); border: 1px solid var(--crimson); }
    .btn:hover { opacity: 0.9; }

    .banner { background: rgba(6, 182, 212, 0.1); border-left: 4px solid var(--cyan); padding: 10px 14px; font-size: 0.85rem; border-radius: 0 8px 8px 0; margin-bottom: 16px; }
  </style>
</head>
<body>
  <div class="header">
    <div>
      <div class="logo">Yantra-Pulse</div>
      <div style="font-size: 0.8rem; color: var(--subtext);">MSME Predictive Maintenance Pod #01</div>
    </div>
    <div id="statusBadge" class="status-badge badge-normal">ISO ZONE A/B (NORMAL)</div>
  </div>

  <div class="banner">
    <strong>Zero-Internet Offline Mode:</strong> Running entirely on ESP32 Core. Notifications dispatched via direct GSM voice call and SMS without broadband.
  </div>

  <div class="grid">
    <div class="card">
      <div class="card-title">Vibration Velocity (ISO 10816-3)</div>
      <div><span id="vibVal" class="metric-value">1.18</span><span class="metric-unit">mm/s RMS</span></div>
      <div id="vibNote" class="metric-sub">ISO Limit: Alert > 2.8 | Critical > 4.5 mm/s</div>
    </div>

    <div class="card">
      <div class="card-title">Motor Phase Load (SCT-013 CT)</div>
      <div><span id="currentVal" class="metric-value">18.4</span><span class="metric-unit">Amperes</span></div>
      <div id="currentNote" class="metric-sub">Rated Load: 24.0 A (76% utilized)</div>
    </div>

    <div class="card">
      <div class="card-title">Bearing Skin Temperature</div>
      <div><span id="tempVal" class="metric-value">44.2</span><span class="metric-unit">&deg;C</span></div>
      <div class="metric-sub">Safe Limit: < 75.0 &deg;C</div>
    </div>
  </div>

  <div class="card" style="margin-bottom: 20px;">
    <div class="card-title">Real-Time FFT Harmonic Spectrum (Edge DSP)</div>
    <canvas id="fftCanvas"></canvas>
    <div style="display: flex; justify-content: space-between; font-size: 0.8rem; color: var(--subtext); margin-top: 8px;">
      <span>1X RPM Peak: <strong id="peak1X" style="color:var(--cyan)">0.42 mm/s</strong></span>
      <span>2X Misalign: <strong id="peak2X" style="color:var(--amber)">0.18 mm/s</strong></span>
      <span>3X Harmonics: <strong id="peak3X" style="color:var(--text)">0.08 mm/s</strong></span>
      <span>Bearing Noise: <strong id="bearingMetric" style="color:var(--emerald)">Normal</strong></span>
    </div>
  </div>

  <div class="grid">
    <div class="card config-card">
      <div class="card-title">Offline Alert Configuration</div>
      <label style="font-size:0.8rem; color:var(--subtext);">Supervisor Mobile Number (for SMS & Voice Ring):</label>
      <input type="text" id="cfgPhone" value="+919876543210" placeholder="+91XXXXXXXXXX">

      <label style="font-size:0.8rem; color:var(--subtext);">Alert SMS Language (No internet needed):</label>
      <select id="cfgLang">
        <option value="BEN">বাংলা (Bengali)</option>
        <option value="HIN">हिन्दी (Hindi)</option>
        <option value="ENG">English</option>
      </select>

      <button class="btn btn-primary" onclick="saveConfig()">Save Telemetry Settings</button>
    </div>

    <div class="card">
      <div class="card-title">Instant Field Diagnostic Test</div>
      <p style="font-size: 0.85rem; color: var(--subtext); margin-bottom: 12px;">Verify that the cellular antenna and shop-floor buzzer trigger correctly in this foundry/mill section.</p>
      <button class="btn btn-secondary" onclick="testSms()">Test Offline SMS Alert</button>
      <button class="btn btn-danger" onclick="testCall()">Test Emergency Voice Dialing</button>
      <div id="testStatus" style="font-size: 0.8rem; color: var(--cyan); margin-top: 8px; text-align: center;"></div>
    </div>
  </div>

  <script>
    const canvas = document.getElementById('fftCanvas');
    const ctx = canvas.getContext('2d');
    canvas.width = canvas.parentElement.clientWidth - 36;
    canvas.height = 180;

    async function updateDashboard() {
      try {
        const res = await fetch('/api/status');
        const data = await res.json();
        
        document.getElementById('vibVal').innerText = data.vibrationRms.toFixed(2);
        document.getElementById('currentVal').innerText = data.currentRms.toFixed(1);
        document.getElementById('tempVal').innerText = data.temperature.toFixed(1);
        document.getElementById('peak1X').innerText = data.peak1X.toFixed(2) + ' mm/s';
        document.getElementById('peak2X').innerText = data.peak2X.toFixed(2) + ' mm/s';
        document.getElementById('peak3X').innerText = data.peak3X.toFixed(2) + ' mm/s';
        document.getElementById('bearingMetric').innerText = (data.bearingNoise > 1.4) ? 'WEAR DETECTED' : 'Healthy';

        const badge = document.getElementById('statusBadge');
        if (data.healthState === 2) {
          badge.className = 'status-badge badge-trip';
          badge.innerText = 'ISO ZONE D (CRITICAL TRIP)';
        } else if (data.healthState === 1) {
          badge.className = 'status-badge badge-alert';
          badge.innerText = 'ISO ZONE C (ALERT)';
        } else {
          badge.className = 'status-badge badge-normal';
          badge.innerText = 'ISO ZONE A/B (NORMAL)';
        }

        drawSpectrum(data.spectrum || []);
      } catch (err) {
        drawMockSpectrum();
      }
    }

    function drawSpectrum(spectrum) {
      ctx.clearRect(0, 0, canvas.width, canvas.height);
      const bars = spectrum.length || 64;
      const barW = canvas.width / bars;

      for (let i = 0; i < bars; i++) {
        const amp = spectrum[i] || (Math.random() * 20 + 5);
        const h = Math.min(canvas.height, amp * 12);
        
        ctx.fillStyle = (i === 6) ? '#06b6d4' : (i === 12) ? '#f59e0b' : '#3b82f6';
        ctx.fillRect(i * barW, canvas.height - h, barW - 1, h);
      }
    }

    function drawMockSpectrum() {
      ctx.clearRect(0, 0, canvas.width, canvas.height);
      const bars = 64;
      const barW = canvas.width / bars;
      for (let i = 0; i < bars; i++) {
        let amp = 4 + Math.sin(i * 0.4) * 3;
        if (i === 6) amp = 38;
        if (i === 12) amp = 19;
        if (i > 30) amp += (Math.random() * 6);
        const h = Math.min(canvas.height, amp * 2.8);
        ctx.fillStyle = (i === 6) ? '#06b6d4' : (i === 12) ? '#f59e0b' : '#3b82f6';
        ctx.fillRect(i * barW, canvas.height - h, barW - 1, h);
      }
    }

    async function saveConfig() {
      const phone = document.getElementById('cfgPhone').value;
      const lang = document.getElementById('cfgLang').value;
      await fetch('/api/config', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ phone, lang })
      });
      alert('Telemetry Configuration Saved!');
    }

    async function testSms() {
      document.getElementById('testStatus').innerText = 'Dispatching test SMS over GSM...';
      const res = await fetch('/api/test_sms');
      const data = await res.json();
      document.getElementById('testStatus').innerText = data.message;
    }

    async function testCall() {
      document.getElementById('testStatus').innerText = 'Dialing supervisor mobile phone...';
      const res = await fetch('/api/test_call');
      const data = await res.json();
      document.getElementById('testStatus').innerText = data.message;
    }

    setInterval(updateDashboard, 1000);
    updateDashboard();
  </script>
</body>
</html>
)rawliteral";

WebDashboard::WebDashboard(VibroDSP& dsp, GsmNotifier& gsm)
  : dspRef(dsp), gsmRef(gsm), server(LOCAL_WEB_PORT) {}

void WebDashboard::begin() {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(LOCAL_AP_SSID, LOCAL_AP_PASS);
    
    Serial.print(F("[AP] SoftAP online. Connect to SSID: "));
    Serial.println(LOCAL_AP_SSID);
    Serial.print(F("[AP] Local Dashboard URL: http://"));
    Serial.println(WiFi.softAPIP());

    setupRoutes();
    server.begin();
}

void WebDashboard::handleClient() {
    server.handleClient();
}

void WebDashboard::setupRoutes() {
    server.on("/", HTTP_GET, [this]() { handleRoot(); });
    server.on("/api/status", HTTP_GET, [this]() { handleApiStatus(); });
    server.on("/api/config", HTTP_POST, [this]() { handleApiConfig(); });
    server.on("/api/test_sms", HTTP_GET, [this]() { handleApiTestSms(); });
    server.on("/api/test_call", HTTP_GET, [this]() { handleApiTestCall(); });
}

void WebDashboard::handleRoot() {
    server.send_P(200, "text/html", INDEX_HTML);
}

void WebDashboard::handleApiStatus() {
    DiagnosticResult res = dspRef.getLatestResult();
    
    JsonDocument doc;
    doc["vibrationRms"] = res.vibrationRms_mms;
    doc["currentRms"] = res.motorCurrentRms_A;
    doc["temperature"] = res.bearingTemperature_C;
    doc["healthState"] = (int)res.healthState;
    doc["primaryFault"] = (int)res.primaryFault;
    doc["faultDesc"] = res.faultDescription;
    doc["peak1X"] = res.peak1X_mms;
    doc["peak2X"] = res.peak2X_mms;
    doc["peak3X"] = res.peak3X_mms;
    doc["bearingNoise"] = res.bearingNoiseEnergy;

    JsonArray spectrum = doc["spectrum"].to<JsonArray>();
    float freqs[64], amps[64];
    dspRef.getFrequencySpectrum(freqs, amps, 64);
    for (int i = 0; i < 64; i++) {
        spectrum.add(amps[i]);
    }

    String out;
    serializeJson(doc, out);
    server.send(200, "application/json", out);
}

void WebDashboard::handleApiConfig() {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"error\":\"Missing body\"}");
        return;
    }

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, server.arg("plain"));
    if (err) {
        server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
        return;
    }

    if (doc.containsKey("phone")) {
        gsmRef.setPhoneNumber(doc["phone"]);
    }
    if (doc.containsKey("lang")) {
        const char* l = doc["lang"];
        if (strcmp(l, "BEN") == 0) gsmRef.setLanguage(LANG_BENGALI);
        else if (strcmp(l, "HIN") == 0) gsmRef.setLanguage(LANG_HINDI);
        else gsmRef.setLanguage(LANG_ENGLISH);
    }

    server.send(200, "application/json", "{\"status\":\"success\"}");
}

void WebDashboard::handleApiTestSms() {
    DiagnosticResult res = dspRef.getLatestResult();
    bool ok = gsmRef.sendSmsAlert(gsmRef.getPhoneNumber(), res, gsmRef.getLanguage());
    if (ok) {
        server.send(200, "application/json", "{\"message\":\"SMS test dispatched over GSM!\"}");
    } else {
        server.send(200, "application/json", "{\"message\":\"GSM module busy or transmitting...\"}");
    }
}

void WebDashboard::handleApiTestCall() {
    bool ok = gsmRef.makeVoiceCall(gsmRef.getPhoneNumber());
    if (ok) {
        server.send(200, "application/json", "{\"message\":\"Voice call initiated (ringing supervisor)...\"}");
    } else {
        server.send(200, "application/json", "{\"message\":\"Call error or line busy\"}");
    }
}
