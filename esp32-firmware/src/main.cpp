/**
 * @file main.cpp
 * @brief Programa principal del Sistema de Protección Infantil
 *
 * Integra todos los módulos del sistema:
 * - Detección de audio
 * - Cámara
 * - Conectividad WiFi/MQTT/GSM
 * - Gestión de emergencias
 * - Servidor web de configuración
 * - Monitoreo de batería
 *
 * @author Sistema de Protección Infantil
 * @version 1.0.0
 */

#include <Arduino.h>
#include "config.h"
#include "config_manager.h"
#include "audio_detector.h"
#include "camera_handler.h"
#include "mqtt_client.h"
#include "gsm_controller.h"
#include "web_server.h"
#include "battery_monitor.h"
#include "emergency_handler.h"
#include <WiFi.h>

// ==================== INSTANCIAS GLOBALES ====================
ConfigManager configManager;
AudioDetector audioDetector;
CameraHandler cameraHandler;
MQTTClientWrapper mqttClient;
GSMController gsmController;
WebServerHandler webServer;
BatteryMonitor batteryMonitor;
EmergencyHandler emergencyHandler;

// Variables de estado
SystemState systemState = STATE_INIT;
ConnectivityStatus connectivity;
BatteryStatus battery;
bool wifiConnected = false;
bool mqttConnected = false;
bool gsmReady = false;

// Timers
unsigned long lastStatusUpdate = 0;
unsigned long lastBatteryCheck = 0;
unsigned long lastMQTTReconnect = 0;
unsigned long lastWiFiReconnect = 0;

const unsigned long STATUS_UPDATE_INTERVAL = 30000;    // 30 segundos
const unsigned long MQTT_RECONNECT_INTERVAL = 5000;    // 5 segundos
const unsigned long WIFI_RECONNECT_INTERVAL = 10000;   // 10 segundos

// ==================== PROTOTIPOS DE FUNCIONES ====================
void setupSerial();
void setupSystem();
bool connectWiFi();
void reconnectWiFi();
void reconnectMQTT();
void updateConnectivityStatus();
void publishStatus();
void handleMQTTMessage(const char* topic, const char* payload);
void enterConfigMode();
void enterLowPowerMode();
void printSystemInfo();
void blinkLED(uint8_t times, uint16_t delay_ms);

// ==================== SETUP ====================
void setup() {
    // Inicializar serial
    setupSerial();

    LOG_INFO("===========================================");
    LOG_INFO("Sistema de Protección Infantil");
    LOG_INFO("Versión: %s", FIRMWARE_VERSION);
    LOG_INFO("===========================================");

    // Información del sistema
    printSystemInfo();

    // Inicializar sistema
    setupSystem();

    LOG_INFO("Sistema inicializado correctamente");
    blinkLED(3, 200);
}

// ==================== LOOP PRINCIPAL ====================
void loop() {
    unsigned long currentMillis = millis();

    // Actualizar estado de batería
    if (currentMillis - lastBatteryCheck >= BATTERY_CHECK_INTERVAL_MS) {
        batteryMonitor.update();
        battery = batteryMonitor.getStatus();
        lastBatteryCheck = currentMillis;

        // Verificar si debe entrar en modo de ahorro de energía
        if (batteryMonitor.shouldEnterDeepSleep()) {
            LOG_WARN("Batería crítica (%.2fV). Entrando en deep sleep...", battery.voltage);
            enterLowPowerMode();
        }
    }

    // Gestionar conectividad según el estado del sistema
    switch (systemState) {
        case STATE_CONFIG_MODE:
            // En modo configuración, solo manejar el servidor web
            // El servidor web se ejecuta en segundo plano
            delay(100);
            break;

        case STATE_NORMAL:
        case STATE_ALERT:
        case STATE_EMERGENCY:
            // Reconectar WiFi si es necesario
            if (!wifiConnected && (currentMillis - lastWiFiReconnect >= WIFI_RECONNECT_INTERVAL)) {
                reconnectWiFi();
                lastWiFiReconnect = currentMillis;
            }

            // Reconectar MQTT si es necesario
            if (wifiConnected && !mqttConnected && (currentMillis - lastMQTTReconnect >= MQTT_RECONNECT_INTERVAL)) {
                reconnectMQTT();
                lastMQTTReconnect = currentMillis;
            }

            // Mantener conexión MQTT
            if (mqttConnected) {
                mqttClient.loop();
            }

            // Procesar audio
            audioDetector.process();

            // Verificar si hay evento de audio
            if (audioDetector.hasEvent()) {
                AlertEvent event = audioDetector.getLastEvent();
                LOG_WARN("Evento detectado: Tipo=%d, Nivel=%.1f, Frecuencia=%dHz",
                         event.type, event.audio_level, event.dominant_frequency);

                // Disparar emergencia
                emergencyHandler.triggerAlert(event);
                audioDetector.clearEvent();
            }

            // Procesar emergencias
            emergencyHandler.process();

            // Actualizar estado del sistema basado en el handler de emergencias
            SystemState emergencyState = emergencyHandler.getState();
            if (emergencyState != systemState) {
                systemState = emergencyState;
                LOG_INFO("Cambio de estado: %d", systemState);
            }

            // Actualizar estado de conectividad
            updateConnectivityStatus();

            // Publicar estado periódicamente
            if (mqttConnected && (currentMillis - lastStatusUpdate >= STATUS_UPDATE_INTERVAL)) {
                publishStatus();
                lastStatusUpdate = currentMillis;
            }

            // Loop del módulo GSM (mantenimiento)
            if (gsmReady) {
                gsmController.loop();
            }

            break;

        case STATE_LOW_POWER:
            // Modo de bajo consumo
            delay(1000);
            break;

        default:
            delay(100);
            break;
    }

    // Pequeña pausa para evitar watchdog
    delay(10);
}

