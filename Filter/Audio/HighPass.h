#pragma once
#include "AudioState.h"

// --- Highpass Filter (DC-Blocker) ---

extern float dcgb_audio_highpass_multiplicator;
static inline void gb_apply_highpass(int& current_l, int& current_r)
{
    if (dcgb_audio_highpass_multiplicator > 0.0f)
    {
        int l_hp = current_l - gb_audio.l_prev + (int)(gb_audio.l_hp * dcgb_audio_highpass_multiplicator);
        int r_hp = current_r - gb_audio.r_prev + (int)(gb_audio.r_hp * dcgb_audio_highpass_multiplicator);

        gb_audio.l_prev = current_l;
        gb_audio.r_prev = current_r;
        gb_audio.l_hp = l_hp;
        gb_audio.r_hp = r_hp;

        current_l = l_hp;
        current_r = r_hp;
    }
    else
    {
        gb_audio.l_prev = current_l;
        gb_audio.r_prev = current_r;
        gb_audio.l_hp = current_l;
        gb_audio.r_hp = current_r;
    }
}