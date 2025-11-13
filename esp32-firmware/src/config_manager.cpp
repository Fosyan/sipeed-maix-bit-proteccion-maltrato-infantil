/**
 * @file config_manager.cpp
 * @brief Implementación del gestor de configuración
 */

#include "config_manager.h"
#include <ArduinoJson.h>

// Definición de claves NVS
const char* ConfigManager::NVS_NAMESPACE = "childsafety";
const char* ConfigManager::KEY_WIFI_SSID = "wifi_ssid";
const char* ConfigManager::KEY_WIFI_PASS = "wifi_pass";
const char* ConfigManager::KEY_WIFI_ENABLED = "wifi_en";
const char* ConfigManager::KEY_MQTT_BROKER = "mqtt_broker";
const char* ConfigManager::KEY_MQTT_PORT = "mqtt_port";
const char* ConfigManager::KEY_MQTT_USER = "mqtt_user";
const char* ConfigManager::KEY_MQTT_PASS = "mqtt_pass";
const char* ConfigManager::KEY_MQTT_CLIENT_ID = "mqtt_id";
const char* ConfigManager::KEY_MQTT_TLS = "mqtt_tls";
const char* ConfigManager::KEY_MQTT_ENABLED = "mqtt_en";
const char* ConfigManager::KEY_GSM_APN = "gsm_apn";
const char* ConfigManager::KEY_GSM_USER = "gsm_user";
const char* ConfigManager::KEY_GSM_PASS = "gsm_pass";
const char* ConfigManager::KEY_GSM_PIN = "gsm_pin";
const char* ConfigManager::KEY_GSM_ENABLED = "gsm_en";
const char* ConfigManager::KEY_DEVICE_ID = "device_id";
const char* ConfigManager::KEY_ADMIN_PASS = "admin_pass";
const char* ConfigManager::KEY_FIRST_BOOT = "first_boot";
const char* ConfigManager::KEY_LOCATION = "location";
const char* ConfigManager::KEY_CUSTOM_MSG = "custom_msg";
const char* ConfigManager::KEY_AUTO_CALL = "auto_call";
const char* ConfigManager::KEY_AUTO_SMS = "auto_sms";
const char* ConfigManager::KEY_NUM_CONTACTS = "num_contacts";
const char* ConfigManager::KEY_AUDIO_THRESHOLD = "aud_thresh";
const char* ConfigManager::KEY_AUDIO_ENABLED = "aud_en";

ConfigManager::ConfigManager() : initialized(false) {
}

ConfigManager::~ConfigManager() {
    if (initialized) {
        preferences.end();
    }
}

bool ConfigManager::begin() {
    initialized = preferences.begin(NVS_NAMESPACE, false);
    if (!initialized) {
        LOG_ERROR("Error al abrir NVS");
        return false;
    }

    LOG_DEBUG("ConfigManager inicializado");
    return true;
}

bool ConfigManager::load() {
    if (!initialized) {
        LOG_ERROR("ConfigManager no inicializado");
        return false;
    }

    LOG_INFO("Cargando configuración desde NVS...");

    // Cargar configuración por secciones
    loadWiFiConfig();
    loadMQTTConfig();
    loadGSMConfig();
    loadEmergencyConfig();
    loadAudioConfig();

    // Cargar configuración general
    preferences.getString(KEY_DEVICE_ID, config.device_id, sizeof(config.device_id));
    preferences.getString(KEY_ADMIN_PASS, config.admin_password, sizeof(config.admin_password));
    config.first_boot = preferences.getBool(KEY_FIRST_BOOT, true);

    LOG_INFO("Configuración cargada. Device ID: %s", config.device_id);
    return true;
}

bool ConfigManager::save() {
    if (!initialized) {
        LOG_ERROR("ConfigManager no inicializado");
        return false;
    }

    LOG_INFO("Guardando configuración en NVS...");

    // Guardar por secciones
    saveWiFiConfig();
    saveMQTTConfig();
    saveGSMConfig();
    saveEmergencyConfig();
    saveAudioConfig();

    // Guardar configuración general
    preferences.putString(KEY_DEVICE_ID, config.device_id);
    preferences.putString(KEY_ADMIN_PASS, config.admin_password);
    preferences.putBool(KEY_FIRST_BOOT, config.first_boot);

    LOG_INFO("Configuración guardada correctamente");
    return true;
}

void ConfigManager::reset() {
    LOG_WARN("Restaurando configuración por defecto...");
    preferences.clear();
    config = SystemConfig();
    save();
}

SystemConfig& ConfigManager::getConfig() {
    return config;
}

bool ConfigManager::isFirstBoot() {
    return config.first_boot;
}

void ConfigManager::completeFirstSetup() {
    config.first_boot = false;
    preferences.putBool(KEY_FIRST_BOOT, false);
    LOG_INFO("Primera configuración completada");
}

