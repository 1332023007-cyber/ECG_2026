# Simulación en Proteus

Simulación de la cadena analógica de acondicionamiento del ECG (placa `ECG_Directa`), hecha en **Proteus 8.13**.

| Archivo | Contenido |
| --- | --- |
| `ECG_Directa_por_fases.pdsprj` | Esquemático ordenado por etapas: AD620, pasa-altos y pasa-bajos Sallen-Key, notch doble T de 60 Hz, filtro RC y acople, referencia de 1,65 V con MCP6002, protección del ADC y alimentación |
| `ECG_Directa_simulacion.pdsprj` | Versión preparada para el análisis transitorio, con generador de ECG y sondas en cada etapa |
| `senales_prueba/ECG_75_un_ciclo.txt` | Un ciclo de ECG de 75 lpm (tiempo, tensión) para el generador por archivo |
| `senales_prueba/ECG_75_60Hz_un_ciclo.txt` | El mismo ciclo con interferencia de 60 Hz |
| `capturas/proteus_simulacion_ecg.png` | Resultado: salida del AD620, etapas de filtrado y salida al ADC centrada en 1,65 V |
| `capturas/bode_cadena_analogica.png` | Respuesta en frecuencia de la cadena completa (modelo nodal) |

## Cómo ejecutar
1. Abrir `ECG_Directa_simulacion.pdsprj` en Proteus 8.13.
2. Verificar que el generador de entrada apunte a `senales_prueba/ECG_75_un_ciclo.txt` (si se movió la carpeta, volver a seleccionar el archivo en las propiedades del generador).
3. Ejecutar la simulación de la gráfica analógica (barra espaciadora sobre la gráfica). Los conectores sin modelo están excluidos de la simulación.

## Resultados
- Salida del AD620 ≈ 6 mV de pico R para 1 mV de entrada (G = 5,94).
- Salida al ADC ≈ ±50–70 mV alrededor de 1,65 V (ganancia total ≈ 65).
- Modelo nodal: ganancia máxima 63,8 V/V (36,1 dB), banda a −3 dB de 0,48 a 36,4 Hz, 27 dB de atenuación en 60 Hz y todos los polos estables.