// ==================== IMPLEMENTACIÓN DE FUNCIONES ====================

/**
 * @brief Inicializa el puerto serial
 */
void setupSerial() {
    DEBUG_SERIAL.begin(115200);
    delay(1000);
    DEBUG_SERIAL.println();
}

/**
 * @brief Inicializa todos los módulos del sistema
 */
void setupSystem() {
    LOG_INFO("Inicializando módulos...");

    // 1. Cargar configuración
    LOG_INFO("[1/8] Inicializando gestor de configuración...");
    if (!configManager.begin()) {
        LOG_ERROR("Error al inicializar ConfigManager");
        ESP.restart();
    }

    if (!configManager.load()) {
        LOG_WARN("No se pudo cargar configuración, usando valores por defecto");
        configManager.reset();
    }

    SystemConfig& config = configManager.getConfig();

    // 2. Verificar si es primer arranque
    if (configManager.isFirstBoot()) {
        LOG_INFO("Primer arranque detectado. Iniciando modo de configuración...");
        enterConfigMode();
        return;
    }

    // 3. Inicializar batería
    LOG_INFO("[2/8] Inicializando monitor de batería...");
    if (!batteryMonitor.begin()) {
        LOG_WARN("Error al inicializar BatteryMonitor");
    } else {
        batteryMonitor.update();
        battery = batteryMonitor.getStatus();
        LOG_INFO("Batería: %.2fV (%d%%)", battery.voltage, battery.percentage);
    }

    // 4. Inicializar cámara
    LOG_INFO("[3/8] Inicializando cámara...");
    if (!cameraHandler.begin()) {
        LOG_ERROR("Error al inicializar cámara");
        // No es crítico, continuar
    } else {
        LOG_INFO("Cámara inicializada correctamente");
    }

    // 5. Inicializar detector de audio
    LOG_INFO("[4/8] Inicializando detector de audio...");
    if (!audioDetector.begin(config.audio)) {
        LOG_ERROR("Error al inicializar AudioDetector");
        // Continuar sin audio
    } else {
        LOG_INFO("Detector de audio inicializado (umbral: %d)", config.audio.threshold);
    }

    // 6. Conectar WiFi
    LOG_INFO("[5/8] Conectando a WiFi...");
    if (config.wifi.enabled && strlen(config.wifi.ssid) > 0) {
        wifiConnected = connectWiFi();
        if (wifiConnected) {
            LOG_INFO("WiFi conectado: %s (RSSI: %d dBm)",
                     WiFi.SSID().c_str(), WiFi.RSSI());
            connectivity.wifi_connected = true;
            connectivity.wifi_rssi = WiFi.RSSI();
        } else {
            LOG_WARN("No se pudo conectar a WiFi");
        }
    } else {
        LOG_INFO("WiFi deshabilitado en configuración");
    }

    // 7. Conectar MQTT
    LOG_INFO("[6/8] Inicializando cliente MQTT...");
    if (config.mqtt.enabled && wifiConnected) {
        if (mqttClient.begin(config.mqtt, handleMQTTMessage)) {
            mqttConnected = mqttClient.connect();
            if (mqttConnected) {
                LOG_INFO("MQTT conectado a %s:%d", config.mqtt.broker, config.mqtt.port);
                connectivity.mqtt_connected = true;

                // Suscribirse a tópicos
                char topic[128];
                snprintf(topic, sizeof(topic), MQTT_TOPIC_COMMAND, config.device_id);
                mqttClient.subscribe(topic);

                snprintf(topic, sizeof(topic), MQTT_TOPIC_CONFIG, config.device_id);
                mqttClient.subscribe(topic);
            } else {
                LOG_WARN("No se pudo conectar a MQTT");
            }
        }
    } else {
        LOG_INFO("MQTT deshabilitado o WiFi no disponible");
    }

    // 8. Inicializar GSM (solo si está habilitado)
    LOG_INFO("[7/8] Inicializando módulo GSM...");
    if (config.gsm.enabled) {
        if (gsmController.begin(config.gsm)) {
            if (gsmController.powerOn()) {
                LOG_INFO("Módulo GSM encendido");
                if (gsmController.isRegistered()) {
                    gsmReady = true;
                    connectivity.gsm_registered = true;
                    connectivity.gsm_signal = gsmController.getSignalQuality();
                    LOG_INFO("GSM registrado (señal: %d)", connectivity.gsm_signal);

                    char op[32];
                    if (gsmController.getOperator(op, sizeof(op))) {
                        LOG_INFO("Operador: %s", op);
                    }
                } else {
                    LOG_WARN("GSM no registrado en la red");
                }
            } else {
                LOG_WARN("No se pudo encender el módulo GSM");
            }
        }
    } else {
        LOG_INFO("GSM deshabilitado en configuración");
    }

    // 9. Inicializar gestor de emergencias
    LOG_INFO("[8/8] Inicializando gestor de emergencias...");
    if (!emergencyHandler.begin(config.emergency,
                                 &audioDetector,
                                 &cameraHandler,
                                 &mqttClient,
                                 &gsmController)) {
        LOG_ERROR("Error al inicializar EmergencyHandler");
    } else {
        LOG_INFO("Gestor de emergencias inicializado");
    }

    // Cambiar a estado normal
    systemState = STATE_NORMAL;
    LOG_INFO("Sistema listo. Estado: NORMAL");

    // Publicar estado inicial
    if (mqttConnected) {
        publishStatus();
    }
}

