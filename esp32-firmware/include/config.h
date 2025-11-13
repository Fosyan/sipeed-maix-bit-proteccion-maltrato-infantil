/**
 * @file config.h
 * @brief Configuración general del sistema de protección infantil
 *
 * Este archivo contiene todas las estructuras de datos y constantes
 * de configuración del sistema.
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <vector>

// ==================== VERSIÓN DEL FIRMWARE ====================
#define FIRMWARE_VERSION "1.0.0"
#define DEVICE_MODEL "ChildSafety-ESP32CAM"

// ==================== PINES GPIO ====================
// Cámara (ESP32-CAM AI-Thinker)
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// Audio I2S (INMP441)
#define I2S_WS            15  // Word Select (LRCLK)
#define I2S_SD            13  // Serial Data (DOUT)
#define I2S_SCK           14  // Serial Clock (BCLK)

// SIM7600 (UART2)
#define SIM7600_TX        1
#define SIM7600_RX        3
#define SIM7600_PWRKEY    2   // Pin para encender/apagar
#define SIM7600_RESET     4   // Pin de reset

// Batería
#define BATTERY_ADC_PIN   33  // Pin ADC para medir voltaje de batería
#define BATTERY_VOLTAGE_DIVIDER 2.0  // Factor del divisor de voltaje

// LED de estado
#define LED_BUILTIN       33  // LED integrado ESP32-CAM

// ==================== CONFIGURACIÓN DE RED ====================
// WiFi (modo configuración inicial)
#define AP_SSID_PREFIX    "ChildSafety-"
#define AP_PASSWORD       "config123"  // Contraseña por defecto (cambiar en producción)
#define AP_CHANNEL        6
#define AP_MAX_CONNECTIONS 4

// Servidor web de configuración
#define WEB_SERVER_PORT   80

// MQTT
#define MQTT_DEFAULT_PORT 1883
#define MQTT_KEEPALIVE    60
#define MQTT_QOS          1
#define MQTT_BUFFER_SIZE  2048

// Timeouts
#define WIFI_CONNECT_TIMEOUT  30000  // 30 segundos
#define MQTT_CONNECT_TIMEOUT  10000  // 10 segundos
#define GSM_INIT_TIMEOUT      60000  // 60 segundos

// ==================== CONFIGURACIÓN DE AUDIO ====================
// Parámetros de muestreo
#define SAMPLE_RATE       16000   // Hz
#define SAMPLE_BITS       16      // bits
#define I2S_READ_LEN      (4 * 1024)  // Bytes a leer por vez

// Detección de sonidos
#define AUDIO_THRESHOLD_DEFAULT   1000   // Umbral de volumen (0-32768)
#define CRYING_FREQ_MIN           300    // Hz - Frecuencia mínima llanto
#define CRYING_FREQ_MAX           600    // Hz - Frecuencia máxima llanto
#define SCREAM_FREQ_MIN           1000   // Hz - Frecuencia mínima grito auxilio
#define SCREAM_FREQ_MAX           3000   // Hz - Frecuencia máxima grito auxilio
#define DETECTION_WINDOW_MS       1000   // Ventana de análisis (ms)
#define CONFIRMATION_EVENTS       2      // Eventos necesarios para confirmar
#define CONFIRMATION_TIMEOUT_MS   60000  // Tiempo para confirmar (60s)

// ==================== CONFIGURACIÓN DE CÁMARA ====================
#define CAMERA_FRAME_SIZE         FRAMESIZE_SVGA  // 800x600
#define CAMERA_JPEG_QUALITY       12              // 0-63 (menor = mejor calidad)
#define CAMERA_BRIGHTNESS         0               // -2 a 2
#define CAMERA_CONTRAST           0               // -2 a 2
#define CAMERA_SATURATION         0               // -2 a 2

// ==================== CONFIGURACIÓN DE EMERGENCIA ====================
#define MAX_EMERGENCY_CONTACTS    5
#define EMERGENCY_RECORDING_SECS  10   // Segundos de grabación de audio
#define EMERGENCY_PHOTOS          3    // Número de fotos a capturar
#define PHOTO_INTERVAL_MS         1000 // Intervalo entre fotos (ms)
#define EMERGENCY_TIMEOUT_MS      1800000  // 30 minutos sin eventos

// ==================== CONFIGURACIÓN DE BATERÍA ====================
#define BATTERY_CHECK_INTERVAL_MS 300000  // 5 minutos
#define BATTERY_LOW_THRESHOLD     20      // % Batería baja
#define BATTERY_CRITICAL_THRESHOLD 10     // % Batería crítica
#define BATTERY_EMERGENCY_THRESHOLD 5     // % Modo emergencia solo
#define BATTERY_MIN_VOLTAGE       3.0     // Voltaje mínimo (V)
#define BATTERY_MAX_VOLTAGE       4.2     // Voltaje máximo (V)

// ==================== CONFIGURACIÓN GSM ====================
#define GSM_BAUD_RATE            115200
#define SMS_MAX_LENGTH           160
#define CALL_MAX_DURATION_MS     120000  // 2 minutos máximo por llamada
#define GSM_RETRY_ATTEMPTS       3

// ==================== ESTRUCTURAS DE DATOS ====================

/**
 * @brief Configuración de WiFi
 */
