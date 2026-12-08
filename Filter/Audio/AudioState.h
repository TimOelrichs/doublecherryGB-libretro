#pragma once
#include <cstdint>

struct gb_audio_state
{
    float l_lp = 0.0f, r_lp = 0.0f;
    float l_hp = 0.0f, r_hp = 0.0f;
    float l_prev = 0.0f, r_prev = 0.0f;
};

extern gb_audio_state gb_audio;