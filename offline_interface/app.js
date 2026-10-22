// Yantra-Pulse - Offline Telemetry & Fault Simulator
// Works 100% offline without broadband or internet connection

let currentScenario = 'normal';
let audioCtx = null;
let buzzerOscillator = null;
let buzzerInterval = null;
let isBuzzerOn = false;

const canvas = document.getElementById('fftCanvas');
const ctx = canvas.getContext('2d');

// Scenario Parameters Table
const scenarios = {
  normal: {
    vib: 1.24,
    current: 19.2,
    temp: 43.8,
    peak1X: 0.38,
    peak2X: 0.14,
    peak3X: 0.06,
    bearingNoise: 0.12,
    state: 'normal',
    stateText: 'ISO Zone A/B: NORMAL',
    diagText: 'Primary Diagnosis: Machine Healthy (Normal Operation)',
    color: '#10b981'
  },
  unbalance: {
    vib: 4.85,
    current: 20.1,
    temp: 46.2,
    peak1X: 4.60,
    peak2X: 0.22,
    peak3X: 0.08,
    bearingNoise: 0.15,
    state: 'trip',
    stateText: 'ISO Zone D: CRITICAL UNBALANCE',
    diagText: 'Primary Diagnosis: Dynamic Rotor Imbalance (Dominant 1X Peak)',
    color: '#ef4444'
  },
  misalignment: {
    vib: 3.85,
    current: 22.4,
    temp: 52.0,
    peak1X: 1.10,
    peak2X: 3.40,
    peak3X: 2.10,
    bearingNoise: 0.25,
    state: 'alert',
    stateText: 'ISO Zone C: ALERT (MISALIGNED)',
    diagText: 'Primary Diagnosis: Shaft Misalignment / Coupling Wear (High 2X & 3X)',
    color: '#f59e0b'
  },
  bearing: {
    vib: 5.60,
    current: 23.8,
    temp: 68.4,
    peak1X: 0.90,
    peak2X: 0.50,
    peak3X: 0.40,
    bearingNoise: 2.45,
    state: 'trip',
    stateText: 'ISO Zone D: BEARING FAILURE',
    diagText: 'Primary Diagnosis: Bearing Degradation (BPFI/BPFO Noise Floor Elevated)',
    color: '#ef4444'
  },
  jamming: {
    vib: 8.90,
    current: 39.5,
    temp: 74.5,
    peak1X: 5.20,
    peak2X: 4.80,
    peak3X: 4.10,
    bearingNoise: 3.80,
    state: 'trip',
    stateText: 'ISO Zone D: MOTOR JAM / OVERLOAD',
    diagText: 'Primary Diagnosis: Rotor Jamming / Severe Overcurrent Spike (>25%)',
    color: '#ef4444'
  }
};

function resizeCanvas() {
  canvas.width = canvas.parentElement.clientWidth - 32;
  canvas.height = 200;
}
window.addEventListener('resize', resizeCanvas);
resizeCanvas();

function setFaultScenario(scenarioKey) {
  currentScenario = scenarioKey;
  
  document.querySelectorAll('.sim-btn').forEach(btn => btn.classList.remove('active'));
  event.target.classList.add('active');

  const s = scenarios[scenarioKey];

  document.getElementById('valVib').innerText = s.vib.toFixed(2);
  document.getElementById('valCurrent').innerText = s.current.toFixed(1);
  document.getElementById('valTemp').innerText = s.temp.toFixed(1);
  document.getElementById('harm1X').innerText = s.peak1X.toFixed(2) + ' mm/s';
  document.getElementById('harm2X').innerText = s.peak2X.toFixed(2) + ' mm/s';
  document.getElementById('harm3X').innerText = s.peak3X.toFixed(2) + ' mm/s';
  document.getElementById('harmBearing').innerText = s.bearingNoise.toFixed(2) + ' g';
  
  document.getElementById('diagnosticText').innerText = s.diagText;

  const badge = document.getElementById('machineStateBadge');
  badge.className = `status-badge state-${s.state}`;
  badge.innerText = s.stateText;

  const vibBar = document.getElementById('barVib');
  const pctVib = Math.min(100, (s.vib / 7.0) * 100);
  vibBar.style.width = pctVib + '%';
  vibBar.className = `bar-fill fill-${s.state}`;

  const currentBar = document.getElementById('barCurrent');
  const pctCurrent = Math.min(100, (s.current / 40.0) * 100);
  currentBar.style.width = pctCurrent + '%';
  currentBar.className = `bar-fill fill-${s.state}`;

  document.getElementById('loadPercent').innerText = Math.round((s.current / 30.0) * 100) + '% Rated Load';

  const tempBar = document.getElementById('barTemp');
  tempBar.style.width = Math.min(100, (s.temp / 85.0) * 100) + '%';
  tempBar.className = `bar-fill fill-${s.state}`;

  renderSmsPreview();
}

