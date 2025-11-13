# Guía de Instalación - Sistema de Protección Infantil

## Requisitos Previos

### Software
- **PlatformIO IDE** (recomendado) o **Arduino IDE**
- **Drivers USB-Serial**: CP210x o CH340 (según tu adaptador FTDI)
- **Python 3.x** (para herramientas de PlatformIO)
- **Git** (para clonar el repositorio)

### Hardware Necesario
Ver archivo `hardware/COMPONENTES.md` para lista completa.

**Componentes principales:**
- ESP32-CAM (AI-Thinker)
- Módulo SIM7600E/SA (4G LTE)
- Micrófono INMP441 (I2S)
- Batería LiPo 3.7V 5000mAh
- Módulo TP4056 (cargador)
- Convertidores DC-DC (3.3V y 5V)
- Cables, resistencias, PCB protoboard

### Conocimientos Recomendados
- Programación en C/C++
- Electrónica básica
- Soldadura (para ensamblaje final)
- Uso de multímetro

---

## Instalación del Software

### Opción 1: PlatformIO (Recomendado)

1. **Instalar Visual Studio Code**
   ```bash
   # Linux (Ubuntu/Debian)
   sudo snap install code --classic

   # macOS
   brew install --cask visual-studio-code

   # Windows: Descargar de https://code.visualstudio.com/
   ```

2. **Instalar PlatformIO Extension**
   - Abrir VS Code
   - Ir a Extensions (Ctrl+Shift+X)
   - Buscar "PlatformIO IDE"
   - Instalar

3. **Clonar el Repositorio**
   ```bash
   git clone https://github.com/tuusuario/sipeed-maix-bit-proteccion-maltrato-infantil.git
   cd sipeed-maix-bit-proteccion-maltrato-infantil
   ```

4. **Abrir el Proyecto**
   - File → Open Folder
   - Seleccionar la carpeta `esp32-firmware`
   - PlatformIO detectará automáticamente el archivo `platformio.ini`

5. **Instalar Dependencias**
   ```bash
   # PlatformIO instalará automáticamente las librerías al compilar
   pio lib install
   ```

### Opción 2: Arduino IDE

1. **Instalar Arduino IDE 2.x**
   - Descargar de: https://www.arduino.cc/en/software

2. **Agregar Soporte ESP32**
   - File → Preferences
   - En "Additional Boards Manager URLs" agregar:
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Tools → Board → Boards Manager
   - Buscar "esp32" e instalar "esp32 by Espressif Systems"

3. **Instalar Librerías**
   - Tools → Manage Libraries
   - Buscar e instalar:
     - PubSubClient
     - ArduinoJson
     - ESP Async WebServer
     - AsyncTCP
     - TinyGSM
     - WiFiManager

4. **Configurar Board**
   - Tools → Board → ESP32 Arduino → AI Thinker ESP32-CAM
   - Tools → Partition Scheme → Huge APP (3MB No OTA/1MB SPIFFS)

---

## Ensamblaje del Hardware

### Paso 1: Preparar el ESP32-CAM

1. **Verificar el módulo**
   - Inspeccionar visualmente por daños
   - Verificar que la cámara esté conectada correctamente
   - Comprobar que tenga módulo de antena WiFi

2. **Conexión para programación**
   ```
   FTDI/USB-TTL → ESP32-CAM
   --------------------------
   GND          → GND
   5V           → 5V
   TX           → U0R (RX)
   RX           → U0T (TX)
   ```

   **IMPORTANTE**: Para entrar en modo programación:
   - Conectar GPIO0 a GND
   - Presionar botón RST
   - Desconectar GPIO0 de GND después de iniciar la programación

### Paso 2: Conectar el Micrófono INMP441

```
INMP441 → ESP32-CAM
-------------------
VDD     → 3.3V
GND     → GND
WS      → GPIO 15 (I2S_WS)
SD      → GPIO 13 (I2S_SD)
SCK     → GPIO 14 (I2S_SCK)
L/R     → GND (canal izquierdo)
```

### Paso 3: Conectar el Módulo SIM7600

