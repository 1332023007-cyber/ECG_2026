# ECG_2026 — Sistema de adquisición y procesamiento de señales electrocardiográficas (ECG)

**Universidad Nacional de Piura (UNP)**
Facultad de Ciencias · Escuela Profesional de Ingeniería Electrónica y Telecomunicaciones

**Curso:** Procesamiento Digital de Señales I
**Docente:** Ing. Roosebelt Yonatan Carmen Aguirre
**Año:** 2026

**Integrantes:**
- Anastacio Ramos, Renzo Fabian
- Flores Silva, Diego Enzo
- Martínez Yovera, Emmanuel Aaron
- Nole Villegas, Kris Pamela

---

## 1. Descripción general del proyecto

Electrocardiógrafo experimental de una derivación diseñado y construido por el equipo. La señal cardíaca (≈ 1 mV) se capta con electrodos, se amplifica y filtra en una placa analógica propia, se digitaliza a 500 Hz con una tarjeta **NUCLEO-G474RE (STM32G474RE)** y se envía por puerto serie a un instrumento virtual en **LabVIEW**. El VI muestra la señal, aplica y compara filtros FIR e IIR, calcula el espectro con la FFT e indica la frecuencia cardíaca.

```
Electrodos ─► Placa analógica ─► NUCLEO-G474RE ─► (USB o PC817) ─► LabVIEW
  ~1 mV        ×65, 0,48–40,8 Hz    ADC 12 bits, 500 Hz              IIR · FIR · FFT · lpm
               notch 60 Hz, 1,65 V   media móvil + picos R
```

| Bloque | Función |
| --- | --- |
| Placa analógica (`ECG_Directa`) | Amplificación diferencial, filtrado, eliminación de 60 Hz, nivel de 1,65 V y protección del ADC |
| Alimentación | Dos baterías de 9 V, reguladores 7805/7905 (±5 V); 3,3 V desde la NUCLEO |
| NUCLEO-G474RE | Muestreo a 500 Hz por temporizador, filtro de media móvil, detección de picos R, cálculo de lpm y envío serie |
| Aislamiento | Optoacoplador PC817 entre la NUCLEO y el adaptador USB–TTL de la PC |
| LabVIEW | Visualización, filtros IIR Butterworth y FIR de media móvil, FFT de 1024 puntos y frecuencia cardíaca |

**Resultados principales**
- Ganancia analógica total ≈ 65 V/V (36 dB), banda 0,48–40,8 Hz y rechazo de 27 dB en 60 Hz (simulación y modelo nodal).
- Con una señal ECG sintética de 75 lpm (DAC → ADC de la NUCLEO), el sistema mide 75 lpm, la FFT muestra armónicos cada 1,25 Hz y la interferencia de 60 Hz se elimina con los tres filtros.
- Comparación de filtros (SNR de entrada 1,7 dB): media móvil N = 8 → 28,6 dB y −27,5 dB en 60 Hz; Butterworth orden 4 → 16,9 dB y 98,5 % del pico R conservado.

> **Seguridad.** Prototipo académico, **no es un equipo médico certificado**. Cualquier prueba con una persona se hace solo con baterías, **sin cable USB conectado a la NUCLEO**, únicamente por el enlace aislado PC817 y con supervisión del docente.

### Estructura del repositorio

| Carpeta | Contenido |
| --- | --- |
| `01_Simulacion_Proteus/` | Proyectos de Proteus de la cadena analógica y señal de prueba `ECG_75_un_ciclo.txt` |
| `02_Firmware_STM32/` | Proyecto de STM32CubeIDE de la NUCLEO-G474RE |
| `03_Aplicacion_PC/` | Instrumento virtual de LabVIEW `ECG_Nucleo_Monitor.vi` |
| `04_Documentacion/` | Proyectos de KiCad (esquemático y PCB `ECG_Directa`), capa de cobre y guía de montaje |
| `05_Resultados/` | Capturas de LabVIEW, respuesta en frecuencia y comparación de filtros |

---

## 2. Descripción general del hardware de acondicionamiento de señal

La placa `ECG_Directa` se diseñó en KiCad a una cara (componentes de inserción) para fabricarla de forma artesanal con cloruro férrico. Tiene siete etapas:

