/**
 * @file camera_handler.cpp
 * @brief Implementación del manejador de cámara ESP32-CAM
 */

#include "camera_handler.h"

CameraHandler::CameraHandler()
    : initialized(false), sensor(nullptr),
      last_capture_width(0), last_capture_height(0), last_capture_size(0) {
}

CameraHandler::~CameraHandler() {
    if (initialized) {
        stop();
    }
}

bool CameraHandler::begin() {
    LOG_INFO("Inicializando cámara ESP32-CAM...");

    setupPins();
    applyDefaultConfig();

    // Inicializar cámara
    esp_err_t err = esp_camera_init(&camera_config);
    if (err != ESP_OK) {
        LOG_ERROR("Error al inicializar cámara: 0x%x", err);
        return false;
    }

    // Obtener sensor
    sensor = esp_camera_sensor_get();
    if (!sensor) {
        LOG_ERROR("Error al obtener sensor de cámara");
        return false;
    }

    // Configuraciones adicionales del sensor
    sensor->set_brightness(sensor, CAMERA_BRIGHTNESS);
    sensor->set_contrast(sensor, CAMERA_CONTRAST);
    sensor->set_saturation(sensor, CAMERA_SATURATION);
    sensor->set_whitebal(sensor, 1);       // Auto white balance
    sensor->set_awb_gain(sensor, 1);       // Auto white balance gain
    sensor->set_wb_mode(sensor, 0);        // Modo white balance
    sensor->set_exposure_ctrl(sensor, 1);  // Auto exposure
    sensor->set_aec2(sensor, 0);           // AEC2
    sensor->set_ae_level(sensor, 0);       // AE level
    sensor->set_aec_value(sensor, 300);    // Valor AEC
    sensor->set_gain_ctrl(sensor, 1);      // Auto gain
    sensor->set_agc_gain(sensor, 0);       // Ganancia AGC
    sensor->set_gainceiling(sensor, (gainceiling_t)0); // Techo de ganancia
    sensor->set_bpc(sensor, 0);            // Black pixel correction
    sensor->set_wpc(sensor, 1);            // White pixel correction
    sensor->set_raw_gma(sensor, 1);        // Raw gamma
    sensor->set_lenc(sensor, 1);           // Lens correction
    sensor->set_hmirror(sensor, 0);        // Espejo horizontal
    sensor->set_vflip(sensor, 0);          // Volteo vertical
    sensor->set_dcw(sensor, 1);            // DCW
    sensor->set_colorbar(sensor, 0);       // Barra de color (0=off)

    initialized = true;
    LOG_INFO("Cámara inicializada correctamente (OV2640)");
    return true;
}

void CameraHandler::stop() {
    if (initialized) {
        esp_camera_deinit();
        initialized = false;
        LOG_INFO("Cámara detenida");
    }
}

camera_fb_t* CameraHandler::captureImage() {
    if (!initialized) {
        LOG_ERROR("Cámara no inicializada");
        return nullptr;
    }

    // Capturar frame
    camera_fb_t* fb = esp_camera_fb_get();
    if (!fb) {
        LOG_ERROR("Error al capturar imagen");
        return nullptr;
    }

    // Guardar información de captura
    last_capture_width = fb->width;
    last_capture_height = fb->height;
    last_capture_size = fb->len;

    LOG_DEBUG("Imagen capturada: %dx%d (%d bytes, formato=%d)",
              fb->width, fb->height, fb->len, fb->format);

    return fb;
}

void CameraHandler::releaseImage(camera_fb_t* fb) {
    if (fb) {
        esp_camera_fb_return(fb);
    }
}

uint8_t CameraHandler::captureMultiple(uint8_t count, uint32_t interval_ms, camera_fb_t** buffers) {
    if (!initialized || !buffers) {
        return 0;
    }

    uint8_t captured = 0;
    for (uint8_t i = 0; i < count; i++) {
        buffers[i] = captureImage();
        if (buffers[i]) {
            captured++;
            if (i < count - 1) {
                delay(interval_ms);
            }
        } else {
            LOG_ERROR("Error capturando imagen %d/%d", i + 1, count);
            break;
        }
    }

    LOG_INFO("Capturadas %d/%d imágenes", captured, count);
    return captured;
}