```
SIM7600 → ESP32-CAM
-------------------
VCC     → 5V (desde convertidor DC-DC)
GND     → GND común
TX      → GPIO 3 (RX del ESP32)
RX      → GPIO 1 (TX del ESP32)
PWR_KEY → GPIO 2
RESET   → GPIO 4
```

**IMPORTANTE**:
- El SIM7600 requiere 5V y puede consumir hasta 2A en picos
- Usar un convertidor DC-DC adecuado
- Agregar capacitor de 1000µF en la línea de 5V

### Paso 4: Sistema de Alimentación

```
Batería LiPo (3.7V) →
    TP4056 (carga) →
        ├─→ Convertidor DC-DC 3.3V → ESP32-CAM (3.3V)
        └─→ Convertidor DC-DC 5V   → SIM7600 (5V)
```

**Circuito de monitoreo de batería:**
```
Batería (+) ─┬─→ [R1: 10kΩ] ─┬─→ GPIO33 (ADC)
             │                │
           Carga          [R2: 10kΩ]
                              │
                             GND
```

### Paso 5: Ensamblaje Final

1. **Soldadura de componentes**
   - Soldar todos los cables siguiendo el esquema
   - Usar cables de colores para identificar fácilmente
   - Verificar continuidad con multímetro

2. **Aislamiento**
   - Aplicar termoencogible en conexiones expuestas
   - Usar cinta aislante donde sea necesario

3. **Montaje en caja**
   - Usar una caja plástica (recomendado: 120x80x40mm)
   - Hacer orificios para:
     - Cámara
     - Micrófono
     - LEDs de estado
     - Puerto de carga USB
     - Antenas (WiFi y GSM)
   - Fijar componentes con adhesivo o tornillos

---

## Programación del ESP32-CAM

### Método 1: PlatformIO

1. **Conectar ESP32-CAM en modo programación**
   - Conectar GPIO0 a GND
   - Presionar RST
   - Conectar USB

2. **Compilar y subir**
   ```bash
   cd esp32-firmware
   pio run -t upload
   ```

3. **Monitorear serial**
   ```bash
   pio device monitor -b 115200
   ```

### Método 2: Arduino IDE

1. **Abrir el sketch principal**
   - File → Open
   - Navegar a `esp32-firmware/src/main.cpp`
   - Renombrar a `main.ino` si es necesario

2. **Verificar configuración**
   - Tools → Board → AI Thinker ESP32-CAM
   - Tools → Port → (seleccionar puerto COM/ttyUSB)
   - Tools → Upload Speed → 921600

3. **Subir el código**
   - Poner ESP32-CAM en modo programación
   - Sketch → Upload

---

## Configuración Inicial

### Primera vez

1. **Encender el dispositivo**
   - El ESP32-CAM arrancará en modo configuración
   - Se creará un Access Point WiFi

2. **Conectarse al AP**
   ```
   SSID: ChildSafety-XXXXXXXX
   Contraseña: config123
   ```

3. **Acceder al panel de configuración**
   - Abrir navegador web
   - Ir a: `http://192.168.4.1`

4. **Configurar WiFi**
   - Ingresar SSID y contraseña de tu red
   - Guardar configuración

5. **Configurar MQTT**
   ```
   Broker: tu-servidor-mqtt.com
   Puerto: 1883 (o 8883 para TLS)
   Usuario: (tu usuario)
   Contraseña: (tu contraseña)
   ```

6. **Configurar GSM**
   ```
   APN: internet (o el de tu operador)
   PIN: (si tu SIM lo requiere)
   ```

7. **Agregar contactos de emergencia**
   ```
   Nombre: Mamá
   Teléfono: +56912345678
   Prioridad: Alta

   Nombre: Papá
   Teléfono: +56987654321
   Prioridad: Alta

   Nombre: Policía
   Teléfono: 133 (Chile) / 110 (China)
   Prioridad: Crítica
   ```

8. **Configurar ubicación**
   ```
   Dirección: Calle Principal 123, Depto 4B, Santiago, Chile
   ```

9. **Ajustar sensibilidad**
   - Umbral de audio: 1000 (ajustar según ambiente)
   - Confirmación: 2 eventos en 60 segundos

10. **Guardar y reiniciar**
    - El dispositivo se reiniciará automáticamente
    - Se conectará a WiFi y MQTT
    - Entrará en modo de monitoreo normal