bool ConfigManager::validate() {
    bool valid = true;

    // Validar WiFi
    if (config.wifi.enabled && strlen(config.wifi.ssid) == 0) {
        LOG_ERROR("Validación: WiFi habilitado pero sin SSID");
        valid = false;
    }

    // Validar MQTT
    if (config.mqtt.enabled && strlen(config.mqtt.broker) == 0) {
        LOG_ERROR("Validación: MQTT habilitado pero sin broker");
        valid = false;
    }

    // Validar contactos de emergencia
    if (config.emergency.num_contacts == 0) {
        LOG_WARN("Validación: No hay contactos de emergencia configurados");
    }

    return valid;
}

bool ConfigManager::exportToJson(char* json, size_t maxLen) {
    StaticJsonDocument<2048> doc;

    // WiFi
    JsonObject wifi = doc.createNestedObject("wifi");
    wifi["ssid"] = config.wifi.ssid;
    wifi["password"] = "********";  // No exportar contraseña
    wifi["enabled"] = config.wifi.enabled;

    // MQTT
    JsonObject mqtt = doc.createNestedObject("mqtt");
    mqtt["broker"] = config.mqtt.broker;
    mqtt["port"] = config.mqtt.port;
    mqtt["username"] = config.mqtt.username;
    mqtt["password"] = "********";
    mqtt["client_id"] = config.mqtt.client_id;
    mqtt["use_tls"] = config.mqtt.use_tls;
    mqtt["enabled"] = config.mqtt.enabled;

    // GSM
    JsonObject gsm = doc.createNestedObject("gsm");
    gsm["apn"] = config.gsm.apn;
    gsm["enabled"] = config.gsm.enabled;

    // Emergency
    JsonObject emergency = doc.createNestedObject("emergency");
    emergency["location"] = config.emergency.location_address;
    emergency["num_contacts"] = config.emergency.num_contacts;
    emergency["auto_call"] = config.emergency.auto_call_enabled;
    emergency["auto_sms"] = config.emergency.auto_sms_enabled;

    // Audio
    JsonObject audio = doc.createNestedObject("audio");
    audio["threshold"] = config.audio.threshold;
    audio["enabled"] = config.audio.enabled;

    // Device
    doc["device_id"] = config.device_id;
    doc["firmware"] = FIRMWARE_VERSION;

    size_t len = serializeJson(doc, json, maxLen);
    return (len > 0 && len < maxLen);
}

bool ConfigManager::importFromJson(const char* json) {
    StaticJsonDocument<2048> doc;
    DeserializationError error = deserializeJson(doc, json);

    if (error) {
        LOG_ERROR("Error al parsear JSON: %s", error.c_str());
        return false;
    }

    // Importar WiFi
    if (doc.containsKey("wifi")) {
        JsonObject wifi = doc["wifi"];
        if (wifi.containsKey("ssid")) {
            strncpy(config.wifi.ssid, wifi["ssid"], sizeof(config.wifi.ssid) - 1);
        }
        if (wifi.containsKey("password")) {
            strncpy(config.wifi.password, wifi["password"], sizeof(config.wifi.password) - 1);
        }
        if (wifi.containsKey("enabled")) {
            config.wifi.enabled = wifi["enabled"];
        }
    }

    // Importar MQTT
    if (doc.containsKey("mqtt")) {
        JsonObject mqtt = doc["mqtt"];
        if (mqtt.containsKey("broker")) {
            strncpy(config.mqtt.broker, mqtt["broker"], sizeof(config.mqtt.broker) - 1);
        }
        if (mqtt.containsKey("port")) {
            config.mqtt.port = mqtt["port"];
        }
        if (mqtt.containsKey("username")) {
            strncpy(config.mqtt.username, mqtt["username"], sizeof(config.mqtt.username) - 1);
        }
        if (mqtt.containsKey("password")) {
            strncpy(config.mqtt.password, mqtt["password"], sizeof(config.mqtt.password) - 1);
        }
        if (mqtt.containsKey("enabled")) {
            config.mqtt.enabled = mqtt["enabled"];
        }
    }

    // Guardar cambios
    return save();
}

// ==================== MÉTODOS PRIVADOS ====================

void ConfigManager::loadWiFiConfig() {
    preferences.getString(KEY_WIFI_SSID, config.wifi.ssid, sizeof(config.wifi.ssid));
    preferences.getString(KEY_WIFI_PASS, config.wifi.password, sizeof(config.wifi.password));
    config.wifi.enabled = preferences.getBool(KEY_WIFI_ENABLED, false);
}

void ConfigManager::loadMQTTConfig() {
    preferences.getString(KEY_MQTT_BROKER, config.mqtt.broker, sizeof(config.mqtt.broker));
    config.mqtt.port = preferences.getUShort(KEY_MQTT_PORT, MQTT_DEFAULT_PORT);
    preferences.getString(KEY_MQTT_USER, config.mqtt.username, sizeof(config.mqtt.username));
    preferences.getString(KEY_MQTT_PASS, config.mqtt.password, sizeof(config.mqtt.password));
    preferences.getString(KEY_MQTT_CLIENT_ID, config.mqtt.client_id, sizeof(config.mqtt.client_id));
    config.mqtt.use_tls = preferences.getBool(KEY_MQTT_TLS, false);
    config.mqtt.enabled = preferences.getBool(KEY_MQTT_ENABLED, false);
}

