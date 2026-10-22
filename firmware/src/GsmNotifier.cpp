#include "GsmNotifier.h"

GsmNotifier::GsmNotifier() : gsmSerial(2) {
    strncpy(supervisorPhone, DEFAULT_PHONE_NUM, sizeof(supervisorPhone) - 1);
    activeLanguage = LANG_BENGALI; // Default for Howrah / Liluah / Belur industrial clusters
    lastAlertTime = 0;
    lastCallTime = 0;
    buzzerToggleTime = 0;
    buzzerState = false;
    previousState = HEALTH_ZONE_AB_NORMAL;
}

bool GsmNotifier::begin() {
    // Configure Indicator GPIOs
    pinMode(PIN_LED_GREEN, OUTPUT);
    pinMode(PIN_LED_YELLOW, OUTPUT);
    pinMode(PIN_LED_RED, OUTPUT);
    pinMode(PIN_BUZZER, OUTPUT);
    pinMode(PIN_GSM_RST, OUTPUT);

    // Initial LED State: Green ON
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_LED_YELLOW, LOW);
    digitalWrite(PIN_LED_RED, LOW);
    digitalWrite(PIN_BUZZER, LOW);

    // Hardware Reset GSM Module
    digitalWrite(PIN_GSM_RST, LOW);
    delay(100);
    digitalWrite(PIN_GSM_RST, HIGH);
    delay(2000); // Allow modem power-on

    // Initialize UART2 for GSM
    gsmSerial.begin(GSM_BAUD_RATE, SERIAL_8N1, PIN_GSM_RX, PIN_GSM_TX);
    
    Serial.println(F("[GSM] Initializing Cellular Telephony Engine..."));
    
    // Check Communication
    bool modemReady = sendATCommand("AT", "OK", 1000);
    if (!modemReady) {
        Serial.println(F("[GSM] Warning: Modem not responding. Retrying..."));
        sendATCommand("AT", "OK", 1000);
    }

    // Disable local echo
    sendATCommand("ATE0", "OK", 1000);
    
    // Set SMS Text Mode
    sendATCommand("AT+CMGF=1", "OK", 1000);

    // Query Signal Quality
    sendATCommand("AT+CSQ", "OK", 1000);

    Serial.println(F("[GSM] Cellular module online. Ready for zero-internet dispatch."));
    return true;
}

void GsmNotifier::update(const DiagnosticResult& diag) {
    updateLocalIndicators(diag.healthState);

    unsigned long now = millis();
    bool stateEscalated = (diag.healthState > previousState);
    
    // If entered Critical Trip Zone D (Immediate Machine Danger)
    if (diag.healthState == HEALTH_ZONE_D_TRIP) {
        if (stateEscalated || (now - lastCallTime > 600000)) {
            Serial.println(F("[ALERT] CRITICAL THRESHOLD BREACHED: Initiating Automated Phone Call!"));
            makeVoiceCall(supervisorPhone);
            lastCallTime = now;
        }

        if (stateEscalated || (now - lastAlertTime > 300000)) {
            sendSmsAlert(supervisorPhone, diag, activeLanguage);
            lastAlertTime = now;
        }
    }
    // If entered Warning Zone C (Degrading bearing / misalignment)
    else if (diag.healthState == HEALTH_ZONE_C_ALERT) {
        if (stateEscalated || (now - lastAlertTime > 900000)) {
            Serial.println(F("[ALERT] Zone C Warning: Dispatching advisory SMS..."));
            sendSmsAlert(supervisorPhone, diag, activeLanguage);
            lastAlertTime = now;
        }
    }

    previousState = diag.healthState;
}

bool GsmNotifier::makeVoiceCall(const char* phoneNumber) {
    char dialCmd[32];
    snprintf(dialCmd, sizeof(dialCmd), "ATD%s;", phoneNumber);
    
    Serial.printf("[GSM] Dialing Supervisor Voice Call: %s\n", dialCmd);
    gsmSerial.println(dialCmd);
    
    unsigned long startRing = millis();
    while (millis() - startRing < 30000) {
        if (gsmSerial.available()) {
            String resp = gsmSerial.readStringUntil('\n');
            if (resp.indexOf("BUSY") != -1 || resp.indexOf("NO ANSWER") != -1) {
                break;
            }
        }
        delay(100);
    }

    sendATCommand("ATH", "OK", 2000);
    Serial.println(F("[GSM] Voice call session terminated."));
    return true;
}

