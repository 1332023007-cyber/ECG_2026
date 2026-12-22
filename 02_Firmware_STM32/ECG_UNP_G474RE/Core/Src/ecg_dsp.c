#include "ecg_dsp.h"
#include <string.h>

void ecg_dsp_init(ecg_dsp_t *s)
{
    memset(s, 0, sizeof(*s));
    s->base_q8 = 2048 << 8;          /* el ECG llega centrado en 1.65 V */
    s->env = 200;
}

uint16_t ecg_dsp_step(ecg_dsp_t *s, uint16_t raw, uint8_t *beat)
{
    *beat = 0;

    /* ---- 1) Media movil de N puntos: y[n] = (1/N) * sum(x[n-k]) ---- */
    s->sum += raw;
    s->sum -= s->buf[s->idx];
    s->buf[s->idx] = raw;
    s->idx = (uint8_t)((s->idx + 1u) % ECG_MA_N);
    if (s->filled < ECG_MA_N) s->filled++;
    uint16_t y = (uint16_t)(s->sum / s->filled);

    /* ---- 2) Quitar linea base (EMA con alfa = 1/256, ~0.3 Hz) ---- */
    s->base_q8 += (((int32_t)y << 8) - s->base_q8) >> 8;  /* base += (y-base)/256 */
    int32_t x = (int32_t)y - (s->base_q8 >> 8);

    /* ---- 3) Detector de pico R con umbral adaptativo ---- */
    /* La envolvente baja lentamente (~2 s) y sube con cada pico. */
    if (x > s->env) s->env = x;
    else if ((s->n & 7u) == 0) s->env -= (s->env >> 7) + 1;
    if (s->env < 60) s->env = 60;              /* piso para no disparar con ruido */

    int32_t thr = (s->env * 6) / 10;           /* umbral = 60 % de la envolvente */
    uint32_t refract = (ECG_REFRACT_MS * ECG_FS_HZ) / 1000u;

    /* maximo local (prev es pico si es mayor que vecinos) y por encima del umbral */
    if (s->prev > thr && s->prev >= s->prev2 && s->prev > x &&
        (s->n - s->last_beat) > refract) {
        uint32_t beat_n = s->n - 1u;
        if (s->last_beat != 0) {
            uint32_t rr = beat_n - s->last_beat;
            s->rr[s->rr_idx] = rr;
            s->rr_idx = (uint8_t)((s->rr_idx + 1u) % ECG_RR_AVG);
            if (s->rr_count < ECG_RR_AVG) s->rr_count++;
            uint32_t acc = 0;
            for (uint8_t i = 0; i < s->rr_count; i++) acc += s->rr[i];
            uint32_t rr_mean = acc / s->rr_count;
            if (rr_mean) s->bpm = (uint16_t)((60u * ECG_FS_HZ + rr_mean / 2u) / rr_mean);
        }
        s->last_beat = beat_n ? beat_n : 1u;
        *beat = 1;
    }
    s->prev2 = s->prev;
    s->prev = x;
    s->n++;
    return y;
}