| Etapa | Circuito | Componentes | Resultado |
| --- | --- | --- | --- |
| 1. Instrumentación | AD620 con red de entrada (10 kΩ serie, 1 nF diferencial, 1 MΩ a tierra) | RG = R1 = 10 kΩ | G = 1 + 49,4 kΩ/RG = 5,94 |
| 2. Pasa-altos | Sallen-Key 2.º orden, TL072 | 1 MΩ, 3,3 µF | fc = 0,048 Hz, Q = 0,5 |
| 3. Pasa-bajos | Sallen-Key 2.º orden, TL072 | 10 kΩ, 100 nF | fc = 159 Hz, Q = 0,5 |
| 4. Notch | Doble T activo con bootstrap, TL072 | R = 1,2 kΩ, C = 2,2 µF, 2C = 2 × 2,2 µF, R/2 = 620 Ω, bootstrap 470 Ω/10 kΩ | f0 = 60,3 Hz, Q ≈ 5,6 |
| 5. Filtro RC y acople | Pasa-bajos RC y pasa-altos RC referido a 1,65 V | 3,9 kΩ·1 µF / 330 kΩ·1 µF | 40,8 Hz / 0,48 Hz |
| 6. Referencia y ganancia | MCP6002: seguidor de VREF y amplificador no inversor | 10 kΩ/10 kΩ; 100 kΩ/10 kΩ | VREF = 1,65 V, Av = 11 |
| 7. Protección del ADC | Resistencia serie y diodos Schottky a 0 y 3,3 V | 1 kΩ, 2 × 1N5819 | Salida limitada a 0–3,3 V |

- **Ganancia total:** 5,94 × 11 ≈ 65 V/V (36 dB). Un ECG de 1 mV da unos ±65 mV alrededor de 1,65 V en la entrada del ADC.
- **Alimentación:** batería 1 → 1N4007 → interruptor → 7805 (+5 V) y VIN de la NUCLEO (JP5 en VIN); batería 2 → 1N4007 → interruptor → 7905 (−5 V). Los TL072 y el AD620 trabajan con ±5 V; el MCP6002 con 3,3 V de la NUCLEO.
- **Conector de alimentación J3:** 1 = +5 V, 2 = GND, 3 = −5 V, 4 = +3,3 V.
- **Aislamiento de datos:** PC817 en una placa auxiliar. El TX del USART1 (PA9/D8) enciende el LED interno y el fototransistor entrega la señal al RX de un adaptador USB–TTL, sin conexión eléctrica entre el circuito y la PC.

---

## 3. Descripción general del firmware

Proyecto de STM32CubeIDE para la NUCLEO-G474RE (STM32G474RE, Cortex-M4 con FPU a 170 MHz, HSI + PLL).

| Periférico | Configuración |
| --- | --- |
| ADC1, canal IN1 (PA0 / A0) | 12 bits, 247,5 ciclos de muestreo, disparo externo por TIM6 TRGO, interrupción por fin de conversión |
| TIM6 | PSC = 169, ARR = 1999 → 170 MHz / (170 × 2000) = **500 Hz** |
| DAC1 canal 1 (PA4 / A2) | Genera un ECG sintético de 75 lpm (tabla de 400 muestras) para pruebas de banco |
| LPUART1 (PA2/PA3, ST-LINK USB) | 230 400 baudios, todas las muestras (500 líneas/s). Solo pruebas de banco |
| USART1 (PA9 / D8) | 19 200 baudios, 1 de cada 4 muestras (125 líneas/s), transmisión por interrupción. Enlace aislado PC817 |
| B1 (PC13) | Alterna entre ECG limpio y ECG con interferencia de 60 Hz |
| LD2 (PA5) | Conmuta en cada latido detectado |

**Flujo:** el TIM6 dispara el ADC cada 2 ms; la interrupción guarda la muestra en un buffer circular de 512 posiciones y actualiza el DAC. El lazo principal procesa cada muestra con `ecg_dsp_step()`:
1. Filtro FIR de media móvil de 8 muestras (recursivo). Su primer cero está en 500/8 = 62,5 Hz, junto a la interferencia de red.
2. Seguimiento de la línea base con promedio exponencial (α = 1/256, ≈ 0,31 Hz).
3. Detección de picos R con umbral adaptativo al 60 % de la envolvente y periodo refractario de 250 ms.
4. Frecuencia cardíaca como promedio de los últimos 4 intervalos RR.

**Protocolo serie (ASCII):** `crudo,filtrado\r\n` por muestra (ej. `2048,2050`) y `B<lpm>\r\n` por latido (ej. `B75`).

