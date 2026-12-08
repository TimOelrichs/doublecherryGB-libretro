#pragma once

extern float dcgb_audio_softclip_multiplicator;
// --- Softclip / Limiter ---

static inline int16_t gb_softclip(float x, float strength)
{
    // cubic softclip
    x -= strength * (x * x * x) * 1.0e-10f;

    if (x >  32767.f) return  32767;
    if (x < -32768.f) return -32768;
    return (int16_t)x;
}

static inline void gb_apply_softclip(int16_t& l, int16_t& r, int current_l, int current_r)
{
    if (dcgb_audio_softclip_multiplicator > 0.0f)
    {
        // Nutzt den Multiplikator direkt als Stärke (ggf. mit Faktor skaliert, z.B. * 0.5f)
        float clip_strength = dcgb_audio_softclip_multiplicator;

        l = gb_softclip(current_l, clip_strength);
        r = gb_softclip(current_r, clip_strength);
    }
    else
    {
        l = (current_l > 32767) ? 32767 : (current_l < -32767) ? -32767 : (int16_t)current_l;
        r = (current_r > 32767) ? 32767 : (current_r < -32767) ? -32767 : (int16_t)current_r;
    }
}