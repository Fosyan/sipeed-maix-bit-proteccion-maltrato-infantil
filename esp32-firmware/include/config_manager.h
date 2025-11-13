/**
 * @file config_manager.h
 * @brief Gestor de configuración persistente
 *
 * Maneja el almacenamiento y recuperación de configuración
 * en la memoria NVS (Non-Volatile Storage) del ESP32
 */

#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include "config.h"
#include <Preferences.h>

class ConfigManager {
public:
    ConfigManager();
    ~ConfigManager();

    /**
     * @brief Inicializa el gestor de configuración
     * @return true si se inicializó correctamente
     */
    bool begin();

    /**
     * @brief Carga la configuración desde NVS
     * @return true si se cargó correctamente
     */
    bool load();

    /**
     * @brief Guarda la configuración en NVS
     * @return true si se guardó correctamente
     */
    bool save();

    /**
     * @brief Restaura la configuración a valores por defecto
     */
    void reset();

    /**
     * @brief Obtiene la configuración actual
     * @return Referencia a la configuración del sistema
     */
    SystemConfig& getConfig();

    /**
     * @brief Verifica si es el primer arranque
     * @return true si es el primer arranque
     */
    bool isFirstBoot();

    /**
     * @brief Marca que la configuración inicial se completó
     */
    void completeFirstSetup();

    /**
     * @brief Valida la configuración actual
     * @return true si la configuración es válida
     */
    bool validate();

    /**
     * @brief Exporta la configuración a JSON
     * @param json Buffer donde se almacenará el JSON
     * @param maxLen Tamaño máximo del buffer
     * @return true si se exportó correctamente
     */
    bool exportToJson(char* json, size_t maxLen);

    /**
     * @brief Importa configuración desde JSON
     * @param json String JSON con la configuración
     * @return true si se importó correctamente
     */
    bool importFromJson(const char* json);

private:
    Preferences preferences;
    SystemConfig config;
    bool initialized;

    // Claves de almacenamiento en NVS
    static const char* NVS_NAMESPACE;
    static const char* KEY_WIFI_SSID;
    static const char* KEY_WIFI_PASS;
    static const char* KEY_WIFI_ENABLED;
    static const char* KEY_MQTT_BROKER;
    static const char* KEY_MQTT_PORT;
    static const char* KEY_MQTT_USER;
    static const char* KEY_MQTT_PASS;
    static const char* KEY_MQTT_CLIENT_ID;
    static const char* KEY_MQTT_TLS;
    static const char* KEY_MQTT_ENABLED;
    static const char* KEY_GSM_APN;
    static const char* KEY_GSM_USER;
    static const char* KEY_GSM_PASS;
    static const char* KEY_GSM_PIN;
    static const char* KEY_GSM_ENABLED;
    static const char* KEY_DEVICE_ID;
    static const char* KEY_ADMIN_PASS;
    static const char* KEY_FIRST_BOOT;
    static const char* KEY_LOCATION;
    static const char* KEY_CUSTOM_MSG;
    static const char* KEY_AUTO_CALL;
    static const char* KEY_AUTO_SMS;
    static const char* KEY_NUM_CONTACTS;
    static const char* KEY_AUDIO_THRESHOLD;
    static const char* KEY_AUDIO_ENABLED;

    /**
     * @brief Carga configuración WiFi
     */
    void loadWiFiConfig();

    /**
     * @brief Carga configuración MQTT
     */
    void loadMQTTConfig();

    /**
     * @brief Carga configuración GSM
     */
    void loadGSMConfig();

    /**
     * @brief Carga configuración de emergencia
     */
    void loadEmergencyConfig();

    /**
     * @brief Carga configuración de audio
     */
    void loadAudioConfig();

    /**
     * @brief Guarda configuración WiFi
     */
    void saveWiFiConfig();

    /**
     * @brief Guarda configuración MQTT
     */
    void saveMQTTConfig();

    /**
     * @brief Guarda configuración GSM
     */
    void saveGSMConfig();

    /**
     * @brief Guarda configuración de emergencia
     */
    void saveEmergencyConfig();

    /**
     * @brief Guarda configuración de audio
     */
    void saveAudioConfig();
};

#endif // CONFIG_MANAGER_H