function renderSmsPreview() {
  const lang = document.getElementById('langSelect').value;
  const s = scenarios[currentScenario];
  const smsBody = document.getElementById('smsBody');

  if (lang === 'BEN') {
    if (s.state === 'trip') {
      smsBody.innerText = 
`[জরুরি সতর্কবার্তা | Yantra-Pulse]
মোটর জরুরি সতর্কতা!
ত্রুটি: ${s.diagText.split(':')[1]}
কম্পন: ${s.vib} mm/s (বিপজ্জনক মাত্রা)
কারেন্ট: ${s.current} Amp | তাপমাত্রা: ${s.temp} °C
অবিলম্বে মোটর বন্ধ করে পরিদর্শন করুন!`;
    } else if (s.state === 'alert') {
      smsBody.innerText = 
`[সতর্কবার্তা | Yantra-Pulse]
মোটর সতর্কতা: বিয়ারিং / শ্যাফ্ট সমস্যা ধরা পড়েছে।
কম্পন: ${s.vib} mm/s | কারেন্ট: ${s.current} A
পরবর্তী শিফটে মেশিন পরীক্ষা করুন।`;
    } else {
      smsBody.innerText = 
`[দৈনিক রিপোর্ট | Yantra-Pulse]
মোটর স্বাভাবিক স্বাস্থ্য (Zone A/B)।
কম্পন: ${s.vib} mm/s | কারেন্ট: ${s.current} A
তাপমাত্রা: ${s.temp} °C | কোনো ত্রুটি নেই।`;
    }
  } else if (lang === 'HIN') {
    if (s.state === 'trip') {
      smsBody.innerText = 
`[चेतावनी | Yantra-Pulse]
मोटर आपातकालीन चेतावनी!
समस्या: ${s.diagText.split(':')[1]}
कंपन: ${s.vib} mm/s (खतरे का स्तर)
करंट: ${s.current} A | तापमान: ${s.temp} °C
मशीन को तुरंत बंद करके बेयरिंग की जांच करें!`;
    } else if (s.state === 'alert') {
      smsBody.innerText = 
`[सूचना | Yantra-Pulse]
मोटर चेतावनी: बेयरिंग या अलाइनमेंट में विचलन।
कंपन: ${s.vib} mm/s | करंट: ${s.current} A
कृपया अगली शिफ्ट में मशीन की जांच करें।`;
    } else {
      smsBody.innerText = 
`[दैनिक रिपोर्ट | Yantra-Pulse]
मोटर सामान्य स्थिति में है।
कंपन: ${s.vib} mm/s | करंट: ${s.current} A
तापमान: ${s.temp} °C | मशीन स्वस्थ है।`;
    }
  } else {
    // English
    if (s.state === 'trip') {
      smsBody.innerText = 
`[CRITICAL TRIP | Yantra-Pulse]
MOTOR EMERGENCY SHUTDOWN REQUIRED
Fault: ${s.diagText.split(':')[1]}
Vibration RMS: ${s.vib} mm/s (ISO Zone D)
Current: ${s.current} A | Temp: ${s.temp} C
Halt line immediately to prevent catastrophic seizure.`;
    } else if (s.state === 'alert') {
      smsBody.innerText = 
`[ALERT | Yantra-Pulse]
Motor Advisory Warning (ISO Zone C)
Fault: ${s.diagText.split(':')[1]}
Vib Velocity: ${s.vib} mm/s | Current: ${s.current} A
Plan maintenance during next planned downtime.`;
    } else {
      smsBody.innerText = 
`[HEALTH REPORT | Yantra-Pulse]
Motor operating in ISO Zone A/B Normal.
Vibration: ${s.vib} mm/s | Current: ${s.current} A
Temperature: ${s.temp} C | All harmonics in spec.`;
    }
  }
}

