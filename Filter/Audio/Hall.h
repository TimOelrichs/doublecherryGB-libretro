#pragma once
#include <cstdint>
#include <cmath>

extern float dcgb_audio_reverb_mix;

#define REVERB_BUFFER_SIZE 8192

struct gb_reverb_state
{
    int16_t buffer_l[REVERB_BUFFER_SIZE] = {0};
    int16_t buffer_r[REVERB_BUFFER_SIZE] = {0};
    int     index = 0;
    // Dämpfungs-Variablen für den Feedback-Lowpass (killt das Rauschen)
    float   feedback_l = 0.0f;
    float   feedback_r = 0.0f;
};

// Globaler Zustand für den Hall (analog zu gb_audio)
static gb_reverb_state gb_reverb;

static inline void gb_apply_reverb(int16_t& l, int16_t& r)
{
    if (dcgb_audio_reverb_mix <= 0.0f) return;

    // 1. Richtig in die Vergangenheit schauen (Minus statt Plus!)
    int delay_samples = 4000; // ca. 90ms bei 44.1kHz
    int delay_tap = (gb_reverb.index - delay_samples + REVERB_BUFFER_SIZE) % REVERB_BUFFER_SIZE;

    // Alten Hall-Wert aus dem Puffer holen
    float delayed_l = (float)gb_reverb.buffer_l[delay_tap];
    float delayed_r = (float)gb_reverb.buffer_r[delay_tap];

    // 2. Feedback-Dämpfung (Lowpass im Hall-Kreis, verhindert das Rauschen/Aufschaukeln)
    gb_reverb.feedback_l += (delayed_l - gb_reverb.feedback_l) * 0.4f;
    gb_reverb.feedback_r += (delayed_r - gb_reverb.feedback_r) * 0.4f;

    // Trockenes Signal mit gedämpftem Hall mischen (Wet/Dry)
    float wet_l = (float)l + gb_reverb.feedback_l * 0.5f;
    float wet_r = (float)r + gb_reverb.feedback_r * 0.5f;

    // 3. Neues Signal zurück in den Ringpuffer schreiben (mit dosiertem Feedback)
    gb_reverb.buffer_l[gb_reverb.index] = (int16_t)((float)l + gb_reverb.feedback_l * 0.4f);
    gb_reverb.buffer_r[gb_reverb.index] = (int16_t)((float)r + gb_reverb.feedback_r * 0.4f);

    gb_reverb.index = (gb_reverb.index + 1) % REVERB_BUFFER_SIZE;

    // 4. Finaler Mix: Originalsignal + Hall-Anteil
    float final_l = (float)l * (1.0f - dcgb_audio_reverb_mix) + wet_l * dcgb_audio_reverb_mix;
    float final_r = (float)r * (1.0f - dcgb_audio_reverb_mix) + wet_r * dcgb_audio_reverb_mix;

    // Begrenzung (Clamping)
    l = (final_l > 32767.0f) ? 32767 : (final_l < -32767.0f) ? -32767 : (int16_t)final_l;
    r = (final_r > 32767.0f) ? 32767 : (final_r < -32767.0f) ? -32767 : (int16_t)final_r;
}