struct WiFiConfig {
    char ssid[32];
    char password[64];
    bool enabled;

    WiFiConfig() : enabled(false) {
        ssid[0] = '\0';
        password[0] = '\0';
    }
};

/**
 * @brief Configuración de MQTT
 */
struct MQTTConfig {
    char broker[128];
    uint16_t port;
    char username[64];
    char password[64];
    char client_id[32];
    bool use_tls;
    bool enabled;

    MQTTConfig() : port(MQTT_DEFAULT_PORT), use_tls(false), enabled(false) {
        broker[0] = '\0';
        username[0] = '\0';
        password[0] = '\0';
        client_id[0] = '\0';
    }
};

/**
 * @brief Configuración de GSM
 */
struct GSMConfig {
    char apn[64];
    char apn_user[32];
    char apn_pass[32];
    char pin[8];
    bool enabled;

    GSMConfig() : enabled(false) {
        strcpy(apn, "internet");  // APN genérico
        apn_user[0] = '\0';
        apn_pass[0] = '\0';
        pin[0] = '\0';
    }
};

/**
 * @brief Contacto de emergencia
 */
struct EmergencyContact {
    char name[32];
    char phone[20];
    uint8_t priority;  // 1=alta (policía), 2=media (padres), 3=baja (otros)
    bool call_enabled;
    bool sms_enabled;

    EmergencyContact() : priority(3), call_enabled(true), sms_enabled(true) {
        name[0] = '\0';
        phone[0] = '\0';
    }
};

/**
 * @brief Configuración de emergencia
 */
struct EmergencyConfig {
    EmergencyContact contacts[MAX_EMERGENCY_CONTACTS];
    uint8_t num_contacts;
    char location_address[256];
    char custom_message[160];
    bool auto_call_enabled;
    bool auto_sms_enabled;

    EmergencyConfig() : num_contacts(0), auto_call_enabled(true), auto_sms_enabled(true) {
        location_address[0] = '\0';
        strcpy(custom_message, "Alerta de emergencia - Dispositivo de protección infantil");
    }
};

/**
 * @brief Configuración de detección de audio
 */
struct AudioConfig {
    uint16_t threshold;
    uint16_t crying_freq_min;
    uint16_t crying_freq_max;
    uint16_t scream_freq_min;
    uint16_t scream_freq_max;
    uint8_t confirmation_events;
    bool enabled;

    AudioConfig() :
        threshold(AUDIO_THRESHOLD_DEFAULT),
        crying_freq_min(CRYING_FREQ_MIN),
        crying_freq_max(CRYING_FREQ_MAX),
        scream_freq_min(SCREAM_FREQ_MIN),
        scream_freq_max(SCREAM_FREQ_MAX),
        confirmation_events(CONFIRMATION_EVENTS),
        enabled(true) {}
};

/**
 * @brief Configuración del sistema completo
 */
struct SystemConfig {
    WiFiConfig wifi;
    MQTTConfig mqtt;
    GSMConfig gsm;
    EmergencyConfig emergency;
    AudioConfig audio;
    char device_id[32];
    char admin_password[32];
    bool first_boot;

