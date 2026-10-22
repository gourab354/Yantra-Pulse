#pragma once

#include <Arduino.h>
#include "Config.h"

enum MachineHealthState {
    HEALTH_ZONE_AB_NORMAL = 0, // ISO 10816-3 Good / Satisfactory (< 2.8 mm/s)
    HEALTH_ZONE_C_ALERT   = 1, // ISO 10816-3 Alert / Unacceptable long-term (2.8 - 4.5 mm/s)
    HEALTH_ZONE_D_TRIP    = 2  // ISO 10816-3 Critical / Immediate Shutdown (> 4.5 mm/s)
};

enum DiagnosticFaultType {
    FAULT_NONE = 0,
    FAULT_ROTOR_IMBALANCE,       // Dominant 1X RPM fundamental peak, steady current
    FAULT_SHAFT_MISALIGNMENT,    // High 2X & 3X RPM harmonics, slight current surge
    FAULT_BEARING_DEGRADATION,   // High-frequency noise floor (BPFI/BPFO 1kHz-2kHz), gradual amp rise
    FAULT_MOTOR_JAM_OVERLOAD     // Sudden multi-axis amplitude spike + severe current spike (>25%)
};

struct DiagnosticResult {
    float vibrationRms_mms;      // Overall RMS Vibration Velocity (mm/s)
    float peak1X_mms;            // 1X Fundamental Harmonic Amplitude
    float peak2X_mms;            // 2X Harmonic Amplitude
    float peak3X_mms;            // 3X Harmonic Amplitude
    float bearingNoiseEnergy;    // High Frequency Bearing Wear Metric (1kHz - 2kHz)
    float motorCurrentRms_A;     // True RMS Motor Phase Current (Amperes)
    float bearingTemperature_C;  // DS18B20 Bearing Skin Temp
    MachineHealthState healthState;
    DiagnosticFaultType primaryFault;
    const char* faultDescription;
};

class VibroDSP {
public:
    VibroDSP();
    bool begin();
    
    // Core 0 High-Speed Sampling & Math
    void captureAndProcess();
    
    // Get latest evaluated diagnostic snapshot
    DiagnosticResult getLatestResult();
    
    // Access FFT spectrum for local web dashboard streaming
    void getFrequencySpectrum(float* outFrequencies, float* outAmplitudes, int maxBins);

private:
    double vReal[FFT_SAMPLES];
    double vImag[FFT_SAMPLES];
    float currentSamples[FFT_SAMPLES];
    
    DiagnosticResult currentResult;
    float currentBaseline_A;
    bool hasBaseline;

    void executeFFT();
    void evaluateFaultDiagnostics();
    float computeCurrentRMS();
};
