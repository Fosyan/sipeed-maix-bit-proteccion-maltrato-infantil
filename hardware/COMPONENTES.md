# Lista de Componentes de Hardware

## Sistema de Protección Infantil ESP32-CAM

### Componentes Principales

#### 1. Microprocesador y Cámara
| Componente | Especificaciones | Cantidad | Precio Aprox. (USD) | Enlace Referencia |
|------------|------------------|----------|---------------------|-------------------|
| **ESP32-CAM AI-Thinker** | - ESP32-S (240MHz dual-core)<br>- WiFi 802.11 b/g/n<br>- Bluetooth 4.2<br>- Cámara OV2640 (2MP)<br>- 4MB Flash<br>- PSRAM integrada | 1 | $5-8 | AliExpress, Amazon |
| **Adaptador USB-TTL** | CP2102 o CH340<br>Para programación | 1 | $2-3 | AliExpress |

#### 2. Módulo de Comunicación Celular
| Componente | Especificaciones | Cantidad | Precio Aprox. (USD) | Compatibilidad |
|------------|------------------|----------|---------------------|----------------|
| **SIM7600E** | - LTE Cat 1<br>- Bandas: B1/B3/B5/B7/B8/B20/B28<br>- Voz, SMS, Datos<br>- GPS integrado<br>- **Europa, Asia, Chile** | 1 | $35-45 | Chile, China |
| **SIM7600SA** | - LTE Cat 1<br>- Bandas: B2/B3/B4/B5/B7/B28<br>- Voz, SMS, Datos<br>- **América (especialmente Chile)** | 1 | $35-45 | Chile, Latinoamérica |
| **Antena 4G LTE** | Conector SMA o IPEX<br>Ganancia: 3-5dBi | 2 | $3-5 c/u | Ambos módulos |
| **Tarjeta SIM** | Nano-SIM con plan de datos<br>(al menos 500MB/mes) | 1 | Variable | Según operador |

**Nota**: Elegir SIM7600E para China y SIM7600SA para Chile.

#### 3. Sensor de Audio
| Componente | Especificaciones | Cantidad | Precio Aprox. (USD) |
|------------|------------------|----------|---------------------|
| **INMP441** | - Micrófono MEMS I2S<br>- Frecuencia: 60Hz-15kHz<br>- SNR: 61dB<br>- Sensibilidad: -26dBFS<br>- Digital (I2S) | 1 | $3-5 |
| **Alternativa: MAX9814** | - Micrófono amplificado<br>- Salida analógica<br>- AGC automático | 1 | $4-6 |

**Recomendado**: INMP441 por mejor calidad y menor ruido digital.

#### 4. Sistema de Alimentación

##### Batería
| Componente | Especificaciones | Cantidad | Precio Aprox. (USD) |
|------------|------------------|----------|---------------------|
| **Batería LiPo 3.7V** | - Capacidad: 5000mAh (mínimo)<br>- Conector JST 2.0<br>- Protección integrada<br>- **Autonomía: ~24-48h** | 1 | $12-18 |
| **Alternativa: 10000mAh** | Para mayor autonomía<br>**Autonomía: ~48-72h** | 1 | $20-30 |

##### Cargador y Gestión de Energía
| Componente | Especificaciones | Cantidad | Precio Aprox. (USD) |
|------------|------------------|----------|---------------------|
| **Módulo TP4056** | - Carga de baterías LiPo<br>- Protección sobrecarga/descarga<br>- LED indicador<br>- Entrada: Micro-USB 5V | 1 | $0.50-1 |
| **Convertidor DC-DC Step-Down (3.3V)** | - Entrada: 3.7-5V<br>- Salida: 3.3V @ 3A<br>- Eficiencia: >90%<br>- Para ESP32 | 1 | $1-2 |
| **Convertidor DC-DC Step-Down (5V)** | - Entrada: 3.7-5V<br>- Salida: 5V @ 3A<br>- Para SIM7600<br>- **IMPORTANTE: Corriente alta** | 1 | $2-3 |
| **Capacitor 1000µF 10V** | Filtrado de picos de corriente<br>Para SIM7600 | 2 | $0.50 c/u |

#### 5. Componentes Electrónicos Adicionales

##### Resistencias (1/4W)
| Valor | Cantidad | Uso |
|-------|----------|-----|
| 10kΩ | 4 | Divisor de voltaje, pull-up |
| 4.7kΩ | 2 | Pull-up I2C |
| 1kΩ | 2 | LEDs indicadores |

##### Capacitores
| Valor | Cantidad | Uso |
|-------|----------|-----|
| 100µF 16V | 4 | Filtrado alimentación |
| 10µF 16V | 4 | Desacople |
| 0.1µF (100nF) | 6 | Desacople |

##### LEDs y Otros
| Componente | Cantidad | Uso |
|------------|----------|-----|
| LED Rojo 5mm | 1 | Indicador de alerta |
| LED Verde 5mm | 1 | Indicador de estado normal |
| LED Azul 5mm | 1 | Indicador WiFi/Conectividad |
| Interruptor deslizante | 1 | Encendido/apagado |
| Pulsador táctil | 1 | Reset |
| Buzzer pasivo 5V | 1 | Alerta local (opcional) |