bool GsmNotifier::sendSmsAlert(const char* phoneNumber, const DiagnosticResult& diag, AlertLanguage lang) {
    char message[280];
    composeSmsText(message, sizeof(message), diag, lang);

    Serial.printf("[GSM] Sending SMS to %s:\n%s\n", phoneNumber, message);

    char atCmd[32];
    snprintf(atCmd, sizeof(atCmd), "AT+CMGS=\"%s\"", phoneNumber);
    
    gsmSerial.println(atCmd);
    delay(300);

    gsmSerial.print(message);
    gsmSerial.write(26); // Ctrl+Z

    unsigned long startWait = millis();
    bool sent = false;
    while (millis() - startWait < 8000) {
        if (gsmSerial.available()) {
            String resp = gsmSerial.readStringUntil('\n');
            if (resp.indexOf("+CMGS:") != -1 || resp.indexOf("OK") != -1) {
                sent = true;
                break;
            }
        }
        delay(50);
    }

    if (sent) {
        Serial.println(F("[GSM] SMS delivered successfully over cellular carrier."));
    } else {
        Serial.println(F("[GSM] SMS send timeout."));
    }
    return sent;
}

void GsmNotifier::composeSmsText(char* outBuffer, size_t maxLen, const DiagnosticResult& diag, AlertLanguage lang) {
    switch (lang) {
        case LANG_BENGALI:
            if (diag.healthState == HEALTH_ZONE_D_TRIP) {
                snprintf(outBuffer, maxLen,
                    "[জরুরি সতর্কবার্তা | Yantra-Pulse]\n"
                    "মোটর জরুরি সতর্কতা!\n"
                    "ত্রুটি: %s\n"
                    "কম্পন: %.2f mm/s (বিপজ্জনক মাত্রা)\n"
                    "কারেন্ট: %.1f Amp | তাপমাত্রা: %.1f C\n"
                    "অবিলম্বে মোটর বন্ধ করে পরিদর্শন করুন!",
                    (diag.primaryFault == FAULT_MOTOR_JAM_OVERLOAD) ? "মোটর জ্যামিং / ওভারলোড" : "বিয়ারিং চরম ক্ষতিগ্রস্ত",
                    diag.vibrationRms_mms, diag.motorCurrentRms_A, diag.bearingTemperature_C);
            } else {
                snprintf(outBuffer, maxLen,
                    "[সতর্কবার্তা | Yantra-Pulse]\n"
                    "মোটর সতর্কতা: বিয়ারিং ক্ষয় শুরু হয়েছে।\n"
                    "কম্পন: %.2f mm/s | কারেন্ট: %.1f A\n"
                    "পরবর্তী শিফটে লুব্রিকেশন / বিয়ারিং পরীক্ষা করুন।",
                    diag.vibrationRms_mms, diag.motorCurrentRms_A);
            }
            break;

        case LANG_HINDI:
            if (diag.healthState == HEALTH_ZONE_D_TRIP) {
                snprintf(outBuffer, maxLen,
                    "[चेतावनी | Yantra-Pulse]\n"
                    "मोटर आपातकालीन चेतावनी!\n"
                    "समस्या: %s\n"
                    "कंपन: %.2f mm/s (खतरे का स्तर)\n"
                    "करंट: %.1f A | तापमान: %.1f C\n"
                    "मशीन को तुरंत बंद करके बेयरिंग की जांच करें!",
                    (diag.primaryFault == FAULT_MOTOR_JAM_OVERLOAD) ? "मोटर जैम / ओवरलोड" : "बेयरिंग गंभीर रूप से खराब",
                    diag.vibrationRms_mms, diag.motorCurrentRms_A, diag.bearingTemperature_C);
            } else {
                snprintf(outBuffer, maxLen,
                    "[सूचना | Yantra-Pulse]\n"
                    "मोटर चेतावनी: बेयरिंग में घिसाव पाया गया।\n"
                    "कंपन: %.2f mm/s | करंट: %.1f A\n"
                    "कृपया अगली शिफ्ट में मशीन की जांच करें।",
                    diag.vibrationRms_mms, diag.motorCurrentRms_A);
            }
            break;

        case LANG_ENGLISH:
        default:
            if (diag.healthState == HEALTH_ZONE_D_TRIP) {
                snprintf(outBuffer, maxLen,
                    "[CRITICAL TRIP | Yantra-Pulse]\n"
                    "MOTOR EMERGENCY SHUTDOWN REQUIRED\n"
                    "Fault: %s\n"
                    "Vibration RMS: %.2f mm/s (ISO Zone D)\n"
                    "Current: %.1f A | Temp: %.1f C\n"
                    "Halt line immediately to prevent catastrophic seizure.",
                    diag.faultDescription, diag.vibrationRms_mms, diag.motorCurrentRms_A, diag.bearingTemperature_C);
            } else {
                snprintf(outBuffer, maxLen,
                    "[ALERT | Yantra-Pulse]\n"
                    "Motor Advisory Warning (ISO Zone C)\n"
                    "Fault: %s\n"
                    "Vib Velocity: %.2f mm/s | Current: %.1f A\n"
                    "Plan bearing inspection/lubrication next downtime.",
                    diag.faultDescription, diag.vibrationRms_mms, diag.motorCurrentRms_A);
            }
            break;
    }
}

