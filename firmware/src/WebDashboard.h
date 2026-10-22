#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include "Config.h"
#include "VibroDSP.h"
#include "GsmNotifier.h"

class WebDashboard {
public:
    WebDashboard(VibroDSP& dsp, GsmNotifier& gsm);
    void begin();
    void handleClient();

private:
    VibroDSP& dspRef;
    GsmNotifier& gsmRef;
    WebServer server;

    void setupRoutes();
    void handleRoot();
    void handleApiStatus();
    void handleApiConfig();
    void handleApiTestSms();
    void handleApiTestCall();
};
