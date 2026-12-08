#pragma once
#include "AudioState.h"

extern float dcgb_audio_lowpass_multiplicator;

// --- Lowpass Filter (DAC Smoothing) ---
static inline void gb_apply_lowpass(int& current_l, int& current_r)
{
    if (dcgb_audio_lowpass_multiplicator > 0.0f)
    {
        gb_audio.l_lp += (int)((current_l - gb_audio.l_lp) * dcgb_audio_lowpass_multiplicator);
        gb_audio.r_lp += (int)((current_r - gb_audio.r_lp) * dcgb_audio_lowpass_multiplicator);

        current_l = gb_audio.l_lp;
        current_r = gb_audio.r_lp;
    }
    else
    {
        gb_audio.l_lp = current_l;
        gb_audio.r_lp = current_r;
    }
}