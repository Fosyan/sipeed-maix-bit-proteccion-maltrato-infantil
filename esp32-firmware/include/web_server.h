/**
 * @file web_server.h
 * @brief Servidor web para configuración del dispositivo
 */

#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include "config.h"
#include "config_manager.h"
#include <ESPAsyncWebServer.h>
#include <WiFi.h>

class WebServerHandler {
public:
    WebServerHandler();
    ~WebServerHandler();

    /**
     * @brief Inicializa el servidor web
     * @param config_mgr Gestor de configuración
     * @return true si se inicializó correctamente
     */
    bool begin(ConfigManager* config_mgr);

    /**
     * @brief Detiene el servidor
     */
    void stop();

    /**
     * @brief Inicia modo Access Point para configuración
     * @param device_id ID del dispositivo
     * @return true si se inició correctamente
     */
    bool startConfigAP(const char* device_id);

    /**
     * @brief Detiene el modo AP
     */
    void stopConfigAP();

    /**
     * @brief Verifica si el servidor está activo
     * @return true si está activo
     */
    bool isRunning();

    /**
     * @brief Verifica si está en modo AP
     * @return true si está en modo AP
     */
    bool isAPMode();

    /**
     * @brief Obtiene el SSID del AP
     * @param buffer Buffer de salida
     * @param max_len Tamaño máximo
     */
    void getAPSSID(char* buffer, size_t max_len);

    /**
     * @brief Obtiene la IP del servidor
     * @return Dirección IP como String
     */
    String getServerIP();

    /**
     * @brief Número de clientes conectados al AP
     * @return Cantidad de clientes
     */
    uint8_t getConnectedClients();

private:
    AsyncWebServer* server;
    ConfigManager* config_manager;
    bool running;
    bool ap_mode;
    char ap_ssid[32];
    IPAddress server_ip;

    /**
     * @brief Configura todas las rutas del servidor
     */
    void setupRoutes();

    /**
     * @brief Maneja la página principal
     */
    void handleRoot(AsyncWebServerRequest* request);

    /**
     * @brief Maneja GET de configuración actual
     */
    void handleGetConfig(AsyncWebServerRequest* request);

    /**
     * @brief Maneja POST de nueva configuración
     */
    void handlePostConfig(AsyncWebServerRequest* request);

    /**
     * @brief Maneja test de conectividad WiFi
     */
    void handleTestWiFi(AsyncWebServerRequest* request);

    /**
     * @brief Maneja test de MQTT
     */
    void handleTestMQTT(AsyncWebServerRequest* request);

    /**
     * @brief Maneja test de GSM
     */
    void handleTestGSM(AsyncWebServerRequest* request);

    /**
     * @brief Maneja test de audio
     */
    void handleTestAudio(AsyncWebServerRequest* request);

    /**
     * @brief Maneja captura de imagen de test
     */
    void handleTestCamera(AsyncWebServerRequest* request);

    /**
     * @brief Maneja test de SMS
     */
    void handleTestSMS(AsyncWebServerRequest* request);

    /**
     * @brief Maneja obtención de estado del sistema
     */
    void handleGetStatus(AsyncWebServerRequest* request);

    /**
     * @brief Maneja obtención de logs
     */
    void handleGetLogs(AsyncWebServerRequest* request);

    /**
     * @brief Maneja reinicio del dispositivo
     */
    void handleReboot(AsyncWebServerRequest* request);

    /**
     * @brief Maneja reset a valores por defecto
     */
    void handleFactoryReset(AsyncWebServerRequest* request);

    /**
     * @brief Verifica autenticación
     * @param request Request HTTP
     * @return true si está autenticado
     */
    bool checkAuthentication(AsyncWebServerRequest* request);

    /**
     * @brief Genera respuesta de error
     * @param request Request HTTP
     * @param code Código HTTP
     * @param message Mensaje de error
     */
    void sendError(AsyncWebServerRequest* request, int code, const char* message);

    /**
     * @brief Genera respuesta JSON
     * @param request Request HTTP
     * @param json String JSON
     */
    void sendJSON(AsyncWebServerRequest* request, const String& json);

    /**
     * @brief Genera HTML de la interfaz
     * @return HTML como String
     */
    String generateHTML();

    /**
     * @brief Genera CSS de la interfaz
     * @return CSS como String
     */
    String generateCSS();

    /**
     * @brief Genera JavaScript de la interfaz
     * @return JavaScript como String
     */
    String generateJavaScript();
};

#endif // WEB_SERVER_H