**Archivos propios:** `Core/Src/main.c` (código en las secciones `USER CODE`), `Core/Src/ecg_dsp.c` y `Core/Inc/ecg_dsp.h` (filtro y detector) y `Core/Inc/ecg_g474re.h` (tablas del ECG sintético).

> El USART1, el TIM6 y la interrupción del ADC se configuran en el código, no en el `.ioc`. Si se regenera el código con CubeMX, no activarlos allí para evitar inicializaciones duplicadas.

### Instrumento virtual (LabVIEW)

`ECG_Nucleo_Monitor.vi`: VISA Configure Serial Port (puerto seleccionable, 230 400 baudios) → VISA Read en un bucle While → Case según la línea (`B` = latido; si no, `Scan From String "%f,%f"`). A la señal cruda se le aplican **Butterworth Filter PtByPt** (pasa-bajos, orden 4, 40 Hz, fs = 500 Hz), **Mean PtByPt** (media móvil de 15 muestras) y **Auto Power Spectrum PtByPt** (1024 muestras, dt = 0,002 s). Las cuatro señales se muestran en un Waveform Chart y el espectro en un Waveform Graph.

---

## 4. Requerimientos para su reproducibilidad

### Software

| Herramienta | Versión usada | Uso |
| --- | --- | --- |
| STM32CubeIDE | 2.3.0 | Compilar y grabar el firmware |
| STM32CubeMX (integrado) | 6.19.0 | Configuración de periféricos (`.ioc`) |
| Paquete STM32Cube FW_G4 | V1.6.3 (drivers HAL/LL y CMSIS) | Librerías del microcontrolador |
| Driver ST-LINK | El que instala STM32CubeIDE | Programación y puerto COM virtual |
| LabVIEW | 2026 Q3, con las funciones Point By Point (Butterworth Filter PtByPt, Mean PtByPt, Auto Power Spectrum PtByPt) | Instrumento virtual |
| NI-VISA | Compatible con LabVIEW 2026 Q3 | Comunicación por puerto serie |
| Proteus | 8.13 | Simulación de la cadena analógica |
| KiCad | 10.0 | Esquemático y PCB |
| Driver del adaptador USB–TTL | Según el chip del adaptador (CH340, CP2102 o FT232) | Enlace aislado |

### Hardware

- NUCLEO-G474RE y cable USB tipo A a micro-B.
- Placa `ECG_Directa`: AD620, 2 × TL072, MCP6002, 2 × 1N5819, resistencias y capacitores de película según el esquemático.
- Fuente: 2 baterías de 9 V, 2 × 1N4007, 7805, 7905, interruptor DIP y capacitores de 330 nF, 100 nF, 2,2 µF y 1 µF.
- PC817, resistencias de 220 Ω y 1 kΩ, y adaptador USB–TTL de 3,3 V.
- Cable de 3 electrodos con jack de 3,5 mm.
- Multímetro (para verificar los rieles antes de conectar).

### Pasos para reproducir

1. **Firmware:** importar `02_Firmware_STM32/ECG_UNP_G474RE` en STM32CubeIDE (*File → Import → Existing Projects into Workspace*), abrir el `.ioc` y pulsar *Project → Generate Code* para regenerar la carpeta `Drivers/` (no se incluye en el repositorio), compilar (*Project → Build*) y grabar con la NUCLEO conectada por USB (*Run*).
2. **Prueba de banco sin la placa:** unir A2 (DAC) con A0 (ADC) con una resistencia de 1 kΩ, conectar la NUCLEO por USB, abrir `ECG_Nucleo_Monitor.vi`, elegir el puerto COM del ST-LINK y ejecutar. Debe aparecer el ECG con 75 lpm. Con el botón azul B1 se añade ruido de 60 Hz.
3. **Fuente:** antes de conectar la placa, medir +5 V, −5 V y unos 8 V en VIN. JP5 de la NUCLEO en la posición VIN (3-4).
4. **Placa analógica:** conectar J3, medir VREF ≈ 1,65 V y la salida al ADC ≈ 1,65 V en reposo, retirar la resistencia A2–A0 y conectar la salida J2 a A0.
5. **Enlace aislado:** conectar el PC817 a USART1 (D8) y al adaptador USB–TTL; en LabVIEW usar el puerto COM del adaptador y 19 200 baudios. Por este enlace llegan 125 muestras/s, así que en el VI hay que poner fs = 125 Hz en el Butterworth y dt = 0,008 s en el espectro.
