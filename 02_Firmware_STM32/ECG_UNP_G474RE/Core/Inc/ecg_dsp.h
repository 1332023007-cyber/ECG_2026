/* ecg_dsp.h - Procesamiento ECG en tiempo real (NUCLEO-G474RE)
 * Filtro de media movil + deteccion de picos R + frecuencia cardiaca (BPM).
 * C puro: no depende de HAL, se puede probar en PC.
 */
#ifndef ECG_DSP_H
#define ECG_DSP_H
#include <stdint.h>

#define ECG_FS_HZ        500u   /* frecuencia de muestreo (Hz)               */
#define ECG_MA_N         8u     /* longitud de la media movil (muestras)      */
#define ECG_REFRACT_MS   250u   /* periodo refractario tras un latido (ms)    */
#define ECG_RR_AVG       4u     /* latidos promediados para el BPM            */

typedef struct {
    /* media movil */
    uint16_t buf[ECG_MA_N];
    uint32_t sum;
    uint8_t  idx;
    uint8_t  filled;
    /* linea base (EMA lenta) y detector */
    int32_t  base_q8;        /* linea base en Q8                            */
    int32_t  env;            /* envolvente de picos (cuentas)               */
    int32_t  prev, prev2;    /* muestras anteriores (sin linea base)        */
    uint32_t n;              /* contador de muestras                        */
    uint32_t last_beat;      /* muestra del ultimo latido                   */
    uint32_t rr[ECG_RR_AVG]; /* ultimos intervalos RR (muestras)            */
    uint8_t  rr_count, rr_idx;
    uint16_t bpm;            /* ultimo BPM calculado (0 = aun no hay)       */
} ecg_dsp_t;

void     ecg_dsp_init(ecg_dsp_t *s);
/* Procesa una muestra cruda del ADC (0..4095).
 * Devuelve la muestra filtrada (0..4095). *beat = 1 si en esta muestra se detecto un pico R. */
uint16_t ecg_dsp_step(ecg_dsp_t *s, uint16_t raw, uint8_t *beat);

#endif
