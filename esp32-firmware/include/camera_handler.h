/**
 * @file camera_handler.h
 * @brief Manejo de la cámara ESP32-CAM
 */

#ifndef CAMERA_HANDLER_H
#define CAMERA_HANDLER_H

#include "config.h"
#include "esp_camera.h"

class CameraHandler {
public:
    CameraHandler();
    ~CameraHandler();

    /**
     * @brief Inicializa la cámara
     * @return true si se inicializó correctamente
     */
    bool begin();

    /**
     * @brief Detiene la cámara
     */
    void stop();

    /**
     * @brief Captura una imagen
     * @return Puntero al frame buffer (llamar release después de usar)
     */
    camera_fb_t* captureImage();

    /**
     * @brief Libera el frame buffer
     * @param fb Frame buffer a liberar
     */
    void releaseImage(camera_fb_t* fb);

    /**
     * @brief Captura múltiples imágenes
     * @param count Número de imágenes
     * @param interval_ms Intervalo entre capturas
     * @param buffers Array de punteros donde almacenar las imágenes
     * @return Número de imágenes capturadas
     */
    uint8_t captureMultiple(uint8_t count, uint32_t interval_ms, camera_fb_t** buffers);

    /**
     * @brief Configura la resolución
     * @param framesize Tamaño del frame (ver esp_camera.h)
     */
    void setFrameSize(framesize_t framesize);

    /**
     * @brief Configura la calidad JPEG
     * @param quality Calidad (0-63, menor = mejor)
     */
    void setJpegQuality(uint8_t quality);

    /**
     * @brief Configura brillo
     * @param brightness Brillo (-2 a 2)
     */
    void setBrightness(int8_t brightness);

    /**
     * @brief Configura contraste
     * @param contrast Contraste (-2 a 2)
     */
    void setContrast(int8_t contrast);

    /**
     * @brief Configura saturación
     * @param saturation Saturación (-2 a 2)
     */
    void setSaturation(int8_t saturation);

    /**
     * @brief Habilita/deshabilita flash LED
     * @param enable true para encender
     */
    void setFlash(bool enable);

    /**
     * @brief Verifica si la cámara está inicializada
     * @return true si está lista
     */
    bool isReady();

    /**
     * @brief Obtiene información de la última captura
     * @param width Ancho (output)
     * @param height Alto (output)
     * @param size Tamaño en bytes (output)
     */
    void getLastCaptureInfo(uint32_t& width, uint32_t& height, size_t& size);

private:
    bool initialized;
    camera_config_t camera_config;
    sensor_t* sensor;
    uint32_t last_capture_width;
    uint32_t last_capture_height;
    size_t last_capture_size;

    /**
     * @brief Configura los pines de la cámara
     */
    void setupPins();

    /**
     * @brief Aplica configuración por defecto
     */
    void applyDefaultConfig();
};

#endif // CAMERA_HANDLER_H
