#pragma once

extern int dcgb_audio_crossfeed_mode;

enum crossfeed_mode {
    CROSSFEED_OFF = 0,
    CROSSFEED_LIGHT = 1,
    CROSSFEED_MEDIUM = 2,
    CROSSFEED_STRONG = 3
};

static inline void gb_apply_crossfeed(int16_t& l, int16_t& r)
{
    if (dcgb_audio_crossfeed_mode == CROSSFEED_OFF) return;

    // Light: 20% | Medium: 30% | Strong: 40%
    float blend_factor = 0.2f;
    if (dcgb_audio_crossfeed_mode == CROSSFEED_MEDIUM) blend_factor = 0.30f;
    else if (dcgb_audio_crossfeed_mode == CROSSFEED_STRONG) blend_factor = 0.40f;

    float fl = (float)l;
    float fr = (float)r;

    // Crossfeed-Berechnung: Jeder Kanal bekommt einen kleinen Anteil des Gegenkanals
    float mixed_l = fl * (1.0f - blend_factor) + fr * blend_factor;
    float mixed_r = fr * (1.0f - blend_factor) + fl * blend_factor;

    // Zurückschreiben mit Begrenzung (Clamping)
    l = (mixed_l > 32767.0f) ? 32767 : (mixed_l < -32767.0f) ? -32767 : (int16_t)mixed_l;
    r = (mixed_r > 32767.0f) ? 32767 : (mixed_r < -32767.0f) ? -32767 : (int16_t)mixed_r;
}
