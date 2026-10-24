#pragma once

#include <Arduino.h>

// ==============================================================================
// YANTRA-PULSE - SYSTEM CONFIGURATION & PIN DEFINITIONS
// Retrofit Predictive Maintenance for MSME Industrial Belts (Howrah, Liluah, Belur)
// ==============================================================================

// --- Hardware Pin Allocations (ESP32-WROOM-32) ---
#define PIN_ADC_CT          34    // SCT-013 CT Sensor Analog Input (ADC1_CH6)
#define PIN_ONEWIRE_TEMP    4     // DS18B20 One-Wire Motor Skin Temperature
#define PIN_VIB_INT         19    // Accelerometer Interrupt Pin (optional FIFO)
#define PIN_I2C_SDA         21    // Accelerometer & OLED SDA
#define PIN_I2C_SCL         22    // Accelerometer & OLED SCL

// MPU-9250 9-Axis MotionTracking IMU Configuration
#define MPU9250_I2C_ADDR    0x68  // AD0 low = 0x68, high = 0x69
#define AK8963_I2C_ADDR     0x0C  // Built-in Magnetometer (AK8963)
#define MPU9250_ACCEL_FS_16G 0x18 // Full Scale Range +/- 16g

// GSM / 4G Cellular Telemetry Module (UART2)
#define PIN_GSM_TX          17    // ESP32 TX -> GSM RX (Level-shifted)
#define PIN_GSM_RX          16    // ESP32 RX <- GSM TX
#define PIN_GSM_RST         5     // GSM Hardware Reset Pin
#define GSM_BAUD_RATE       9600  // Standard SIM800L / A7670C Baud

// Local Shop-Floor Audible & Visual Alarm Indicators (Rev A PCB Routing)
#define PIN_BUZZER          14    // 90dB Piezo Buzzer (MMBT2222A Driver Q2, Pin 13)
#define PIN_LED_GREEN       25    // ISO Zone A/B Normal Operation (Pin 10)
#define PIN_LED_YELLOW      26    // ISO Zone C Warning / Misalignment (Pin 11)
#define PIN_LED_RED         27    // ISO Zone D Critical Trip / Jamming (Pin 12)
#define PIN_MODEM_PWRKEY    4     // Cellular Modem Hardware Power Toggle (Pin 26)

// --- Edge DSP Vibration & Current Sampling Parameters ---
#define FFT_SAMPLES         1024  // 1024 or 2048-point Fast Fourier Transform
#define SAMPLING_FREQ_HZ    4096  // 4096 Hz (Nyquist: 2048 Hz, captures 1X-3X & bearing bands)
#define ADC_RESOLUTION_BITS 12    // ESP32 12-bit ADC (0 - 4095)
#define ADC_VREF_VOLTS      3.3f  // ESP32 ADC Reference Voltage
#define VIRTUAL_GROUND_BIAS 1.65f // DC offset created by 10k/10k divider network

// --- Motor Baseline Characteristics (Defaults for MSME 20-50 HP Motors) ---
#define MOTOR_DEFAULT_HP    30.0f
#define MOTOR_NOMINAL_RPM   1440.0f  // Standard 4-Pole AC Induction Motor @ 50 Hz
#define FUNDAMENTAL_FREQ_1X (MOTOR_NOMINAL_RPM / 60.0f) // 24.0 Hz
#define HARMONIC_FREQ_2X    (FUNDAMENTAL_FREQ_1X * 2.0f) // 48.0 Hz (Misalignment)
#define HARMONIC_FREQ_3X    (FUNDAMENTAL_FREQ_1X * 3.0f) // 72.0 Hz (Severe Looseness)

// --- ISO 10816-3 Vibration Velocity Limits (MSME Medium Motors Class II) ---
// Velocity RMS measured in mm/s (0.1 - 1000 Hz)
#define ISO_ZONE_AB_MAX     2.8f  // Below 2.8 mm/s: Healthy
#define ISO_ZONE_C_ALERT    4.5f  // 2.8 - 4.5 mm/s: Alert (Bearing wear / Misalignment)
#define ISO_ZONE_D_CRITICAL 7.1f  // > 4.5 - 7.1 mm/s: Critical Alarm (Immediate Trip)

// --- Current Sensor Calibration (SCT-013-000: 100A / 50mA secondary) ---
// Burden Resistor = 33 Ohms 1%. Calibration factor = (100A / 0.05A) / (33 Ohm * sqrt(2)) ~ 42.85
#define CT_BURDEN_OHMS      33.0f
#define CT_CALIBRATION      42.85f
#define OVERCURRENT_MARGIN  1.25f // 25% surge over baseline triggers overload alert

// --- Zero-Internet Local Access Point & Telemetry ---
#define LOCAL_AP_SSID       "Yantra-Pulse-Pod-01"
#define LOCAL_AP_PASS       "yantra1234"
#define LOCAL_WEB_PORT      80

// Default Alert Recipients for Offline Direct Telephony (Configurable via Local AP)
#define DEFAULT_PHONE_NUM   "+919876543210" // Factory Supervisor Phone Number
#define ALERT_SMS_LANGUAGE  "BEN"           // Options: "ENG", "HIN", "BEN"
