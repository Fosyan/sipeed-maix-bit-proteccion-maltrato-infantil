/**
 * @file audio_detector.h
 * @brief Detector de sonidos de emergencia infantil
 *
 * Analiza audio en tiempo real para detectar:
 * - Llanto de bebés
 * - Gritos de auxilio
 * - Ruidos fuertes anormales
 */

#ifndef AUDIO_DETECTOR_H
#define AUDIO_DETECTOR_H

#include "config.h"
#include <driver/i2s.h>

class AudioDetector {
public:
    AudioDetector();
    ~AudioDetector();

    /**
     * @brief Inicializa el detector de audio (I2S)
     * @param config Configuración de audio
     * @return true si se inicializó correctamente
     */
    bool begin(const AudioConfig& config);

    /**
     * @brief Detiene el detector de audio
     */
    void stop();

    /**
     * @brief Actualiza la configuración
     * @param config Nueva configuración
     */
    void updateConfig(const AudioConfig& config);

    /**
     * @brief Tarea de procesamiento de audio (llamar en loop)
     */
    void process();

    /**
     * @brief Obtiene el último evento detectado
     * @return Evento de alerta o ALERT_NONE si no hay
     */
    AlertEvent getLastEvent();

    /**
     * @brief Limpia el evento actual
     */
    void clearEvent();

    /**
     * @brief Obtiene el nivel de audio actual (0-32768)
     * @return Nivel de audio
     */
    uint16_t getAudioLevel();

    /**
     * @brief Obtiene la frecuencia dominante actual (Hz)
     * @return Frecuencia en Hz
     */
    uint16_t getDominantFrequency();

    /**
     * @brief Verifica si hay un evento pendiente
     * @return true si hay evento sin procesar
     */
    bool hasEvent();

    /**
     * @brief Inicia grabación de audio para emergencia
     * @param duration_secs Duración en segundos
     * @return true si se inició correctamente
     */
    bool startRecording(uint8_t duration_secs);

    /**
     * @brief Detiene la grabación
     */
    void stopRecording();

    /**
     * @brief Verifica si está grabando
     * @return true si está grabando
     */
    bool isRecording();

    /**
     * @brief Obtiene el buffer de grabación
     * @param size Tamaño del buffer (output)
     * @return Puntero al buffer o nullptr
     */
    uint8_t* getRecordingBuffer(size_t& size);

private:
    AudioConfig audio_config;
    bool initialized;
    bool enabled;
    bool recording;

    // I2S
    i2s_port_t i2s_port;
    int16_t* audio_buffer;
    size_t audio_buffer_size;

    // Detección
    AlertEvent current_event;
    bool event_pending;
    uint16_t current_audio_level;
    uint16_t current_frequency;

    // Confirmación de eventos
    uint8_t detection_count;
    unsigned long last_detection_time;
    unsigned long confirmation_window_start;

    // Grabación
    uint8_t* recording_buffer;
    size_t recording_size;
    size_t recording_max_size;
    unsigned long recording_start_time;
    uint8_t recording_duration;

    /**
     * @brief Configura el periférico I2S
     * @return true si se configuró correctamente
     */
    bool setupI2S();

    /**
     * @brief Lee datos del micrófono
     * @param buffer Buffer donde almacenar datos
     * @param size Tamaño a leer
     * @return Bytes leídos
     */
    size_t readAudio(int16_t* buffer, size_t size);

    /**
     * @brief Calcula el nivel de audio RMS
     * @param buffer Buffer de audio
     * @param size Tamaño del buffer
     * @return Nivel RMS (0-32768)
     */
    uint16_t calculateRMS(int16_t* buffer, size_t size);

    /**
     * @brief Encuentra la frecuencia dominante mediante FFT simplificada
     * @param buffer Buffer de audio
     * @param size Tamaño del buffer
     * @return Frecuencia en Hz
     */
    uint16_t findDominantFrequency(int16_t* buffer, size_t size);

    /**
     * @brief Analiza si el audio corresponde a llanto
     * @param level Nivel de audio
     * @param frequency Frecuencia dominante
     * @return true si detecta llanto
     */
    bool isCrying(uint16_t level, uint16_t frequency);

    /**
     * @brief Analiza si el audio corresponde a grito
     * @param level Nivel de audio
     * @param frequency Frecuencia dominante
     * @return true si detecta grito
     */
    bool isScreaming(uint16_t level, uint16_t frequency);

    /**
     * @brief Procesa un evento detectado
     * @param type Tipo de alerta
     * @param level Nivel de audio
     * @param frequency Frecuencia
     */
    void processDetection(AlertType type, uint16_t level, uint16_t frequency);

    /**
     * @brief Resetea el contador de confirmación
     */
    void resetConfirmation();
};

#endif // AUDIO_DETECTOR_H
