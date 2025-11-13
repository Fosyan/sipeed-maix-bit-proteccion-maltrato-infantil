# Arquitectura del Sistema de Protección Infantil

## Descripción General
Sistema de monitoreo y alerta temprana para protección contra maltrato infantil, basado en ESP32 con capacidades de:
- Detección de sonidos de auxilio/llanto
- Transmisión de video
- Alertas SMS y llamadas de emergencia
- Conectividad dual: WiFi + GSM/4G
- Panel de configuración web

## Componentes de Hardware

### 1. Microprocesador Principal
- **ESP32-CAM** (AI-Thinker)
  - WiFi 802.11 b/g/n
  - Bluetooth 4.2
  - Cámara OV2640 (2MP)
  - 4MB Flash
  - GPIO disponibles para expansión

### 2. Módulo de Comunicación Celular
- **SIM7600E** o **SIM7600SA**
  - LTE Cat 1 (compatible con China y Chile)
  - Bandas: B1/B3/B5/B7/B8/B20/B28
  - Voz (llamadas)
  - SMS
  - Datos (MQTT sobre red celular)
  - GPS integrado (opcional para localización)

### 3. Sensor de Audio
- **INMP441** (micrófono MEMS I2S)
  - Rango de frecuencia: 60Hz - 15kHz
  - SNR: 61dB
  - Sensibilidad: -26dBFS
  - Interfaz I2S digital

### 4. Sistema de Alimentación
- **Batería LiPo 3.7V 5000mAh** (autonomía ~24-48h)
- **Módulo TP4056** (carga de batería)
- **Convertidor DC-DC step-down** (5V para SIM7600)
- **Convertidor DC-DC** 3.3V para ESP32
- **Monitoreo de voltaje de batería** vía ADC

## Arquitectura de Software

### 1. Firmware ESP32 (C++/Arduino)

#### Módulos Principales:
```
esp32-firmware/
├── src/
│   ├── main.cpp                    # Programa principal
│   ├── audio_detector.cpp          # Detección de sonidos
│   ├── camera_handler.cpp          # Manejo de cámara
│   ├── gsm_controller.cpp          # Control módulo SIM
│   ├── mqtt_client.cpp             # Cliente MQTT
│   ├── config_manager.cpp          # Gestión de configuración
│   ├── web_server.cpp              # Servidor web de configuración
│   ├── battery_monitor.cpp         # Monitoreo de batería
│   └── emergency_handler.cpp       # Gestión de emergencias
├── include/
│   └── [headers correspondientes]
└── data/
    └── web/                        # Archivos HTML/CSS/JS
```

#### Funcionalidades:

**a) Detección de Sonidos (audio_detector.cpp)**
- Captura continua de audio vía I2S
- Análisis de frecuencia (FFT)
- Detección de patrones de llanto infantil (300-600 Hz)
- Detección de gritos de auxilio (1-3 kHz)
- Umbral de volumen configurable
- Sistema de confirmación (evitar falsos positivos)

**b) Gestión de Emergencias (emergency_handler.cpp)**
- Estados: Normal, Alerta, Emergencia Confirmada
- Secuencia de escalamiento:
  1. Detección inicial → Grabación de audio/video
  2. Confirmación (2-3 eventos en 1 minuto)
  3. Envío de alerta MQTT
  4. Captura de imagen/video
  5. Envío de SMS a números configurados
  6. Llamada telefónica con mensaje de voz (TTS)
  7. Transmisión continua hasta cancelación

**c) Módulo GSM (gsm_controller.cpp)**
- Inicialización del SIM7600
- Gestión de conexión de red (China/Chile)
- Envío de SMS con:
  - Tipo de alerta
  - Dirección configurada
  - Timestamp
  - Nivel de batería
  - Enlace a video (si disponible)
- Llamadas de voz con síntesis de mensaje:
  - "Alerta de emergencia en [dirección]"
  - "Situación: Llanto infantil detectado"
  - "Batería: XX%"
  - "Por favor, verificar inmediatamente"

**d) Cliente MQTT (mqtt_client.cpp)**
- Conexión a servidor MQTT (WiFi o GSM)
- Topics:
  - `device/[ID]/status` - Estado del dispositivo
  - `device/[ID]/alert` - Alertas de emergencia
  - `device/[ID]/audio` - Datos de audio
  - `device/[ID]/image` - Imágenes (Base64 o URL)
  - `device/[ID]/config` - Recepción de configuración remota
  - `device/[ID]/command` - Comandos remotos
- QoS configurable (recomendado: QoS 1 para alertas)
- Reconexión automática
- Buffer de mensajes offline

**e) Servidor Web de Configuración (web_server.cpp)**
- Modo AP (Access Point) para configuración inicial
- SSID: `ChildSafety-[ID]`
- Portal cautivo (192.168.4.1)
- Interfaz de configuración:
  - Credenciales WiFi
  - Servidor MQTT (host, puerto, usuario, contraseña)
  - Lista de números de emergencia (hasta 5)
  - Dirección del dispositivo
  - Umbrales de detección
  - Configuración APN (para GSM)
  - Test de conectividad

**f) Gestión de Cámara (camera_handler.cpp)**
- Configuración de resolución (SVGA 800x600 para balance)
- Captura de imágenes en eventos
- Streaming MJPEG opcional
- Compresión JPEG ajustable
- Envío vía MQTT o HTTP

**g) Monitoreo de Batería (battery_monitor.cpp)**
- Lectura de voltaje cada 5 minutos
- Alertas de batería baja (<20%, <10%, <5%)
- Modo de ahorro de energía
- Deep sleep cuando batería crítica

### 2. Panel Web de Configuración

