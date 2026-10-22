#pragma once

#include <Arduino.h>
#include "Config.h"
#include "VibroDSP.h"

enum AlertLanguage {
    LANG_ENGLISH = 0,
    LANG_HINDI   = 1,
    LANG_BENGALI = 2
};

class GsmNotifier {
public:
    GsmNotifier();
    bool begin();
    
    // Core 1 Management & Dispatch Loop
    void update(const DiagnosticResult& diag);
    
    // Trigger Urgent Offline Voice Call (Cellular Dialing)
    bool makeVoiceCall(const char* phoneNumber);
    
    // Send Multilingual Cellular SMS (No Internet / Wi-Fi Required)
    bool sendSmsAlert(const char* phoneNumber, const DiagnosticResult& diag, AlertLanguage lang);

    // Audio & Visual Shop-Floor Alert Updates
    void updateLocalIndicators(MachineHealthState state);

    // Configuration
    void setPhoneNumber(const char* newNumber);
    void setLanguage(AlertLanguage newLang);
    const char* getPhoneNumber() const;
    AlertLanguage getLanguage() const;

private:
    HardwareSerial gsmSerial;
    char supervisorPhone[20];
    AlertLanguage activeLanguage;
    
    unsigned long lastAlertTime;
    unsigned long lastCallTime;
    unsigned long buzzerToggleTime;
    bool buzzerState;
    MachineHealthState previousState;

    bool sendATCommand(const char* cmd, const char* expectedResponse, unsigned long timeoutMs = 2000);
    void composeSmsText(char* outBuffer, size_t maxLen, const DiagnosticResult& diag, AlertLanguage lang);
};