function drawSpectrum() {
  ctx.clearRect(0, 0, canvas.width, canvas.height);

  const s = scenarios[currentScenario];
  const numBins = 72;
  const barWidth = canvas.width / numBins;

  for (let i = 0; i < numBins; i++) {
    let amp = 3 + Math.sin(i * 0.3) * 2;

    if (i === 6) {
      amp = s.peak1X * 22;
      ctx.fillStyle = '#06b6d4';
    } else if (i === 12) {
      amp = s.peak2X * 22;
      ctx.fillStyle = '#f59e0b';
    } else if (i === 18) {
      amp = s.peak3X * 22;
      ctx.fillStyle = '#f59e0b';
    } else if (i >= 35 && i <= 55) {
      amp = (s.bearingNoise * 18) + (Math.sin(Date.now() * 0.01 + i) * 3);
      ctx.fillStyle = '#818cf8';
    } else {
      amp += (Math.sin(Date.now() * 0.005 + i * 2) * 1.5);
      ctx.fillStyle = 'rgba(59, 130, 246, 0.4)';
    }

    amp += (Math.random() * 1.2);

    const barHeight = Math.min(canvas.height - 10, Math.max(4, amp * 1.8));
    ctx.fillRect(i * barWidth, canvas.height - barHeight, barWidth - 2, barHeight);
  }

  requestAnimationFrame(drawSpectrum);
}

function initAudio() {
  if (!audioCtx) {
    audioCtx = new (window.AudioContext || window.webkitAudioContext)();
  }
}

function simulateCall() {
  initAudio();
  alert("📞 [CELLULAR TELEPHONY TRIGGERED]\n\nDialing Factory Supervisor Phone Number (+91-9876543210)...\nRinging phone directly via SIM800L / A7670C GSM modem (Zero Internet Needed).");
  playTone(440, 480, 1.5);
}

function playTone(freq1, freq2, duration) {
  if (!audioCtx) return;
  const osc1 = audioCtx.createOscillator();
  const osc2 = audioCtx.createOscillator();
  const gain = audioCtx.createGain();

  osc1.frequency.value = freq1;
  osc2.frequency.value = freq2;

  gain.gain.setValueAtTime(0.1, audioCtx.currentTime);
  gain.gain.exponentialRampToValueAtTime(0.001, audioCtx.currentTime + duration);

  osc1.connect(gain);
  osc2.connect(gain);
  gain.connect(audioCtx.destination);

  osc1.start();
  osc2.start();
  osc1.stop(audioCtx.currentTime + duration);
  osc2.stop(audioCtx.currentTime + duration);
}

function toggleBuzzerSound() {
  initAudio();
  isBuzzerOn = !isBuzzerOn;

  if (isBuzzerOn) {
    buzzerInterval = setInterval(() => {
      playTone(2800, 2800, 0.15);
    }, 400);
    alert("🔊 90dB Shop-Floor Piezo Buzzer Activated (Hardware GPIO 25)");
  } else {
    clearInterval(buzzerInterval);
    alert("🔇 Buzzer Audio Muted");
  }
}

setFaultScenario('normal');
drawSpectrum();
