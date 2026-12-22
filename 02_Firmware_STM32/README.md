# Firmware STM32 NUCLEO-G474RE

Proyecto de **STM32CubeIDE 2.3.0** (CubeMX 6.19.0, paquete **STM32Cube FW_G4 V1.6.3**) para la NUCLEO-G474RE.

## Qué hace
- **ADC1, canal IN1 (PA0 / A0):** 12 bits, disparado por **TIM6** a **500 Hz** (PSC = 169, ARR = 1999, reloj de 170 MHz).
- **Procesamiento en tiempo real** (`ecg_dsp.c`): FIR de media móvil de 8 muestras, seguimiento de línea base, detección de picos R (umbral adaptativo al 60 %, refractario de 250 ms) y lpm promediando 4 intervalos RR.
- **DAC1 (PA4 / A2):** genera un ECG sintético de 75 lpm para pruebas de banco; el botón **B1** añade interferencia de 60 Hz.
- **LPUART1** (ST-LINK USB, 230 400 baudios): todas las muestras, solo pruebas de banco.
- **USART1** (PA9 / D8, 19 200 baudios): 1 de cada 4 muestras, para el enlace aislado con PC817.
- **LD2** conmuta en cada latido.

La FFT y los filtros IIR/FIR de comparación se calculan en LabVIEW (`03_Aplicacion_PC`), no en el microcontrolador.

Protocolo: `crudo,filtrado\r\n` por muestra y `B<lpm>\r\n` por latido.

## Archivos
| Archivo | Contenido |
| --- | --- |
| `ECG_UNP_G474RE/ECG_UNP_G474RE.ioc` | Configuración de CubeMX (reloj, ADC1, DAC1, LPUART1, GPIO) |
| `Core/Src/main.c` | Inicialización de TIM6, USART1 e interrupciones; lazo principal (código propio en las secciones `USER CODE`) |
| `Core/Src/ecg_dsp.c`, `Core/Inc/ecg_dsp.h` | Media móvil, línea base, detector de picos R y lpm |
| `Core/Inc/ecg_g474re.h` | Tablas de 400 muestras del ECG sintético (limpio y con 60 Hz) |

## Cómo compilar y grabar
1. En STM32CubeIDE: *File → Import → General → Existing Projects into Workspace* y elegir la carpeta `ECG_UNP_G474RE`.
2. La carpeta `Drivers/` (HAL y CMSIS de ST) no se sube al repositorio. Para regenerarla, abrir `ECG_UNP_G474RE.ioc` y pulsar *Project → Generate Code* (CubeIDE descarga FW_G4 V1.6.3 si no está instalado). Las secciones `USER CODE` se conservan.
3. *Project → Build Project* y luego *Run* con la NUCLEO conectada por USB.

> USART1, TIM6 y la interrupción del ADC se configuran en el código. No activarlos en el `.ioc`, para no duplicar su inicialización.