void ConfigManager::loadGSMConfig() {
    preferences.getString(KEY_GSM_APN, config.gsm.apn, sizeof(config.gsm.apn));
    preferences.getString(KEY_GSM_USER, config.gsm.apn_user, sizeof(config.gsm.apn_user));
    preferences.getString(KEY_GSM_PASS, config.gsm.apn_pass, sizeof(config.gsm.apn_pass));
    preferences.getString(KEY_GSM_PIN, config.gsm.pin, sizeof(config.gsm.pin));
    config.gsm.enabled = preferences.getBool(KEY_GSM_ENABLED, false);
}

void ConfigManager::loadEmergencyConfig() {
    preferences.getString(KEY_LOCATION, config.emergency.location_address,
                         sizeof(config.emergency.location_address));
    preferences.getString(KEY_CUSTOM_MSG, config.emergency.custom_message,
                         sizeof(config.emergency.custom_message));
    config.emergency.auto_call_enabled = preferences.getBool(KEY_AUTO_CALL, true);
    config.emergency.auto_sms_enabled = preferences.getBool(KEY_AUTO_SMS, true);
    config.emergency.num_contacts = preferences.getUChar(KEY_NUM_CONTACTS, 0);

    // Cargar contactos individuales
    for (uint8_t i = 0; i < config.emergency.num_contacts && i < MAX_EMERGENCY_CONTACTS; i++) {
        char key[32];
        snprintf(key, sizeof(key), "contact_%d_name", i);
        preferences.getString(key, config.emergency.contacts[i].name,
                            sizeof(config.emergency.contacts[i].name));

        snprintf(key, sizeof(key), "contact_%d_phone", i);
        preferences.getString(key, config.emergency.contacts[i].phone,
                            sizeof(config.emergency.contacts[i].phone));

        snprintf(key, sizeof(key), "contact_%d_prio", i);
        config.emergency.contacts[i].priority = preferences.getUChar(key, 3);
    }
}

void ConfigManager::loadAudioConfig() {
    config.audio.threshold = preferences.getUShort(KEY_AUDIO_THRESHOLD, AUDIO_THRESHOLD_DEFAULT);
    config.audio.enabled = preferences.getBool(KEY_AUDIO_ENABLED, true);
}

void ConfigManager::saveWiFiConfig() {
    preferences.putString(KEY_WIFI_SSID, config.wifi.ssid);
    preferences.putString(KEY_WIFI_PASS, config.wifi.password);
    preferences.putBool(KEY_WIFI_ENABLED, config.wifi.enabled);
}

void ConfigManager::saveMQTTConfig() {
    preferences.putString(KEY_MQTT_BROKER, config.mqtt.broker);
    preferences.putUShort(KEY_MQTT_PORT, config.mqtt.port);
    preferences.putString(KEY_MQTT_USER, config.mqtt.username);
    preferences.putString(KEY_MQTT_PASS, config.mqtt.password);
    preferences.putString(KEY_MQTT_CLIENT_ID, config.mqtt.client_id);
    preferences.putBool(KEY_MQTT_TLS, config.mqtt.use_tls);
    preferences.putBool(KEY_MQTT_ENABLED, config.mqtt.enabled);
}

void ConfigManager::saveGSMConfig() {
    preferences.putString(KEY_GSM_APN, config.gsm.apn);
    preferences.putString(KEY_GSM_USER, config.gsm.apn_user);
    preferences.putString(KEY_GSM_PASS, config.gsm.apn_pass);
    preferences.putString(KEY_GSM_PIN, config.gsm.pin);
    preferences.putBool(KEY_GSM_ENABLED, config.gsm.enabled);
}

void ConfigManager::saveEmergencyConfig() {
    preferences.putString(KEY_LOCATION, config.emergency.location_address);
    preferences.putString(KEY_CUSTOM_MSG, config.emergency.custom_message);
    preferences.putBool(KEY_AUTO_CALL, config.emergency.auto_call_enabled);
    preferences.putBool(KEY_AUTO_SMS, config.emergency.auto_sms_enabled);
    preferences.putUChar(KEY_NUM_CONTACTS, config.emergency.num_contacts);

    // Guardar contactos individuales
    for (uint8_t i = 0; i < config.emergency.num_contacts && i < MAX_EMERGENCY_CONTACTS; i++) {
        char key[32];
        snprintf(key, sizeof(key), "contact_%d_name", i);
        preferences.putString(key, config.emergency.contacts[i].name);

        snprintf(key, sizeof(key), "contact_%d_phone", i);
        preferences.putString(key, config.emergency.contacts[i].phone);

        snprintf(key, sizeof(key), "contact_%d_prio", i);
        preferences.putUChar(key, config.emergency.contacts[i].priority);
    }
}

void ConfigManager::saveAudioConfig() {
    preferences.putUShort(KEY_AUDIO_THRESHOLD, config.audio.threshold);
    preferences.putBool(KEY_AUDIO_ENABLED, config.audio.enabled);
}