---

## Verificación del Sistema

### Tests Básicos

1. **Test de Audio**
   - Hacer un ruido fuerte cerca del micrófono
   - Verificar en logs serial que detecta el sonido
   - Ajustar umbral si es necesario

2. **Test de Cámara**
   - Enviar comando MQTT: `capture_image`
   - Verificar que captura y envía imagen

3. **Test de WiFi/MQTT**
   - Verificar en logs que está conectado
   - Debe aparecer: `MQTT conectado a ...`
   - Revisar que publica estado cada 30 segundos

4. **Test de GSM**
   - Verificar en logs: `GSM registrado`
   - Verificar señal: debe ser > 10
   - Enviar SMS de prueba desde panel web

5. **Test de Batería**
   - Desconectar alimentación USB
   - Debe funcionar con batería
   - Verificar porcentaje en logs

6. **Test de Emergencia (IMPORTANTE: avisar antes)**
   ```bash
   # Enviar comando MQTT
   mosquitto_pub -h tu-broker.com -t device/DEVICE_ID/command -m "test_alert"
   ```

   Verificar que:
   - Captura audio
   - Toma fotos
   - Envía alerta MQTT
   - Envía SMS a contactos
   - Realiza llamadas

---

## Troubleshooting

### El ESP32-CAM no arranca

- **Síntoma**: LED rojo parpadea continuamente
- **Solución**:
  - Verificar voltaje de alimentación (debe ser 5V estable)
  - Verificar que GPIO0 no esté conectado a GND
  - Intentar presionar botón RESET

### No se conecta a WiFi

- **Síntoma**: No aparece en la red
- **Solución**:
  - Verificar que el SSID y contraseña sean correctos
  - Verificar que la red esté en 2.4GHz (ESP32 no soporta 5GHz)
  - Borrar configuración y reconfigurar

### Cámara no funciona

- **Síntoma**: Error al inicializar cámara
- **Solución**:
  - Verificar conexión del cable flex de la cámara
  - Limpiar contactos con alcohol isopropílico
  - Verificar que el módulo sea original (OV2640)

### GSM no se registra

- **Síntoma**: `GSM no registrado en la red`
- **Solución**:
  - Verificar que la SIM esté insertada correctamente
  - Verificar que la SIM tenga saldo/plan activo
  - Verificar cobertura de red
  - Conectar antena externa al SIM7600
  - Verificar APN del operador

### Audio no detecta sonidos

- **Síntoma**: No genera alertas con ruidos fuertes
- **Solución**:
  - Verificar conexiones I2S del micrófono
  - Bajar el umbral de detección
  - Verificar que el micrófono funcione (puede estar dañado)

### Batería se descarga rápido

- **Síntoma**: Duración < 6 horas
- **Solución**:
  - Verificar que no haya cortocircuitos
  - Reducir frecuencia de transmisión MQTT
  - Activar modo de ahorro de energía
  - Usar batería de mayor capacidad

---

## Actualizaciones OTA

Para actualizar el firmware remotamente (próximamente):

```bash
pio run -t upload --upload-port IP_DEL_DISPOSITIVO
```

---

## Soporte

Si tienes problemas:

1. **Revisar logs serial**: Conectar USB y ejecutar `pio device monitor`
2. **Verificar documentación**: Leer `docs/ARQUITECTURA.md`
3. **Issues de GitHub**: Reportar en el repositorio
4. **Email**: soporte@childsafety.com

---

## Próximos Pasos

Una vez instalado y funcionando:

1. Configurar servidor MQTT propio (ver `docs/SERVIDOR_MQTT.md`)
2. Configurar reglas de alertas
3. Instalar app móvil complementaria (próximamente)
4. Realizar mantenimiento mensual

---

## Advertencias de Seguridad

⚠️ **IMPORTANTE**:

- Este dispositivo NO reemplaza la supervisión humana
- Úsalo como herramienta complementaria de protección
- Verifica regularmente su funcionamiento
- Mantén siempre cargada la batería
- No expongas a humedad o temperaturas extremas
- Mantén firmware actualizado

---

## Licencia

Este proyecto está licenciado bajo MIT License.
Consulta el archivo LICENSE para más detalles.
