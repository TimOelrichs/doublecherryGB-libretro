#pragma once

#include "BassBoost.h"
#include "BitCrusher.h"
#include "Chorus.h"
#include "CrossFeed.h"
#include "Compressor.h"
#include "Hall.h"
#include "HighPass.h"
#include "LowPass.h"
#include "SoftClip.h"

#define MSG_FRAMES 60
// Original code hard-coded SAMPLES_PER_FRAME = 44100/60 = 735.
// Real GB fps is 4194304/70224 = 59.7275, so 735 samples/frame at
// the advertised 44100 Hz is a 0.46% slow drift (audio falls behind
// video). The new logic in refresh() error-diffuses the exact
// integer count per frame so the long-run rate is exactly 44100 Hz.
#define AUDIO_SAMPLE_RATE          44100u
#define GB_CLOCKS_PER_FRAME        70224u
#define GB_CLOCKS_PER_SECOND       4194304u
// Worst-case sample count for any single frame at 44100 Hz: 739.
#define AUDIO_MAX_SAMPLES_PER_FRAME 740

extern bool dcgb_audio_filter_enabled;
extern float dcgb_audio_reverb_mix;
extern float dcgb_audio_compressor_strength;
extern float dcgb_audio_bass_boost_strength;
extern float dcgb_audio_bitcrusher_strength;
extern float dcgb_audio_chorus_strength;


// Falls du den globalen stream woanders noch brauchst, bleibt er erhalten.
static int16_t stream[AUDIO_MAX_SAMPLES_PER_FRAME * 2];

static inline void apply_audio_effects(int16_t* buf, int count) {

    if (dcgb_audio_filter_enabled && buf != nullptr)
    {
        for (int i = 0; i < count; ++i)
        {

            int16_t& l = buf[i * 2 + 0];
            int16_t& r = buf[i * 2 + 1];

            int current_l = l;
            int current_r = r;

            gb_apply_highpass(current_l, current_r);
            gb_apply_lowpass(current_l, current_r);
            gb_apply_softclip(l, r, current_l, current_r);

            gb_apply_bitcrusher(l, r, dcgb_audio_bitcrusher_strength);
            gb_apply_bass_boost(l, r, dcgb_audio_bass_boost_strength);
            gb_apply_chorus(l, r, dcgb_audio_chorus_strength);
            gb_apply_crossfeed(l, r);
            gb_apply_reverb(l, r);
            gb_apply_compressor(l, r, dcgb_audio_compressor_strength);
        }
    }
}