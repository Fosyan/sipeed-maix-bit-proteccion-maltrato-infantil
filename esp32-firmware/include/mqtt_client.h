/**
 * @file mqtt_client.h
 * @brief Cliente MQTT para comunicación con servidor
 */

#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include "config.h"
#include <PubSubClient.h>
#include <WiFi.h>

// Callback para mensajes recibidos
typedef void (*MQTTMessageCallback)(const char* topic, const char* payload);

class MQTTClientWrapper {
public:
    MQTTClientWrapper();
    ~MQTTClientWrapper();

    /**
     * @brief Inicializa el cliente MQTT
     * @param config Configuración MQTT
     * @param callback Función callback para mensajes
     * @return true si se inicializó correctamente
     */
    bool begin(const MQTTConfig& config, MQTTMessageCallback callback);

    /**
     * @brief Conecta al broker MQTT
     * @return true si se conectó correctamente
     */
    bool connect();

    /**
     * @brief Desconecta del broker
     */
    void disconnect();

    /**
     * @brief Verifica si está conectado
     * @return true si está conectado
     */
    bool isConnected();

    /**
     * @brief Mantiene la conexión activa (llamar en loop)
     */
    void loop();

    /**
     * @brief Publica un mensaje
     * @param topic Tópico (puede usar %s para device_id)
     * @param payload Mensaje
     * @param retained Mensaje retenido
     * @return true si se publicó correctamente
     */
    bool publish(const char* topic, const char* payload, bool retained = false);

    /**
     * @brief Publica datos binarios
     * @param topic Tópico
     * @param payload Datos binarios
     * @param length Tamaño de datos
     * @return true si se publicó correctamente
     */
    bool publishBinary(const char* topic, const uint8_t* payload, size_t length);

    /**
     * @brief Suscribe a un tópico
     * @param topic Tópico
     * @return true si se suscribió correctamente
     */
    bool subscribe(const char* topic);

    /**
     * @brief Publica estado del dispositivo
     * @param connectivity Estado de conectividad
     * @param battery Estado de batería
     * @param state Estado del sistema
     * @return true si se publicó correctamente
     */
    bool publishStatus(const ConnectivityStatus& connectivity,
                      const BatteryStatus& battery,
                      SystemState state);

    /**
     * @brief Publica alerta de emergencia
     * @param event Evento de alerta
     * @return true si se publicó correctamente
     */
    bool publishAlert(const AlertEvent& event);

    /**
     * @brief Publica imagen (Base64)
     * @param image_data Datos de imagen
     * @param size Tamaño
     * @return true si se publicó correctamente
     */
    bool publishImage(const uint8_t* image_data, size_t size);

    /**
     * @brief Publica log
     * @param level Nivel (INFO, WARN, ERROR)
     * @param message Mensaje
     * @return true si se publicó correctamente
     */
    bool publishLog(const char* level, const char* message);

private:
    WiFiClient wifi_client;
    PubSubClient mqtt_client;
    MQTTConfig mqtt_config;
    MQTTMessageCallback message_callback;
    bool initialized;
    unsigned long last_reconnect_attempt;
    char device_id[32];

    /**
     * @brief Callback interno de PubSubClient
     */
    static void internalCallback(char* topic, byte* payload, unsigned int length);

    /**
     * @brief Instancia estática para callback
     */
    static MQTTClientWrapper* instance;

    /**
     * @brief Formatea un tópico con el device_id
     * @param topic_template Plantilla del tópico
     * @param output Buffer de salida
     * @param max_len Tamaño máximo
     */
    void formatTopic(const char* topic_template, char* output, size_t max_len);

    /**
     * @brief Genera el LWT (Last Will Testament)
     */
    void setupLWT();
};

#endif // MQTT_CLIENT_H
