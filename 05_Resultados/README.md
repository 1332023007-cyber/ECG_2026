# Resultados

Pruebas experimentales con la NUCLEO-G474RE leyendo un ECG sintético de 75 lpm generado por su propio DAC (A2 → 1 kΩ → A0) y análisis numéricos de los filtros.

| Archivo | Resultado |
| --- | --- |
| `firmware_prueba_deteccion.png` | Algoritmo del firmware: picos R detectados y lpm constante en 75 |
| `labview_filtros_fft.png` | Panel de LabVIEW: cuatro señales (crudo, media móvil de la NUCLEO, IIR, FIR) y espectro con armónicos cada 1,25 Hz |
| `labview_ruido_60hz.png` | Con interferencia de 60 Hz (botón B1): pico de 60 Hz en la FFT, señales filtradas limpias y 75 lpm |
| `respuesta_filtros_digitales.png` | Respuesta en frecuencia teórica de los tres filtros (fs = 500 Hz) |
| `filtros_tiempo_60hz.png` | Señal con 60 Hz y salida de cada filtro (modelo numérico) |

## Comparación de filtros (SNR de entrada 1,7 dB)

| Filtro | Atenuación a 40 Hz | Atenuación a 60 Hz | Retardo | SNR de salida | Pico R conservado |
| --- | --- | --- | --- | --- | --- |
| FIR media móvil N = 8 (NUCLEO) | −6,9 dB | −27,5 dB | 7 ms | 28,6 dB | 89 % |
| FIR media móvil N = 15 (LabVIEW) | −16,0 dB | −19,5 dB | 14 ms | 19,6 dB | 69 % |
| IIR Butterworth orden 4, 40 Hz (LabVIEW) | −3,0 dB | −15,2 dB | 10,5 ms (a 10 Hz) | 16,9 dB | 98,5 % |

La media móvil de 8 muestras tiene su primer cero en 62,5 Hz y por eso da el mejor rechazo de la red con el menor costo; el Butterworth conserva mejor la forma del QRS.