/**
 * @brief Conecta a la red WiFi
 */
bool connectWiFi() {
    SystemConfig& config = configManager.getConfig();

    WiFi.mode(WIFI_STA);
    WiFi.begin(config.wifi.ssid, config.wifi.password);

    LOG_INFO("Conectando a WiFi: %s", config.wifi.ssid);

    uint32_t startTime = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - startTime > WIFI_CONNECT_TIMEOUT) {
            LOG_ERROR("Timeout conectando a WiFi");
            return false;
        }
        delay(500);
        DEBUG_SERIAL.print(".");
    }
    DEBUG_SERIAL.println();

    return true;
}

/**
 * @brief Reintenta conexión WiFi
 */
void reconnectWiFi() {
    if (WiFi.status() == WL_CONNECTED) {
        wifiConnected = true;
        connectivity.wifi_connected = true;
        connectivity.wifi_rssi = WiFi.RSSI();
        return;
    }

    LOG_INFO("Reconectando WiFi...");
    wifiConnected = connectWiFi();

    if (wifiConnected) {
        connectivity.wifi_connected = true;
        connectivity.wifi_rssi = WiFi.RSSI();
        LOG_INFO("WiFi reconectado");

        // Reintentar MQTT si estaba habilitado
        if (configManager.getConfig().mqtt.enabled) {
            reconnectMQTT();
        }
    }
}

/**
 * @brief Reintenta conexión MQTT
 */
void reconnectMQTT() {
    if (mqttClient.isConnected()) {
        mqttConnected = true;
        connectivity.mqtt_connected = true;
        return;
    }

    LOG_INFO("Reconectando MQTT...");
    mqttConnected = mqttClient.connect();

    if (mqttConnected) {
        connectivity.mqtt_connected = true;
        LOG_INFO("MQTT reconectado");

        // Re-suscribirse a tópicos
        SystemConfig& config = configManager.getConfig();
        char topic[128];

        snprintf(topic, sizeof(topic), MQTT_TOPIC_COMMAND, config.device_id);
        mqttClient.subscribe(topic);

        snprintf(topic, sizeof(topic), MQTT_TOPIC_CONFIG, config.device_id);
        mqttClient.subscribe(topic);

        // Publicar estado
        publishStatus();
    }
}

/**
 * @brief Actualiza el estado de conectividad
 */
void updateConnectivityStatus() {
    connectivity.wifi_connected = (WiFi.status() == WL_CONNECTED);
    if (connectivity.wifi_connected) {
        connectivity.wifi_rssi = WiFi.RSSI();
    }

    connectivity.mqtt_connected = mqttClient.isConnected();

    if (gsmReady) {
        connectivity.gsm_registered = gsmController.isRegistered();
        connectivity.gsm_signal = gsmController.getSignalQuality();
        connectivity.gsm_gprs_connected = gsmController.isConnected();
    }
}

/**
 * @brief Publica el estado del sistema por MQTT
 */
void publishStatus() {
    mqttClient.publishStatus(connectivity, battery, systemState);
}

