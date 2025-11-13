/**
 * @file battery_monitor.cpp
 * @brief Implementación del monitor de batería
 */

#include "battery_monitor.h"
#include <Arduino.h>

BatteryMonitor::BatteryMonitor()
    : initialized(false), power_save_mode(false), last_update(0),
      current_draw_ma(185), history_index(0) {
    // Inicializar historial
    for (uint8_t i = 0; i < 5; i++) {
        voltage_history[i] = 0.0;
    }
}

BatteryMonitor::~BatteryMonitor() {
}

bool BatteryMonitor::begin() {
    // Configurar pin ADC
    pinMode(BATTERY_ADC_PIN, INPUT);

    // Configurar atenuación del ADC para leer hasta ~3.6V
    analogSetAttenuation(ADC_11db);  // 0-3.6V

    // Primera lectura
    update();

    initialized = true;
    LOG_INFO("BatteryMonitor inicializado");
    return true;
}

void BatteryMonitor::update() {
    if (!initialized) return;

    unsigned long now = millis();
    if (now - last_update < 1000) {
        return;  // Actualizar máximo 1 vez por segundo
    }

    // Leer voltaje
    float voltage = readVoltage();
    updateHistory(voltage);

    // Usar voltaje promedio para estabilidad
    status.voltage = getAverageVoltage();

    // Calcular porcentaje
    status.percentage = voltageToPercentage(status.voltage);

    // Detectar si está cargando
    status.charging = detectCharging();

    // Verificar umbrales
    status.low = (status.percentage <= BATTERY_LOW_THRESHOLD);
    status.critical = (status.percentage <= BATTERY_CRITICAL_THRESHOLD);

    last_update = now;

    // Log periódico (cada 5 minutos)
    static unsigned long last_log = 0;
    if (now - last_log >= 300000) {
        LOG_INFO("Batería: %.2fV (%d%%) %s",
                 status.voltage, status.percentage,
                 status.charging ? "[Cargando]" : "");
        last_log = now;
    }

    // Advertencias
    if (status.critical && !status.charging) {
        static unsigned long last_warning = 0;
        if (now - last_warning >= 60000) {  // Cada minuto
            LOG_WARN("¡Batería crítica! %.2fV (%d%%)", status.voltage, status.percentage);
            last_warning = now;
        }
    }
}

BatteryStatus BatteryMonitor::getStatus() {
    return status;
}

float BatteryMonitor::getVoltage() {
    return status.voltage;
}

uint8_t BatteryMonitor::getPercentage() {
    return status.percentage;
}

bool BatteryMonitor::isLow() {
    return status.low;
}

bool BatteryMonitor::isCritical() {
    return status.critical;
}

bool BatteryMonitor::isCharging() {
    return status.charging;
}

void BatteryMonitor::setPowerSaveMode(bool enable) {
    power_save_mode = enable;
    if (enable) {
        LOG_INFO("Modo de ahorro de energía activado");
    }
}

bool BatteryMonitor::shouldEnterPowerSave() {
    return !status.charging && status.percentage <= BATTERY_LOW_THRESHOLD;
}

bool BatteryMonitor::shouldEnterDeepSleep() {
    return !status.charging && status.percentage <= BATTERY_EMERGENCY_THRESHOLD;
}

uint16_t BatteryMonitor::getEstimatedRuntime() {
    if (status.charging) {
        return 0;  // Cargando, tiempo ilimitado
    }

    // Capacidad de la batería en mAh (ejemplo: 5000mAh)
    const uint16_t BATTERY_CAPACITY = 5000;

    // Capacidad restante
    uint32_t remaining_mah = (BATTERY_CAPACITY * status.percentage) / 100;

    // Tiempo estimado en minutos
    uint16_t runtime_minutes = (remaining_mah * 60) / current_draw_ma;

    return runtime_minutes;
}

void BatteryMonitor::setCurrentDraw(uint16_t current_ma) {
    current_draw_ma = current_ma;
}

// ==================== MÉTODOS PRIVADOS ====================

float BatteryMonitor::readVoltage() {
    // Leer ADC (promedio de 10 lecturas)
    uint32_t adc_sum = 0;
    for (uint8_t i = 0; i < 10; i++) {
        adc_sum += analogRead(BATTERY_ADC_PIN);
        delayMicroseconds(100);
    }
    uint16_t adc_value = adc_sum / 10;

    // Convertir ADC a voltaje
    // ADC de 12 bits: 0-4095 -> 0-3.6V (con atenuación 11db)
    float voltage = (adc_value / 4095.0) * 3.6;

    // Aplicar factor del divisor de voltaje
    voltage *= BATTERY_VOLTAGE_DIVIDER;

    // Limitar a rango válido
    if (voltage < BATTERY_MIN_VOLTAGE) voltage = BATTERY_MIN_VOLTAGE;
    if (voltage > BATTERY_MAX_VOLTAGE) voltage = BATTERY_MAX_VOLTAGE;

    return voltage;
}

uint8_t BatteryMonitor::voltageToPercentage(float voltage) {
    // Curva de descarga de batería LiPo (aproximada)
    // 4.2V = 100%, 3.7V = 50%, 3.0V = 0%

    if (voltage >= 4.2) return 100;
    if (voltage <= 3.0) return 0;

    // Interpolación lineal por segmentos
    if (voltage >= 4.0) {
        // 4.0-4.2V -> 80-100%
        return 80 + (uint8_t)((voltage - 4.0) * 100.0);
    } else if (voltage >= 3.7) {
        // 3.7-4.0V -> 50-80%
        return 50 + (uint8_t)((voltage - 3.7) * 100.0);
    } else if (voltage >= 3.5) {
        // 3.5-3.7V -> 20-50%
        return 20 + (uint8_t)((voltage - 3.5) * 150.0);
    } else {
        // 3.0-3.5V -> 0-20%
        return (uint8_t)((voltage - 3.0) * 40.0);
    }
}

bool BatteryMonitor::detectCharging() {
    // Detectar carga mediante incremento de voltaje
    // Si el voltaje aumenta consistentemente, probablemente está cargando

    if (history_index < 3) {
        return false;  // No hay suficiente historial
    }

    // Comparar voltajes recientes
    float current_v = voltage_history[history_index];
    float prev_v = voltage_history[(history_index - 2 + 5) % 5];

    // Si el voltaje aumentó > 0.1V y está cerca del máximo
    if (current_v > prev_v + 0.1 && current_v > 4.0) {
        return true;
    }

    // Si está en voltaje máximo constante
    if (current_v >= 4.15) {
        return true;
    }

    return false;
}

float BatteryMonitor::getAverageVoltage() {
    float sum = 0.0;
    uint8_t count = 0;

    for (uint8_t i = 0; i < 5; i++) {
        if (voltage_history[i] > 0.0) {
            sum += voltage_history[i];
            count++;
        }
    }

    if (count == 0) return 0.0;
    return sum / count;
}

void BatteryMonitor::updateHistory(float voltage) {
    voltage_history[history_index] = voltage;
    history_index = (history_index + 1) % 5;
}