    SystemConfig() : first_boot(true) {
        // Generar ID único basado en MAC
        uint64_t mac = ESP.getEfuseMac();
        sprintf(device_id, "CS-%04X%08X", (uint16_t)(mac >> 32), (uint32_t)mac);
        strcpy(admin_password, "admin123");  // Cambiar en primera configuración
    }
};

/**
 * @brief Estado del sistema
 */
enum SystemState {
    STATE_INIT,
    STATE_CONFIG_MODE,
    STATE_NORMAL,
    STATE_ALERT,
    STATE_EMERGENCY,
    STATE_LOW_POWER,
    STATE_ERROR
};

/**
 * @brief Tipo de alerta
 */
enum AlertType {
    ALERT_NONE,
    ALERT_CRYING_DETECTED,
    ALERT_SCREAM_DETECTED,
    ALERT_LOUD_NOISE,
    ALERT_MANUAL,
    ALERT_LOW_BATTERY,
    ALERT_SYSTEM_ERROR
};

/**
 * @brief Estado de conectividad
 */
struct ConnectivityStatus {
    bool wifi_connected;
    bool mqtt_connected;
    bool gsm_registered;
    bool gsm_gprs_connected;
    int8_t wifi_rssi;
    uint8_t gsm_signal;

    ConnectivityStatus() :
        wifi_connected(false),
        mqtt_connected(false),
        gsm_registered(false),
        gsm_gprs_connected(false),
        wifi_rssi(-100),
        gsm_signal(0) {}
};

/**
 * @brief Estado de la batería
 */
struct BatteryStatus {
    float voltage;
    uint8_t percentage;
    bool charging;
    bool low;
    bool critical;

    BatteryStatus() :
        voltage(0.0),
        percentage(0),
        charging(false),
        low(false),
        critical(false) {}
};

/**
 * @brief Información de evento de alerta
 */
struct AlertEvent {
    AlertType type;
    unsigned long timestamp;
    float audio_level;
    uint16_t dominant_frequency;
    uint8_t confidence;  // 0-100
    char description[128];

    AlertEvent() :
        type(ALERT_NONE),
        timestamp(0),
        audio_level(0.0),
        dominant_frequency(0),
        confidence(0) {
        description[0] = '\0';
    }
};

// ==================== TÓPICOS MQTT ====================
#define MQTT_TOPIC_STATUS     "device/%s/status"
#define MQTT_TOPIC_ALERT      "device/%s/alert"
#define MQTT_TOPIC_AUDIO      "device/%s/audio"
#define MQTT_TOPIC_IMAGE      "device/%s/image"
#define MQTT_TOPIC_CONFIG     "device/%s/config"
#define MQTT_TOPIC_COMMAND    "device/%s/command"
#define MQTT_TOPIC_BATTERY    "device/%s/battery"
#define MQTT_TOPIC_LOG        "device/%s/log"

// ==================== COMANDOS MQTT ====================
#define CMD_REBOOT           "reboot"
#define CMD_CONFIG_MODE      "config_mode"
#define CMD_TEST_ALERT       "test_alert"
#define CMD_TEST_SMS         "test_sms"
#define CMD_TEST_CALL        "test_call"
#define CMD_CANCEL_ALERT     "cancel_alert"
#define CMD_UPDATE_CONFIG    "update_config"
#define CMD_CAPTURE_IMAGE    "capture_image"
#define CMD_GET_STATUS       "get_status"

// ==================== UTILIDADES ====================
#define LOG_TAG "[ChildSafety]"
#define DEBUG_SERIAL Serial

// Macros de logging
#define LOG_ERROR(format, ...) DEBUG_SERIAL.printf("[ERROR] " format "\n", ##__VA_ARGS__)
#define LOG_WARN(format, ...)  DEBUG_SERIAL.printf("[WARN] " format "\n", ##__VA_ARGS__)
#define LOG_INFO(format, ...)  DEBUG_SERIAL.printf("[INFO] " format "\n", ##__VA_ARGS__)
#define LOG_DEBUG(format, ...) DEBUG_SERIAL.printf("[DEBUG] " format "\n", ##__VA_ARGS__)

#endif // CONFIG_H
