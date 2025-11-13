/**
 * @file emergency_handler.h
 * @brief Gestor de emergencias y alertas
 */

#ifndef EMERGENCY_HANDLER_H
#define EMERGENCY_HANDLER_H

#include "config.h"
#include "audio_detector.h"
#include "camera_handler.h"
#include "mqtt_client.h"
#include "gsm_controller.h"

class EmergencyHandler {
public:
    EmergencyHandler();
    ~EmergencyHandler();

    /**
     * @brief Inicializa el gestor de emergencias
     * @param config Configuración de emergencia
     * @param audio Detector de audio
     * @param camera Manejador de cámara
     * @param mqtt Cliente MQTT
     * @param gsm Controlador GSM
     * @return true si se inicializó correctamente
     */
    bool begin(const EmergencyConfig& config,
               AudioDetector* audio,
               CameraHandler* camera,
               MQTTClientWrapper* mqtt,
               GSMController* gsm);

    /**
     * @brief Procesa eventos de emergencia (llamar en loop)
     */
    void process();

    /**
     * @brief Dispara una alerta de emergencia
     * @param event Evento que causó la alerta
     */
    void triggerAlert(const AlertEvent& event);

    /**
     * @brief Cancela la alerta actual
     * @return true si se canceló correctamente
     */
    bool cancelAlert();

    /**
     * @brief Verifica si hay una emergencia activa
     * @return true si hay emergencia
     */
    bool isEmergencyActive();

    /**
     * @brief Obtiene el estado de la emergencia actual
     * @return Estado del sistema
     */
    SystemState getState();

    /**
     * @brief Test manual de alerta
     * @return true si se ejecutó correctamente
     */
    bool testAlert();

    /**
     * @brief Actualiza la configuración
     * @param config Nueva configuración
     */
    void updateConfig(const EmergencyConfig& config);

private:
    EmergencyConfig emergency_config;
    AudioDetector* audio_detector;
    CameraHandler* camera_handler;
    MQTTClientWrapper* mqtt_client;
    GSMController* gsm_controller;

    bool initialized;
    SystemState current_state;
    AlertEvent current_event;
    unsigned long alert_start_time;
    unsigned long last_activity_time;

    // Etapas de emergencia
    bool alert_triggered;
    bool mqtt_alert_sent;
    bool audio_recorded;
    bool images_captured;
    bool sms_sent;
    bool calls_made;

    // Datos capturados
    uint8_t* audio_buffer;
    size_t audio_buffer_size;
    camera_fb_t* captured_images[EMERGENCY_PHOTOS];
    uint8_t num_images_captured;

    /**
     * @brief Cambia el estado del sistema
     * @param new_state Nuevo estado
     */
    void changeState(SystemState new_state);

    /**
     * @brief Procesa estado de alerta
     */
    void processAlertState();

    /**
     * @brief Procesa estado de emergencia
     */
    void processEmergencyState();

    /**
     * @brief Graba audio de emergencia
     * @return true si se grabó correctamente
     */
    bool recordEmergencyAudio();

    /**
     * @brief Captura imágenes de emergencia
     * @return true si se capturaron correctamente
     */
    bool captureEmergencyImages();

    /**
     * @brief Envía alerta por MQTT
     * @return true si se envió correctamente
     */
    bool sendMQTTAlert();

    /**
     * @brief Envía imágenes por MQTT
     * @return true si se enviaron correctamente
     */
    bool sendMQTTImages();

    /**
     * @brief Envía SMS a todos los contactos
     * @return Número de SMS enviados
     */
    uint8_t sendSMSAlerts();

    /**
     * @brief Realiza llamadas a los contactos
     * @return Número de llamadas realizadas
     */
    uint8_t makeEmergencyCalls();

    /**
     * @brief Genera mensaje de SMS de emergencia
     * @param buffer Buffer de salida
     * @param max_len Tamaño máximo
     */
    void generateSMSMessage(char* buffer, size_t max_len);

    /**
     * @brief Genera mensaje de voz para llamada
     * @param buffer Buffer de salida
     * @param max_len Tamaño máximo
     */
    void generateVoiceMessage(char* buffer, size_t max_len);

    /**
     * @brief Libera recursos de emergencia
     */
    void cleanup();

    /**
     * @brief Verifica si debe cancelarse automáticamente
     * @return true si debe cancelarse
     */
    bool shouldAutoCancelAlert();

    /**
     * @brief Envía log de emergencia
     * @param message Mensaje de log
     */
    void logEmergency(const char* message);
};

#endif // EMERGENCY_HANDLER_H
