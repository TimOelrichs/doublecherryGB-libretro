#pragma once

extern float dcgb_audio_bass_boost_strength;

// Filter-Zustand für den Bass-Extraktor
static float bass_state_l = 0.0f;
static float bass_state_r = 0.0f;

static inline void gb_apply_bass_boost(int16_t& l, int16_t& r, float strength)
{
    if (strength <= 0.0f) return;

    // In Gleitkommazahl umwandeln [-1.0, 1.0]
    float fl = (float)l / 32768.0f;
    float fr = (float)r / 32768.0f;

    // Tiefpass-Filter isoliert die tiefen Frequenzen (ca. unter 150-200 Hz)
    bass_state_l += (fl - bass_state_l) * 0.12f;
    bass_state_r += (fr - bass_state_r) * 0.12f;

    // Den isolierten Bassanteil mit der gewünschten Stärke multiplizieren und addieren
    float boosted_l = fl + (bass_state_l * strength * 1.8f);
    float boosted_r = fr + (bass_state_r * strength * 1.8f);

    // Begrenzung (Clamping), damit es bei starkem Boost nicht digital übersteuert
    boosted_l = fmaxf(-1.0f, fminf(1.0f, boosted_l));
    boosted_r = fmaxf(-1.0f, fminf(1.0f, boosted_r));

    // Zurück nach int16_t konvertieren
    l = (int16_t)(boosted_l * 32767.0f);
    r = (int16_t)(boosted_r * 32767.0f);
}