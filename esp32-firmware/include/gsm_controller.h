/**
 * @file gsm_controller.h
 * @brief Controlador del módulo GSM SIM7600
 */

#ifndef GSM_CONTROLLER_H
#define GSM_CONTROLLER_H

#include "config.h"
#include <TinyGsmClient.h>

class GSMController {
public:
    GSMController();
    ~GSMController();

    /**
     * @brief Inicializa el módulo GSM
     * @param config Configuración GSM
     * @return true si se inicializó correctamente
     */
    bool begin(const GSMConfig& config);

    /**
     * @brief Enciende el módulo GSM
     * @return true si se encendió correctamente
     */
    bool powerOn();

    /**
     * @brief Apaga el módulo GSM
     */
    void powerOff();

    /**
     * @brief Verifica si está registrado en la red
     * @return true si está registrado
     */
    bool isRegistered();

    /**
     * @brief Verifica si tiene conexión GPRS
     * @return true si tiene conexión
     */
    bool isConnected();

    /**
     * @brief Obtiene la intensidad de señal
     * @return Señal (0-31, 99=desconocido)
     */
    uint8_t getSignalQuality();

    /**
     * @brief Obtiene el operador actual
     * @param buffer Buffer para el nombre
     * @param max_len Tamaño máximo
     * @return true si se obtuvo correctamente
     */
    bool getOperator(char* buffer, size_t max_len);

    /**
     * @brief Envía un SMS
     * @param phone Número de teléfono
     * @param message Mensaje
     * @return true si se envió correctamente
     */
    bool sendSMS(const char* phone, const char* message);

    /**
     * @brief Realiza una llamada
     * @param phone Número de teléfono
     * @return true si se inició la llamada
     */
    bool makeCall(const char* phone);

    /**
     * @brief Cuelga la llamada actual
     * @return true si se colgó correctamente
     */
    bool hangUp();

    /**
     * @brief Verifica si hay una llamada en curso
     * @return true si hay llamada activa
     */
    bool isCallActive();

    /**
     * @brief Envía tonos DTMF durante una llamada
     * @param dtmf Tonos a enviar (0-9, *, #, A-D)
     * @return true si se enviaron correctamente
     */
    bool sendDTMF(const char* dtmf);

    /**
     * @brief Reproduce un archivo de audio (si está soportado)
     * @param file_path Ruta del archivo
     * @return true si se inició la reproducción
     */
    bool playAudio(const char* file_path);

    /**
     * @brief Conecta GPRS para datos
     * @return true si se conectó correctamente
     */
    bool connectGPRS();

    /**
     * @brief Desconecta GPRS
     */
    void disconnectGPRS();

    /**
     * @brief Obtiene la ubicación GPS (si disponible)
     * @param lat Latitud (output)
     * @param lon Longitud (output)
     * @return true si se obtuvo ubicación
     */
    bool getGPS(float& lat, float& lon);

    /**
     * @brief Obtiene el cliente TinyGsm para usar con MQTT
     * @return Referencia al cliente
     */
    TinyGsm& getModem();

    /**
     * @brief Modo de ahorro de energía
     * @param enable true para habilitar
     */
    void setPowerSaveMode(bool enable);

    /**
     * @brief Tarea de mantenimiento (llamar en loop)
     */
    void loop();

private:
    HardwareSerial* gsm_serial;
    TinyGsm* modem;
    GSMConfig gsm_config;
    bool initialized;
    bool powered_on;
    bool registered;
    bool gprs_connected;
    unsigned long last_status_check;
    uint8_t signal_quality;

    /**
     * @brief Espera respuesta del módem
     * @param expected Respuesta esperada
     * @param timeout Timeout en ms
     * @return true si se recibió la respuesta
     */
    bool waitForResponse(const char* expected, uint32_t timeout);

    /**
     * @brief Envía comando AT
     * @param cmd Comando
     * @return true si se envió correctamente
     */
    bool sendATCommand(const char* cmd);

    /**
     * @brief Verifica el estado de la SIM
     * @return true si la SIM está lista
     */
    bool checkSIM();

    /**
     * @brief Configura la red (APN, etc.)
     * @return true si se configuró correctamente
     */
    bool setupNetwork();

    /**
     * @brief Espera registro en la red
     * @param timeout Timeout en ms
     * @return true si se registró
     */
    bool waitForNetwork(uint32_t timeout);
};

#endif // GSM_CONTROLLER_H