/**
 * @brief Maneja mensajes MQTT recibidos
 */
void handleMQTTMessage(const char* topic, const char* payload) {
    LOG_INFO("MQTT recibido [%s]: %s", topic, payload);

    // Comando de reinicio
    if (strcmp(payload, CMD_REBOOT) == 0) {
        LOG_INFO("Reiniciando dispositivo...");
        mqttClient.publishLog("INFO", "Dispositivo reiniciando...");
        delay(1000);
        ESP.restart();
    }

    // Comando de modo configuración
    else if (strcmp(payload, CMD_CONFIG_MODE) == 0) {
        LOG_INFO("Entrando en modo configuración...");
        enterConfigMode();
    }

    // Comando de test de alerta
    else if (strcmp(payload, CMD_TEST_ALERT) == 0) {
        LOG_INFO("Test de alerta manual");
        emergencyHandler.testAlert();
    }

    // Comando de cancelar alerta
    else if (strcmp(payload, CMD_CANCEL_ALERT) == 0) {
        LOG_INFO("Cancelando alerta...");
        if (emergencyHandler.cancelAlert()) {
            mqttClient.publishLog("INFO", "Alerta cancelada remotamente");
        }
    }

    // Comando de capturar imagen
    else if (strcmp(payload, CMD_CAPTURE_IMAGE) == 0) {
        LOG_INFO("Capturando imagen...");
        camera_fb_t* fb = cameraHandler.captureImage();
        if (fb) {
            mqttClient.publishImage(fb->buf, fb->len);
            cameraHandler.releaseImage(fb);
        }
    }

    // Comando de obtener estado
    else if (strcmp(payload, CMD_GET_STATUS) == 0) {
        publishStatus();
    }
}

/**
 * @brief Entra en modo de configuración
 */
void enterConfigMode() {
    systemState = STATE_CONFIG_MODE;
    LOG_INFO("=== MODO DE CONFIGURACIÓN ===");

    // Detener módulos activos
    audioDetector.stop();

    // Iniciar servidor web en modo AP
    SystemConfig& config = configManager.getConfig();
    if (webServer.startConfigAP(config.device_id)) {
        String ip = webServer.getServerIP();
        LOG_INFO("Servidor web iniciado en: http://%s", ip.c_str());
        LOG_INFO("SSID: %s", config.device_id);
        LOG_INFO("Contraseña: %s", AP_PASSWORD);
        LOG_INFO("Conecta a la red WiFi y accede a la IP para configurar");

        // Modo configuración indefinido hasta que se configure
        while (systemState == STATE_CONFIG_MODE) {
            delay(1000);
            blinkLED(1, 100);

            // Verificar si se completó la configuración
            if (!configManager.isFirstBoot()) {
                LOG_INFO("Configuración completada. Reiniciando...");
                delay(2000);
                ESP.restart();
            }
        }
    } else {
        LOG_ERROR("Error al iniciar servidor web");
        delay(5000);
        ESP.restart();
    }
}

/**
 * @brief Entra en modo de bajo consumo (deep sleep)
 */
void enterLowPowerMode() {
    systemState = STATE_LOW_POWER;

    // Publicar estado antes de dormir
    if (mqttConnected) {
        mqttClient.publishLog("WARN", "Batería crítica - Entrando en modo de ahorro");
        delay(500);
        mqttClient.disconnect();
    }

    // Apagar módulos
    audioDetector.stop();
    cameraHandler.stop();
    gsmController.powerOff();
    WiFi.disconnect();
    WiFi.mode(WIFI_OFF);

    // Deep sleep por 1 hora
    LOG_INFO("Entrando en deep sleep por 1 hora...");
    esp_sleep_enable_timer_wakeup(3600 * 1000000ULL); // 1 hora en microsegundos
    esp_deep_sleep_start();
}

/**
 * @brief Imprime información del sistema
 */
void printSystemInfo() {
    LOG_INFO("Chip: ESP32");
    LOG_INFO("CPU Freq: %d MHz", ESP.getCpuFreqMHz());
    LOG_INFO("Flash: %d bytes", ESP.getFlashChipSize());
    LOG_INFO("Heap libre: %d bytes", ESP.getFreeHeap());
    LOG_INFO("PSRAM: %d bytes", ESP.getPsramSize());

    uint64_t mac = ESP.getEfuseMac();
    LOG_INFO("MAC: %04X%08X", (uint16_t)(mac >> 32), (uint32_t)mac);
}

/**
 * @brief Parpadea el LED
 */
void blinkLED(uint8_t times, uint16_t delay_ms) {
    pinMode(LED_BUILTIN, OUTPUT);
    for (uint8_t i = 0; i < times; i++) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(delay_ms);
        digitalWrite(LED_BUILTIN, LOW);
        delay(delay_ms);
    }
}