#### 6. Conectores y Cables
| Componente | Cantidad | Especificaciones |
|------------|----------|------------------|
| Conector JST 2.0 (macho/hembra) | 2 pares | Para batería |
| Conector Micro-USB hembra | 1 | Puerto de carga |
| Headers macho 2.54mm | 40 pines | Conexiones |
| Headers hembra 2.54mm | 40 pines | Sockets |
| Cable dupont M-M | 20 | Prototipado |
| Cable dupont M-F | 20 | Prototipado |
| Cable silicona 22AWG (rojo) | 1m | Alimentación + |
| Cable silicona 22AWG (negro) | 1m | GND |
| Cable silicona 26AWG (colores) | 2m | Señales |
| Termoencogible (varios diámetros) | 1 set | Aislamiento |

#### 7. PCB y Caja
| Componente | Especificaciones | Cantidad | Precio Aprox. (USD) |
|------------|------------------|----------|---------------------|
| **PCB protoboard** | 5x7cm doble cara<br>Para versión prototipo | 1 | $0.50-1 |
| **PCB personalizado** | Diseño propio<br>Para versión final | 5 | $2-5 c/u |
| **Caja plástica** | 120x80x40mm<br>Con tapa transparente<br>Material: ABS | 1 | $3-5 |
| **Soportes M3** | Para fijar PCB | 4 | $0.20 |
| **Tornillos M3** | 6-10mm | 8 | $0.10 |

---

## Esquema de Conexiones

### Diagrama de Bloques
```
                    ┌─────────────────┐
                    │   Batería LiPo  │
                    │   3.7V 5000mAh  │
                    └────────┬────────┘
                             │
                    ┌────────┴────────┐
                    │    TP4056       │
                    │  (Cargador)     │
                    └────────┬────────┘
                             │
                ┌────────────┼────────────┐
                │                         │
         ┌──────┴──────┐          ┌──────┴──────┐
         │  DC-DC 3.3V │          │  DC-DC 5V   │
         └──────┬──────┘          └──────┬──────┘
                │                        │
         ┌──────┴──────────┐     ┌───────┴────────┐
         │   ESP32-CAM     │     │   SIM7600      │
         │  + Cámara OV2640│     │   (GSM/4G)     │
         └─────────────────┘     └────────────────┘
                │
         ┌──────┴──────┐
         │  INMP441    │
         │  (Micrófono)│
         └─────────────┘
```

### Tabla de Conexiones Detallada

#### ESP32-CAM
| Pin ESP32 | Función | Conexión |
|-----------|---------|----------|
| 5V | Alimentación | Salida DC-DC 3.3V → 5V pin |
| GND | Tierra | GND común |
| GPIO 15 | I2S WS | INMP441 WS |
| GPIO 13 | I2S SD | INMP441 SD |
| GPIO 14 | I2S SCK | INMP441 SCK |
| GPIO 1 (TX) | UART TX | SIM7600 RX |
| GPIO 3 (RX) | UART RX | SIM7600 TX |
| GPIO 2 | PWR KEY | SIM7600 PWR_KEY |
| GPIO 4 | Reset | SIM7600 RESET |
| GPIO 33 | ADC | Divisor voltaje batería |
| GPIO 12 | LED Status | LED Verde (+ R 1kΩ) |

#### SIM7600
| Pin SIM7600 | Conexión |
|-------------|----------|
| VCC (5V) | Salida DC-DC 5V (+ Cap 1000µF) |
| GND | GND común |
| TX | ESP32 GPIO 3 (RX) |
| RX | ESP32 GPIO 1 (TX) |
| PWR_KEY | ESP32 GPIO 2 |
| RESET | ESP32 GPIO 4 |
| ANT_MAIN | Antena LTE principal |
| ANT_AUX | Antena LTE diversidad |

#### INMP441
| Pin INMP441 | Conexión |
|-------------|----------|
| VDD | 3.3V |
| GND | GND común |
| WS (LRCLK) | ESP32 GPIO 15 |
| SD (DOUT) | ESP32 GPIO 13 |
| SCK (BCLK) | ESP32 GPIO 14 |
| L/R | GND (canal izquierdo) |

---

## Herramientas Necesarias

### Electrónica
- ✅ Soldador (30-60W)
- ✅ Estaño (con flux)
- ✅ Pasta de soldar
- ✅ Desoldador / malla desoldadora
- ✅ Multímetro digital
- ✅ Pinzas de precisión
- ✅ Cortaalambres
- ✅ Pelacables
- ✅ Pistola de calor (para termoencogible)
- ✅ Lupa o lente de aumento

### Software
- ✅ PlatformIO IDE o Arduino IDE
- ✅ Drivers USB-Serial
- ✅ MQTT Explorer (para debugging)
- ✅ Putty o CoolTerm (monitor serial)

