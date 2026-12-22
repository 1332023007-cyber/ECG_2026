# Aplicación de PC – Instrumento virtual en LabVIEW

`ECG_Nucleo_Monitor.vi` (**LabVIEW 2026 Q3** + **NI-VISA**) recibe los datos de la NUCLEO por puerto serie y muestra el ECG en tiempo real.

## Estructura del VI
1. **VISA Configure Serial Port** (antes del bucle): puerto seleccionable en el panel (`PUERTO COM`) y 230 400 baudios.
2. **VISA Read** dentro de un bucle While.
3. **Case** según la línea: si empieza con `B` es un latido → `Decimal String To Number` → indicador **Frecuencia cardíaca (lpm)**; si no, `Scan From String "%f,%f"` → señal cruda y señal filtrada en la NUCLEO.
4. Sobre la señal cruda:
   - **IIR:** Butterworth Filter PtByPt, pasa-bajos de orden 4, fc = 40 Hz, fs = 500 Hz.
   - **FIR:** Mean PtByPt, media móvil de 15 muestras.
   - **FFT:** Auto Power Spectrum PtByPt, 1024 muestras, dt = 0,002 s (Δf = 0,49 Hz).
5. Las cuatro señales van a un Waveform Chart (crudo, media móvil de la NUCLEO, IIR y FIR) y el espectro a un Waveform Graph de 0 a 125 Hz en escala logarítmica. Botón **DETENER**.

## Uso
1. Conectar la NUCLEO por USB (prueba de banco) y elegir su puerto COM (STMicroelectronics STLink Virtual COM Port) en `PUERTO COM`.
2. Ejecutar el VI (flecha *Run*).
3. Para el enlace aislado (PC817 + adaptador USB–TTL): elegir el COM del adaptador, cambiar la constante de velocidad a 19 200, la fs del Butterworth a 125 Hz y el dt del espectro a 0,008 s.

`capturas/` contiene el diagrama de bloques y el panel con el ECG sintético de 75 lpm.