#### Tecnologías:
- HTML5 + CSS3
- JavaScript (Vanilla, sin dependencias para tamaño reducido)
- Responsive design
- Almacenamiento en SPIFFS del ESP32

#### Pantallas:
1. **Inicio/Dashboard**
   - Estado de conexión (WiFi, GSM, MQTT)
   - Nivel de batería
   - Última alerta
   - Controles rápidos (test de audio, test de cámara)

2. **Configuración de Red**
   - WiFi SSID y contraseña
   - Configuración GSM/APN
   - Servidor MQTT

3. **Configuración de Emergencias**
   - Lista de números telefónicos
   - Prioridad de contactos
   - Mensaje personalizado
   - Dirección del dispositivo

4. **Configuración de Sensores**
   - Sensibilidad de audio
   - Umbrales de detección
   - Tiempo de confirmación
   - Configuración de cámara

5. **Logs y Diagnóstico**
   - Historial de eventos
   - Test de módulos
   - Información del sistema

## Flujo de Operación

### Modo Normal (Monitoreo)
```
1. Sistema en standby, monitoreando audio continuamente
2. WiFi conectado, MQTT enviando heartbeat cada 30s
3. GSM en modo idle (ahorro de energía)
4. Cámara en standby
5. Batería monitoreada cada 5 minutos
```

### Detección de Emergencia
```
1. Audio supera umbral → Análisis de frecuencia
2. Patrón coincide con llanto/auxilio → Contador +1
3. Si 2-3 eventos en 60s → EMERGENCIA
4. Acciones simultáneas:
   a) Grabar 10s de audio
   b) Capturar 3 fotos (1s intervalo)
   c) Enviar alerta MQTT
   d) Activar módulo GSM
   e) Enviar SMS a todos los contactos
   f) Iniciar llamadas en secuencia
   g) Continuar monitoreo intensivo
5. Esperar confirmación de cancelación (MQTT o llamada)
6. Volver a modo normal tras 30 min sin eventos
```

### Falla de WiFi
```
1. Detectar pérdida de WiFi
2. Intentar reconexión (3 intentos, 30s cada uno)
3. Si falla → Activar GSM como backup
4. MQTT sobre red celular
5. Continuar operación normal
```

### Batería Baja
```
1. <20% → Alerta a servidor MQTT
2. <10% → SMS de advertencia
3. <5% → Modo emergencia (solo detección, sin video)
4. <3% → Deep sleep, despertar cada 1h para check
```

## Protocolos de Comunicación

### MQTT
- **Broker**: Configurable por usuario
- **Puerto**: 1883 (sin TLS) o 8883 (con TLS)
- **Keep-alive**: 60s
- **Clean session**: False (para persistencia)

### SMS
**Formato de alerta:**
```
[ALERTA INFANTIL]
Hora: 13:45:30 13/11/2025
Tipo: Llanto detectado
Dirección: Calle Principal 123, Depto 4B, Santiago
Batería: 45%
Ver video: http://[servidor]/video/[id]
```

### Llamada de Voz
**Script de mensaje (TTS o grabado):**
```
"Atención. Alerta de emergencia.
Dispositivo de protección infantil activado.
Dirección: [DIRECCION_CONFIGURADA]
Situación detectada: [TIPO_ALERTA]
Nivel de batería: [PORCENTAJE]
Por favor, verifique la situación inmediatamente.
Repito..."
```

## Seguridad

1. **Autenticación Web**: Usuario/contraseña para panel de configuración
2. **MQTT TLS**: Opcional pero recomendado
3. **Datos cifrados**: Configuración almacenada en NVS cifrado
4. **Anti-tampering**: Detección de desconexión de alimentación → Alerta
5. **Validación de números**: Solo números configurados pueden cancelar alertas

## Consideraciones Específicas por País

### China
- **Operadores**: China Mobile, China Unicom, China Telecom
- **Bandas LTE**: B1, B3, B5, B8 (SIM7600 compatible)
- **SMS**: Codificación GB2312/UTF-8
- **Servidores MQTT**: Preferiblemente en Alibaba Cloud (baja latencia)

### Chile
- **Operadores**: Movistar, Entel, Claro, WOM
- **Bandas LTE**: B2, B4, B7, B28 (verificar SIM7600SA para B28)
- **Números de emergencia**: 133 (Carabineros), 134 (Bomberos)
- **Servidores MQTT**: AWS São Paulo o Santiago (baja latencia)

## Estimación de Consumo Energético

### Modo Normal
- ESP32-CAM: 180mA (promedio con WiFi)
- INMP441: 1mA
- SIM7600 idle: 3mA
- **Total: ~185mA**
- Autonomía con 5000mAh: ~27 horas

### Modo Emergencia
- ESP32-CAM + streaming: 300mA
- SIM7600 activo: 200mA (llamada/datos)
- **Total: ~500mA**
- Autonomía: ~10 horas

### Modo Ahorro (batería <10%)
- ESP32 deep sleep: 0.15mA
- **Total: ~5mA**
- Autonomía: ~1000 horas (solo para wake-up periódico)

## Roadmap de Desarrollo

### Fase 1: Core (Actual)
- ✅ Estructura del proyecto
- ⏳ Código base ESP32
- ⏳ Integración WiFi + MQTT
- ⏳ Panel de configuración web

### Fase 2: Sensores
- Detección de audio básica
- Integración de cámara
- Monitoreo de batería

### Fase 3: GSM
- Integración SIM7600
- Envío de SMS
- Llamadas de voz

### Fase 4: IA/ML
- Modelo de detección de llanto (TensorFlow Lite)
- Mejora de precisión
- Reducción de falsos positivos

### Fase 5: Producción
- PCB personalizado
- Carcasa 3D
- Certificaciones (CE, FCC)
- App móvil complementaria