---

## Presupuesto Estimado

### Versión Básica (Prototipo)
| Categoría | Costo Aprox. (USD) |
|-----------|-------------------|
| ESP32-CAM + USB-TTL | $8 |
| SIM7600E/SA + Antenas | $45 |
| INMP441 | $4 |
| Batería 5000mAh | $15 |
| Módulos de alimentación | $5 |
| Componentes electrónicos | $5 |
| Cables y conectores | $5 |
| Caja | $4 |
| **TOTAL** | **~$90 USD** |

### Versión Mejorada (10000mAh + PCB)
| Categoría | Costo Aprox. (USD) |
|-----------|-------------------|
| Versión básica | $90 |
| Batería 10000mAh (en lugar de 5000) | +$10 |
| PCB personalizado | +$5 |
| Buzzer y LEDs adicionales | +$3 |
| **TOTAL** | **~$108 USD** |

### Versión Producción (lote 100 unidades)
- Costo por unidad: **~$45-55 USD** (economía de escala)
- Incluye PCB profesional, ensamblaje, caja personalizada

---

## Proveedores Recomendados

### Internacional
- **AliExpress**: Componentes electrónicos (envío lento pero barato)
- **Amazon**: Disponibilidad rápida (más caro)
- **Mouser Electronics**: Componentes de calidad
- **DigiKey**: Amplio catálogo

### Chile
- **Vistronica**: Componentes electrónicos locales
- **ElectroNicHouse**: ESP32, sensores
- **MCI Electronics**: Distribución mayorista
- **Mercado Libre Chile**: Variedad de proveedores

### China
- **Taobao**: Componentes locales (requiere agente)
- **JD.com**: Envío rápido dentro de China
- **Huaqiangbei Markets** (Shenzhen): Compra directa

---

## Operadores Móviles Compatibles

### Chile
| Operador | Bandas LTE | SIM7600 Compatible | Notas |
|----------|------------|-------------------|-------|
| **Movistar** | B2, B4, B7, B28 | ✅ SIM7600SA | Plan prepago OK |
| **Entel** | B3, B7, B28 | ✅ SIM7600E/SA | Mejor cobertura rural |
| **Claro** | B2, B4, B28 | ✅ SIM7600SA | Buen precio datos |
| **WOM** | B3, B28 | ✅ SIM7600E/SA | Económico |

**Recomendación Chile**: Entel (mejor cobertura) o Claro (mejor precio).
**Plan mínimo**: 1GB datos + 100 SMS + voz.

### China
| Operador | Bandas LTE | SIM7600 Compatible | Notas |
|----------|------------|-------------------|-------|
| **China Mobile** | B38, B39, B40, B41 | ✅ SIM7600E | Mayor cobertura |
| **China Unicom** | B1, B3, B8 | ✅ SIM7600E | Buena calidad |
| **China Telecom** | B1, B3, B5 | ✅ SIM7600E | Alternativa |

**Recomendación China**: China Mobile (mejor cobertura nacional).
**Plan mínimo**: 500MB datos + 50 SMS + voz.

---

## Alternativas y Variaciones

### Cámara
- **ESP32-CAM-MB**: Incluye adaptador USB integrado (más fácil programar)
- **ESP-EYE**: Cámara con IA integrada (más caro, ~$20)

### Micrófono
- **MAX4466**: Más económico pero analógico (menos preciso)
- **SPH0645**: Similar a INMP441, también I2S

### Módulo GSM (alternativas más económicas)
- **SIM800L**: Solo 2G (GSM), más barato (~$3) pero 2G se está descontinuando
- **SIM7000E**: LTE NB-IoT/Cat-M1, bajo consumo (~$15) pero sin voz

**Nota**: SIM7600 es la mejor opción por soporte completo de voz, SMS y datos 4G.

---

## Notas de Seguridad

⚠️ **ADVERTENCIAS**:
- Las baterías LiPo pueden ser peligrosas si se perforan o cortocircuitan
- Usar siempre módulo de protección (TP4056 o similar)
- No dejar cargando sin supervisión las primeras veces
- El SIM7600 puede consumir hasta 2A en picos → usar convertidor adecuado
- Agregar fusible en línea de batería (recomendado: 3A)

---

## Lista de Verificación Pre-Compra

Antes de comprar, verifica:

- [ ] Operador móvil disponible en tu país
- [ ] Bandas LTE soportadas (SIM7600E vs SIM7600SA)
- [ ] Voltaje de alimentación adecuado (5V para SIM7600)
- [ ] Espacio suficiente en caja para todos los componentes
- [ ] Herramientas de soldadura disponibles
- [ ] Conocimiento básico de electrónica

---

## Próximos Pasos

1. ✅ Revisar esta lista de componentes
2. ✅ Hacer pedido de componentes
3. ⏳ Mientras llegan, leer `docs/INSTALACION.md`
4. ⏳ Preparar herramientas
5. ⏳ Seguir guía de ensamblaje

---

**Última actualización**: Noviembre 2025
**Versión**: 1.0
