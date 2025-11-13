# Sistema de Protección Infantil - ESP32-CAM

> **Dispositivo IoT inteligente para detección temprana y prevención del maltrato infantil mediante tecnología de audio, video y alertas automáticas.**

![Estado del Proyecto](https://img.shields.io/badge/estado-desarrollo-yellow)
![Licencia](https://img.shields.io/badge/licencia-MIT-blue)
![Plataforma](https://img.shields.io/badge/plataforma-ESP32-green)

---

## Índice

- [Descripción](#descripción)
- [Características Principales](#características-principales)
- [Tecnologías Utilizadas](#tecnologías-utilizadas)
- [Arquitectura del Sistema](#arquitectura-del-sistema)
- [Requisitos de Hardware](#requisitos-de-hardware)
- [Instalación](#instalación)
- [Configuración](#configuración)
- [Uso](#uso)
- [Documentación](#documentación)
- [Roadmap](#roadmap)
- [Contribuir](#contribuir)
- [Licencia](#licencia)
- [Advertencias Legales](#advertencias-legales)

---

## Descripción

Este proyecto nace de la necesidad de **proteger a los más vulnerables**: niños, niñas e infantes que no pueden defenderse por sí mismos. El sistema permite:

- **Detección automática** de llanto infantil y gritos de auxilio mediante análisis de audio en tiempo real
- **Registro visual** con cámara de alta calidad para evidencia
- **Alertas inmediatas** vía SMS y llamadas telefónicas a contactos de emergencia
- **Monitoreo remoto** mediante MQTT para padres, tutores o autoridades
- **Conectividad dual**: WiFi + Red celular 4G para máxima disponibilidad
- **Autonomía energética**: Funciona con batería durante 24-48 horas

Este dispositivo puede salvar vidas al detectar situaciones de peligro y alertar automáticamente, incluso cuando no hay supervisión directa. También puede ser utilizado para protección de mujeres, personas mayores o cualquier persona vulnerable.

---

## Características Principales

### Detección Inteligente de Audio
- Análisis de frecuencia en tiempo real (300-3000 Hz)
- Identificación de patrones de llanto infantil (300-600 Hz)
- Detección de gritos de auxilio (1000-3000 Hz)
- Sistema anti-falsos positivos (confirmación de 2-3 eventos)
- Umbral de sensibilidad configurable

### Captura de Video/Imágenes
- Cámara OV2640 de 2MP
- Resolución SVGA (800x600) para balance calidad/tamaño
- Captura automática de fotos al detectar emergencia
- Transmisión vía MQTT o almacenamiento local
- Activación de flash LED en condiciones de poca luz

### Alertas Multi-Canal
1. **MQTT**: Alerta instantánea a servidor remoto con:
   - Tipo de evento
   - Nivel de audio detectado
   - Timestamp preciso
   - Imágenes capturadas
   - Estado de batería

2. **SMS**: Mensaje de texto automático a hasta 5 contactos con:
   - Tipo de alerta
   - Dirección exacta del dispositivo
   - Nivel de batería
   - Enlace a visualización (si disponible)

3. **Llamadas de Voz**: Llamadas automáticas con mensaje pregrabado indicando:
   - Emergencia detectada
   - Dirección completa
   - Tipo de situación
   - Instrucciones de verificación

### Conectividad Robusta
- **WiFi**: Conexión primaria de alta velocidad
- **4G LTE**: Respaldo automático si falla WiFi
- **Reconexión automática**: Manejo inteligente de pérdida de conexión
- **Buffer offline**: Almacena eventos si pierde conectividad

### Gestión de Energía
- Batería LiPo 3.7V (5000-10000mAh)
- Autonomía: 24-48 horas en uso normal
- Monitoreo continuo de voltaje
- Alertas de batería baja (20%, 10%, 5%)
- Modo de ahorro de energía automático
- Deep sleep en batería crítica (<3%)

### Interfaz de Configuración
- Portal web cautivo para configuración inicial
- Access Point WiFi integrado (ChildSafety-XXXXX)
- Configuración sin apps, solo navegador web
- Interface responsive (móvil/tablet/PC)
- Tests en vivo de cada módulo

---

## Tecnologías Utilizadas

### Hardware
- **ESP32-CAM** (AI-Thinker) - Microprocesador y cámara
- **SIM7600E/SA** - Módulo 4G LTE con voz y SMS
- **INMP441** - Micrófono MEMS digital I2S
- **Batería LiPo** 3.7V 5000mAh
- **TP4056** - Cargador de batería con protección
- Convertidores DC-DC (3.3V y 5V)

### Software
- **Lenguaje**: C++ (Arduino Framework)
- **IDE**: PlatformIO / Arduino IDE
- **Protocolo**: MQTT (QoS 1)
- **Procesamiento**: Análisis de frecuencia (FFT simplificada)
- **Almacenamiento**: NVS (Non-Volatile Storage) del ESP32

### Librerías Principales
```cpp
- PubSubClient          // Cliente MQTT
- ArduinoJson           // Manejo de JSON
- ESP Async WebServer   // Servidor web asíncrono
- TinyGSM               // Control módulo GSM
- ESP32 Camera          // Driver de cámara
- WiFiManager           // Gestión WiFi
```

---

## Arquitectura del Sistema

```
┌─────────────────────────────────────────────────────────────┐
│                   SISTEMA DE PROTECCIÓN INFANTIL            │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐  │
│  │  Audio   │  │  Cámara  │  │ Batería  │  │   WiFi   │  │
│  │ INMP441  │  │ OV2640   │  │  LiPo    │  │ ESP32    │  │
│  └─────┬────┘  └─────┬────┘  └─────┬────┘  └─────┬────┘  │
│        │             │             │             │        │
│        └─────────────┴─────────────┴─────────────┘        │
│                          │                                 │
│                    ┌─────▼─────┐                          │
│                    │  ESP32    │                          │
│                    │   Core    │                          │
│                    └─────┬─────┘                          │
│                          │                                 │
│        ┌─────────────────┼─────────────────┐              │
│        │                 │                 │              │
│   ┌────▼────┐      ┌─────▼─────┐    ┌─────▼─────┐       │
│   │  MQTT   │      │  SIM7600  │    │   Web     │       │
│   │ Client  │      │  4G/SMS   │    │  Server   │       │
│   └────┬────┘      └─────┬─────┘    └───────────┘       │
│        │                 │                                │
└────────┼─────────────────┼────────────────────────────────┘
         │                 │
         ▼                 ▼
   ┌──────────┐     ┌──────────┐
   │ Servidor │     │ Teléfonos│
   │   MQTT   │     │  Móviles │
   └──────────┘     └──────────┘
```

### Flujo de Detección de Emergencia

1. **Monitoreo Continuo**: Micrófono captura audio cada 100ms
2. **Análisis**: Cálculo de nivel RMS y frecuencia dominante (FFT)
3. **Detección**: Si coincide con patrón de llanto/auxilio → Contador +1
4. **Confirmación**: Si 2-3 eventos en 60s → ALERTA CONFIRMADA
5. **Captura**: Graba 10s de audio + 3 fotos
6. **Transmisión**:
   - Envía alerta MQTT (WiFi o 4G)
   - Envía SMS a todos los contactos
   - Realiza llamadas en orden de prioridad
7. **Monitoreo Intensivo**: Continúa grabando hasta cancelación
8. **Cancelación**: Vía comando MQTT o after 30 min sin nuevos eventos

---

## Requisitos de Hardware

### Lista Completa
Ver: [hardware/COMPONENTES.md](hardware/COMPONENTES.md)

### Resumen de Componentes Críticos
| Componente | Especificación | Precio Aprox. |
|------------|----------------|---------------|
| ESP32-CAM | AI-Thinker con OV2640 | $7 USD |
| SIM7600E/SA | 4G LTE + Voz + GPS | $40 USD |
| INMP441 | Micrófono I2S digital | $4 USD |
| Batería LiPo | 3.7V 5000mAh | $15 USD |
| Componentes electrónicos | Varios | $20 USD |
| **TOTAL** | | **~$90 USD** |

### Herramientas Requeridas
- Soldador + estaño
- Multímetro
- Adaptador USB-TTL (para programación)
- Cables dupont
- PlatformIO IDE o Arduino IDE

---

## Instalación

### Instalación Rápida

```bash
# 1. Clonar el repositorio
git clone https://github.com/tuusuario/sipeed-maix-bit-proteccion-maltrato-infantil.git
cd sipeed-maix-bit-proteccion-maltrato-infantil

# 2. Instalar PlatformIO
pip install platformio

# 3. Compilar el firmware
cd esp32-firmware
pio run

# 4. Conectar ESP32-CAM en modo programación
#    (GPIO0 a GND, presionar RST, luego desconectar GPIO0)

# 5. Subir el firmware
pio run -t upload

# 6. Monitorear serial
pio device monitor -b 115200
```

### Instalación Detallada
Ver: [docs/INSTALACION.md](docs/INSTALACION.md)

---

## Configuración

### Primera Configuración

1. **Encender el dispositivo**
   - En el primer arranque, creará un WiFi AP

2. **Conectarse al WiFi**
   ```
   SSID: ChildSafety-XXXXXXXX
   Password: config123
   ```

3. **Abrir navegador**
   - Ir a: `http://192.168.4.1`

4. **Configurar parámetros**:

   **WiFi**:
   ```
   SSID: tu_red_wifi
   Password: tu_contraseña
   ```

   **MQTT**:
   ```
   Broker: mqtt.tuservidor.com
   Puerto: 1883
   Usuario: usuario_mqtt
   Password: contraseña_mqtt
   ```

   **Contactos de Emergencia**:
   ```
   Contacto 1:
     Nombre: Mamá
     Teléfono: +56912345678
     Prioridad: Alta
     SMS: ✅  Llamadas: ✅

   Contacto 2:
     Nombre: Papá
     Teléfono: +56987654321
     Prioridad: Alta
     SMS: ✅  Llamadas: ✅

   Contacto 3:
     Nombre: Policía
     Teléfono: 133 (Chile) / 110 (China)
     Prioridad: Crítica
     SMS: ✅  Llamadas: ✅
   ```

   **Ubicación**:
   ```
   Dirección: Calle Principal 123, Depto 4B, Santiago, Chile
   ```

   **Audio**:
   ```
   Umbral de detección: 1000 (ajustar según ruido ambiente)
   Eventos para confirmar: 2
   ```

5. **Guardar y Reiniciar**

---

## Uso

### Uso Normal

Una vez configurado, el dispositivo:

1. Se conecta automáticamente a WiFi
2. Establece conexión MQTT con el servidor
3. Activa el módulo GSM (si está habilitado)
4. Comienza monitoreo de audio 24/7
5. Publica estado cada 30 segundos:
   ```json
   {
     "device_id": "CS-XXXX",
     "state": "normal",
     "battery": 85,
     "wifi_rssi": -45,
     "gsm_signal": 25,
     "uptime": 3600
   }
   ```

### Comandos Remotos vía MQTT

Publicar en tópico: `device/DEVICE_ID/command`

```bash
# Test de alerta (sin SMS ni llamadas reales)
mosquitto_pub -h broker.com -t device/CS-1234/command -m "test_alert"

# Capturar imagen
mosquitto_pub -h broker.com -t device/CS-1234/command -m "capture_image"

# Obtener estado
mosquitto_pub -h broker.com -t device/CS-1234/command -m "get_status"

# Cancelar alerta activa
mosquitto_pub -h broker.com -t device/CS-1234/command -m "cancel_alert"

# Reiniciar dispositivo
mosquitto_pub -h broker.com -t device/CS-1234/command -m "reboot"
```

### Monitoreo de Logs

```bash
# Suscribirse a logs del dispositivo
mosquitto_sub -h broker.com -t device/CS-1234/log

# Suscribirse a todas las alertas
mosquitto_sub -h broker.com -t device/+/alert
```

---

## Documentación

- **[Arquitectura del Sistema](docs/ARQUITECTURA.md)** - Diseño técnico completo
- **[Guía de Instalación](docs/INSTALACION.md)** - Instalación paso a paso
- **[Lista de Componentes](hardware/COMPONENTES.md)** - Hardware necesario
- **[API Reference](docs/API.md)** - Referencia de la API (próximamente)

---

## Roadmap

### Versión 1.0 (Actual) ✅
- [x] Detección de audio básica
- [x] Captura de imágenes
- [x] Conectividad WiFi + MQTT
- [x] Panel de configuración web
- [x] Gestión de batería
- [x] Documentación completa

### Versión 1.5 (Q1 2026)
- [ ] Integración completa SIM7600
  - [ ] Envío de SMS
  - [ ] Llamadas de voz
  - [ ] MQTT sobre 4G
- [ ] Mejora de detección de audio (FFT real)
- [ ] Streaming de video en vivo
- [ ] OTA (actualización remota)

### Versión 2.0 (Q2 2026)
- [ ] Machine Learning para detección
  - [ ] TensorFlow Lite en ESP32
  - [ ] Reducción de falsos positivos
- [ ] Reconocimiento facial
- [ ] App móvil nativa (iOS/Android)
- [ ] Panel de control web completo
- [ ] Multi-dispositivo

### Versión 3.0 (Futuro)
- [ ] Detección de movimientos anormales
- [ ] Integración con servicios de emergencia
- [ ] Análisis de sentimientos por voz
- [ ] Modo "guardería" para múltiples niños
- [ ] Compliance con regulaciones de privacidad

---

## Contribuir

¡Las contribuciones son bienvenidas! Este proyecto puede salvar vidas.

### Cómo Contribuir

1. **Fork** el repositorio
2. **Crea** una rama para tu feature (`git checkout -b feature/MejorDeteccion`)
3. **Commit** tus cambios (`git commit -m 'Agrega mejor detección de llanto'`)
4. **Push** a la rama (`git push origin feature/MejorDeteccion`)
5. **Abre** un Pull Request

### Áreas donde Necesitamos Ayuda

- **Machine Learning**: Mejorar algoritmo de detección
- **Hardware**: Optimizar consumo energético
- **Frontend**: Mejorar interfaz de configuración
- **Documentación**: Traducciones, tutoriales, videos
- **Testing**: Pruebas en diferentes ambientes
- **Legal**: Asesoría sobre privacidad y uso de grabaciones

---

## Licencia

Este proyecto está licenciado bajo **MIT License**. Ver [LICENSE](LICENSE) para más detalles.

Esto significa que puedes:
- ✅ Usar comercialmente
- ✅ Modificar
- ✅ Distribuir
- ✅ Uso privado

**Condiciones**:
- Incluir aviso de copyright
- Incluir texto de licencia

---

## Advertencias Legales

### Privacidad
⚠️ Este dispositivo graba audio y video. Debes cumplir con las leyes de privacidad de tu país:

- **Chile**: Ley 19.628 sobre Protección de Datos Personales
- **China**: Personal Information Protection Law (PIPL)
- **Europa**: GDPR si aplica

**Recomendaciones**:
- Informar claramente que hay grabación
- Obtener consentimiento cuando sea necesario
- No usar en espacios públicos sin autorización
- Almacenar datos de forma segura
- Eliminar grabaciones según normativa

### Uso Responsable
⚠️ Este sistema es una **herramienta de apoyo**, NO reemplaza:

- Supervisión humana adecuada
- Cuidado parental responsable
- Servicios profesionales de protección infantil
- Intervención de autoridades cuando sea necesario

### Limitaciones
⚠️ El sistema puede tener:

- **Falsos positivos**: Detectar alarmas cuando no hay emergencia
- **Falsos negativos**: No detectar situaciones reales de peligro
- **Limitaciones técnicas**: Batería, cobertura, fallos de hardware
- **Dependencia de conectividad**: Requiere WiFi o 4G para alertas remotas

**No confíes exclusivamente en este dispositivo para la seguridad de un niño.**

### Descargo de Responsabilidad

LOS AUTORES Y CONTRIBUIDORES DE ESTE PROYECTO NO SE RESPONSABILIZAN POR:
- Daños directos o indirectos derivados del uso
- Fallos en la detección de situaciones de peligro
- Mal uso del dispositivo
- Violaciones a leyes de privacidad por parte del usuario
- Cualquier consecuencia legal derivada del uso

**USA ESTE DISPOSITIVO BAJO TU PROPIA RESPONSABILIDAD.**

---

## Contacto y Soporte

- **Issues**: [GitHub Issues](https://github.com/tuusuario/sipeed-maix-bit-proteccion-maltrato-infantil/issues)
- **Documentación**: [Wiki del proyecto](https://github.com/tuusuario/sipeed-maix-bit-proteccion-maltrato-infantil/wiki)
- **Email**: proteccion-infantil@example.com

---

## Agradecimientos

Este proyecto está dedicado a todos los niños y niñas que merecen crecer en un ambiente seguro y protegido.

Agradecimientos especiales a:
- Comunidad de ESP32
- Desarrolladores de librerías open-source utilizadas
- Todos los que contribuyen a la protección infantil

---

## Donaciones

Si este proyecto te parece valioso y quieres apoyar su desarrollo:

- **Bitcoin**: (dirección)
- **PayPal**: (enlace)
- **Patreon**: (enlace)

Todos los fondos se destinan a:
- Mejora del algoritmo de detección
- Desarrollo de nuevas funcionalidades
- Donación de dispositivos a organizaciones sin fines de lucro

---

**Juntos podemos hacer la diferencia. Un dispositivo a la vez.** 🛡️👶
