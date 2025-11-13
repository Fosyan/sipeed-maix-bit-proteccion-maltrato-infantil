/**
 * @file battery_monitor.h
 * @brief Monitor de batería y gestión de energía
 */

#ifndef BATTERY_MONITOR_H
#define BATTERY_MONITOR_H

#include "config.h"

class BatteryMonitor {
public:
    BatteryMonitor();
    ~BatteryMonitor();

    /**
     * @brief Inicializa el monitor de batería
     * @return true si se inicializó correctamente
     */
    bool begin();

    /**
     * @brief Actualiza el estado de la batería
     */
    void update();

    /**
     * @brief Obtiene el estado actual de la batería
     * @return Estado de batería
     */
    BatteryStatus getStatus();

    /**
     * @brief Obtiene el voltaje de la batería
     * @return Voltaje en V
     */
    float getVoltage();

    /**
     * @brief Obtiene el porcentaje de batería
     * @return Porcentaje (0-100)
     */
    uint8_t getPercentage();

    /**
     * @brief Verifica si la batería está baja
     * @return true si está baja
     */
    bool isLow();

    /**
     * @brief Verifica si la batería está crítica
     * @return true si está crítica
     */
    bool isCritical();

    /**
     * @brief Verifica si está cargando
     * @return true si está cargando
     */
    bool isCharging();

    /**
     * @brief Habilita modo de ahorro de energía
     * @param enable true para habilitar
     */
    void setPowerSaveMode(bool enable);

    /**
     * @brief Verifica si debe entrar en modo de ahorro
     * @return true si debe activarse
     */
    bool shouldEnterPowerSave();

    /**
     * @brief Verifica si debe entrar en deep sleep
     * @return true si debe activarse
     */
    bool shouldEnterDeepSleep();

    /**
     * @brief Calcula tiempo estimado de autonomía
     * @return Minutos de autonomía estimada
     */
    uint16_t getEstimatedRuntime();

    /**
     * @brief Registra el consumo actual para cálculo de autonomía
     * @param current_ma Consumo en mA
     */
    void setCurrentDraw(uint16_t current_ma);

private:
    BatteryStatus status;
    bool initialized;
    bool power_save_mode;
    unsigned long last_update;
    uint16_t current_draw_ma;

    // Historial para suavizado de lecturas
    float voltage_history[5];
    uint8_t history_index;

    /**
     * @brief Lee el voltaje del ADC
     * @return Voltaje en V
     */
    float readVoltage();

    /**
     * @brief Convierte voltaje a porcentaje
     * @param voltage Voltaje en V
     * @return Porcentaje (0-100)
     */
    uint8_t voltageToPercentage(float voltage);

    /**
     * @brief Detecta si está cargando
     * @return true si está cargando
     */
    bool detectCharging();

    /**
     * @brief Calcula voltaje promedio del historial
     * @return Voltaje promedio
     */
    float getAverageVoltage();

    /**
     * @brief Actualiza el historial de voltaje
     * @param voltage Nuevo voltaje
     */
    void updateHistory(float voltage);
};

#endif // BATTERY_MONITOR_H