void CameraHandler::setFrameSize(framesize_t framesize) {
    if (sensor) {
        sensor->set_framesize(sensor, framesize);
        LOG_DEBUG("Frame size configurado: %d", framesize);
    }
}

void CameraHandler::setJpegQuality(uint8_t quality) {
    if (sensor) {
        // Calidad: 0-63 (menor = mejor calidad, mayor tamaño)
        if (quality > 63) quality = 63;
        sensor->set_quality(sensor, quality);
        LOG_DEBUG("Calidad JPEG configurada: %d", quality);
    }
}

void CameraHandler::setBrightness(int8_t brightness) {
    if (sensor) {
        // Rango: -2 a 2
        if (brightness < -2) brightness = -2;
        if (brightness > 2) brightness = 2;
        sensor->set_brightness(sensor, brightness);
        LOG_DEBUG("Brillo configurado: %d", brightness);
    }
}

void CameraHandler::setContrast(int8_t contrast) {
    if (sensor) {
        // Rango: -2 a 2
        if (contrast < -2) contrast = -2;
        if (contrast > 2) contrast = 2;
        sensor->set_contrast(sensor, contrast);
        LOG_DEBUG("Contraste configurado: %d", contrast);
    }
}

void CameraHandler::setSaturation(int8_t saturation) {
    if (sensor) {
        // Rango: -2 a 2
        if (saturation < -2) saturation = -2;
        if (saturation > 2) saturation = 2;
        sensor->set_saturation(sensor, saturation);
        LOG_DEBUG("Saturación configurada: %d", saturation);
    }
}

void CameraHandler::setFlash(bool enable) {
    // ESP32-CAM tiene un LED flash en GPIO 4
    const int FLASH_GPIO = 4;
    pinMode(FLASH_GPIO, OUTPUT);
    digitalWrite(FLASH_GPIO, enable ? HIGH : LOW);
    LOG_DEBUG("Flash LED: %s", enable ? "ON" : "OFF");
}

bool CameraHandler::isReady() {
    return initialized;
}

void CameraHandler::getLastCaptureInfo(uint32_t& width, uint32_t& height, size_t& size) {
    width = last_capture_width;
    height = last_capture_height;
    size = last_capture_size;
}

// ==================== MÉTODOS PRIVADOS ====================

void CameraHandler::setupPins() {
    camera_config.pin_pwdn = PWDN_GPIO_NUM;
    camera_config.pin_reset = RESET_GPIO_NUM;
    camera_config.pin_xclk = XCLK_GPIO_NUM;
    camera_config.pin_sscb_sda = SIOD_GPIO_NUM;
    camera_config.pin_sscb_scl = SIOC_GPIO_NUM;

    camera_config.pin_d7 = Y9_GPIO_NUM;
    camera_config.pin_d6 = Y8_GPIO_NUM;
    camera_config.pin_d5 = Y7_GPIO_NUM;
    camera_config.pin_d4 = Y6_GPIO_NUM;
    camera_config.pin_d3 = Y5_GPIO_NUM;
    camera_config.pin_d2 = Y4_GPIO_NUM;
    camera_config.pin_d1 = Y3_GPIO_NUM;
    camera_config.pin_d0 = Y2_GPIO_NUM;
    camera_config.pin_vsync = VSYNC_GPIO_NUM;
    camera_config.pin_href = HREF_GPIO_NUM;
    camera_config.pin_pclk = PCLK_GPIO_NUM;
}

void CameraHandler::applyDefaultConfig() {
    // Configuración de clock
    camera_config.xclk_freq_hz = 20000000;  // 20MHz
    camera_config.ledc_timer = LEDC_TIMER_0;
    camera_config.ledc_channel = LEDC_CHANNEL_0;

    // Configuración de imagen
    camera_config.pixel_format = PIXFORMAT_JPEG;  // JPEG para transmisión
    camera_config.frame_size = CAMERA_FRAME_SIZE; // SVGA (800x600)
    camera_config.jpeg_quality = CAMERA_JPEG_QUALITY;  // 12 (0-63)
    camera_config.fb_count = 2;  // 2 frame buffers para mayor velocidad

    // PSRAM
    camera_config.fb_location = CAMERA_FB_IN_PSRAM;
    camera_config.grab_mode = CAMERA_GRAB_LATEST;  // Obtener el frame más reciente
}
