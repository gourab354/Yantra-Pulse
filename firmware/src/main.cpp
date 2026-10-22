#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "Config.h"
#include "VibroDSP.h"
#include "GsmNotifier.h"
#include "WebDashboard.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Global Component Instances
VibroDSP dsp;
GsmNotifier gsm;
WebDashboard dashboard(dsp, gsm);

// FreeRTOS Task Handles
TaskHandle_t taskDSPHandle = NULL;

void updateOledDisplay(const DiagnosticResult& diag);

// ==============================================================================
// CORE 0 TASK: High-Speed Synchronous DSP Sampling & Fast Fourier Transform
// ==============================================================================
void taskDSPCode(void* pvParameters) {
    Serial.printf("[RTOS] Core 0 DSP Engine active on Core %d\n", xPortGetCoreID());
    
    for (;;) {
        dsp.captureAndProcess();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

// ==============================================================================
// CORE 1 (MAIN): System Management, Cellular Telemetry & Local Web Dashboard
// ==============================================================================
void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println(F("=================================================="));
    Serial.println(F("     Yantra-Pulse - SensorPod Initializing       "));
    Serial.println(F(" Retrofit Predictive Maintenance for MSME Belts "));
    Serial.println(F("=================================================="));

    // 1. Initialize Edge DSP Front-End
    dsp.begin();

    // 2. Initialize Cellular GSM & Offline Alarm Indicators
    gsm.begin();

    // 3. Initialize OLED Display (0.96 inch SSD1306 on I2C)
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("[OLED] Warning: SSD1306 display not detected on I2C bus."));
    } else {
        display.clearDisplay();
        display.setTextColor(SSD1306_WHITE);
        display.setTextSize(1);
        display.setCursor(0, 10);
        display.println(F("Yantra-Pulse"));
        display.println(F("Predictive Pod v1.2"));
        display.println(F("Initializing DSP..."));
        display.display();
        delay(1000);
    }

    // 4. Initialize Local Offline SoftAP Web Server (http://192.168.4.1)
    dashboard.begin();

    // 5. Pin DSP task to Core 0 (Isolated high-speed processing core)
    xTaskCreatePinnedToCore(
        taskDSPCode,
        "TaskDSP",
        8192,
        NULL,
        2,              // High Priority
        &taskDSPHandle,
        0               // Run on CORE 0
    );

    Serial.println(F("[SYSTEM] Initialization complete. Yantra-Pulse running autonomously."));
}

void loop() {
    dashboard.handleClient();

    static unsigned long lastUiUpdate = 0;
    if (millis() - lastUiUpdate > 300) {
        lastUiUpdate = millis();

        DiagnosticResult diag = dsp.getLatestResult();
        
        // Evaluate GSM automated SMS and voice calls
        gsm.update(diag);

        // Update 0.96 inch OLED on machine housing
        updateOledDisplay(diag);
    }
}

void updateOledDisplay(const DiagnosticResult& diag) {
    display.clearDisplay();
    display.setTextSize(1);

    // Header with Health State
    display.setCursor(0, 0);
    display.print(F("YANTRA-PULSE "));
    if (diag.healthState == HEALTH_ZONE_D_TRIP) {
        display.print(F("[TRIP!]"));
    } else if (diag.healthState == HEALTH_ZONE_C_ALERT) {
        display.print(F("[ALERT]"));
    } else {
        display.print(F("[NORMAL]"));
    }

    // Metric 1: Vibration Velocity
    display.setCursor(0, 16);
    display.printf("Vib: %.2f mm/s", diag.vibrationRms_mms);

    // Metric 2: Harmonics (1X / 2X)
    display.setCursor(0, 28);
    display.printf("1X:%.1f 2X:%.1f mm/s", diag.peak1X_mms, diag.peak2X_mms);

    // Metric 3: Current & Temperature
    display.setCursor(0, 40);
    display.printf("Amp:%.1fA | %.1fC", diag.motorCurrentRms_A, diag.bearingTemperature_C);

    // Footer: Telemetry State
    display.setCursor(0, 54);
    display.printf("GSM:OK Lang:%s", (gsm.getLanguage() == LANG_BENGALI) ? "BEN" : (gsm.getLanguage() == LANG_HINDI) ? "HIN" : "ENG");

    display.display();
}