void GsmNotifier::updateLocalIndicators(MachineHealthState state) {
    unsigned long now = millis();

    switch (state) {
        case HEALTH_ZONE_AB_NORMAL:
            digitalWrite(PIN_LED_GREEN, HIGH);
            digitalWrite(PIN_LED_YELLOW, LOW);
            digitalWrite(PIN_LED_RED, LOW);
            digitalWrite(PIN_BUZZER, LOW);
            break;

        case HEALTH_ZONE_C_ALERT:
            digitalWrite(PIN_LED_GREEN, LOW);
            digitalWrite(PIN_LED_YELLOW, HIGH);
            digitalWrite(PIN_LED_RED, LOW);
            if (now - buzzerToggleTime > 2000) {
                buzzerToggleTime = now;
                digitalWrite(PIN_BUZZER, HIGH);
            } else if (now - buzzerToggleTime > 100) {
                digitalWrite(PIN_BUZZER, LOW);
            }
            break;

        case HEALTH_ZONE_D_TRIP:
            digitalWrite(PIN_LED_GREEN, LOW);
            digitalWrite(PIN_LED_YELLOW, LOW);
            if (now - buzzerToggleTime > 250) {
                buzzerToggleTime = now;
                buzzerState = !buzzerState;
                digitalWrite(PIN_LED_RED, buzzerState ? HIGH : LOW);
                digitalWrite(PIN_BUZZER, buzzerState ? HIGH : LOW);
            }
            break;
    }
}

bool GsmNotifier::sendATCommand(const char* cmd, const char* expectedResponse, unsigned long timeoutMs) {
    while (gsmSerial.available()) gsmSerial.read();
    gsmSerial.println(cmd);

    unsigned long start = millis();
    while (millis() - start < timeoutMs) {
        if (gsmSerial.available()) {
            String line = gsmSerial.readStringUntil('\n');
            if (line.indexOf(expectedResponse) != -1) {
                return true;
            }
        }
        delay(10);
    }
    return false;
}

void GsmNotifier::setPhoneNumber(const char* newNumber) {
    strncpy(supervisorPhone, newNumber, sizeof(supervisorPhone) - 1);
}

void GsmNotifier::setLanguage(AlertLanguage newLang) {
    activeLanguage = newLang;
}

const char* GsmNotifier::getPhoneNumber() const {
    return supervisorPhone;
}

AlertLanguage GsmNotifier::getLanguage() const {
    return activeLanguage;
}
