/*--------------------------------------------------
   TGB Dual - Gameboy Emulator -
   Copyright (C) 2001  Hii

   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License
   as published by the Free Software Foundation; either version 2
   of the License, or (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/

// libretro implementation of the renderer, should probably be renamed from dmy.

#include <string.h>
//#include <math.h>
#include <cmath>
//#include <time.h>
#include <vector>
#include <algorithm>
#include <memory>

#include "dmy_renderer.h"
#include "../gb_core/gb.h"
#include "DoubleCherryEngine/libretro.h"
#include "../Filter/Video/VideoFilter.hpp"
#include "./Filter/Audio/AudioFilterChain.h"
#include "gbc_lut_accurate.h"
#include "DoubleCherryEngine/libretro.h"
#include "../extern/libretro-common/include/time/rtime.h"
#include <ctime>



extern std::vector<gb* > v_gb;
extern int emulated_gbs;
extern int max_gbs; 
extern int _number_of_local_screens;
extern bool gbc_color_correction_enabled;
extern bool is_gbc_rom; 
extern enum color_correction_mode gbc_cc_mode;
extern bool detect_as_gba;

extern bool gbc_lcd_interlacing_enabled;
extern bool gbc_lcd_interfacing_fast;
extern float gbc_lcd_interlacing_brightness;
extern float light_temperature; 
extern int gbc_rgbSubpixel_upscale_factor;
extern int gb_dotMarix_upscale_factor;
extern bool gbc_lcd_blur_effect_enabled;
extern bool useDmgGhosting;

extern uint8_t audio_mix_mode;

gb_audio_state gb_audio;

extern retro_log_printf_t log_cb;
extern retro_video_refresh_t video_cb;
extern retro_audio_sample_batch_t audio_batch_cb;
extern retro_input_poll_t input_poll_cb;
extern retro_input_state_t input_state_cb;
extern retro_environment_t environ_cb;
extern bool cocktail_mode_enabled;
extern bool cocktail_mode_vertical;

extern bool gblink_enable;

extern bool rgb565_mode;
extern int audio_2p_mode;

extern uint8_t audio_mix_mode;
extern bool dcgb_audio_highpass_enabled;
extern bool dcgb_audio_lowpass_enabled;
extern bool dcgb_audio_softclip_enabled;

extern int sample_rate;

#define MSG_FRAMES 60
#define SAMPLES_PER_FRAME (sample_rate/60)

extern bool _screen_vertical;
extern bool _screen_4p_split; 
extern bool _screen_switched; // set to draw player 2 on the left/top
extern bool libretro_supports_bitmasks;
extern int _show_player_screen; // 0 = p1 only, 1 = p2 only, 2 = both players

extern retro_set_sensor_state_t set_sensor_state;
extern retro_sensor_get_input_t get_sensor_input;
extern struct retro_sensor_interface sensor_interface;

extern bool use_system_clock;


void dmy_renderer::generateGradientInit() {

    GBPaletteManager::GlobalInit();
    GBPalette& active = GBPaletteManager::paletteDatabase["Black and White"];

    for (int i = 0; i < GRADIENT_STEPS; ++i) {
        float t = static_cast<float>(i) / (GRADIENT_STEPS - 1);
        int lower = static_cast<int>(t * 3.0f);
        int upper = std::min(lower + 1, 3);
        float local_t = (t * 3.0f) - lower;

        // Direkter Zugriff auf die R, G, B Werte der Palette
        const GBColor& c1 = active.colors[lower];
        const GBColor& c2 = active.colors[upper];

        uint8_t r = static_cast<uint8_t>(((1.0f - local_t) * c1.r) + (local_t * c2.r));
        uint8_t g = static_cast<uint8_t>(((1.0f - local_t) * c1.g) + (local_t * c2.g));
        uint8_t b = static_cast<uint8_t>(((1.0f - local_t) * c1.b) + (local_t * c2.b));


        blended_palette[i] = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
        //blended_palette[i] = rgb888_to_rgb565(r, g, b);
    }
}

void dmy_renderer::generateGradient() {

    GBPaletteManager::GlobalInit();
    const GBPalette& active = v_gb[which_gb]->get_paletteManager()->GetCurrent();

    for (int i = 0; i < GRADIENT_STEPS; ++i) {
        float t = static_cast<float>(i) / (GRADIENT_STEPS - 1);
        int lower = static_cast<int>(t * 3.0f);
        int upper = std::min(lower + 1, 3);
        float local_t = (t * 3.0f) - lower;

        // Direkter Zugriff auf die R, G, B Werte der Palette
        const GBColor& c1 = active.colors[lower];
        const GBColor& c2 = active.colors[upper];

        uint8_t r = static_cast<uint8_t>(((1.0f - local_t) * c1.r) + (local_t * c2.r));
        uint8_t g = static_cast<uint8_t>(((1.0f - local_t) * c1.g) + (local_t * c2.g));
        uint8_t b = static_cast<uint8_t>(((1.0f - local_t) * c1.b) + (local_t * c2.b));

        // In das Format für den Buffer umwandeln (RGB565)
         blended_palette[i] = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
        //blended_palette[i] = rgb888_to_rgb565(r, g, b);
    }
}



/*
void dmy_renderer::generateGradient() {
    for (int i = 0; i < GRADIENT_STEPS; ++i) {
        float t = static_cast<float>(i) / (GRADIENT_STEPS - 1);
        int lower = static_cast<int>(t * 3.0f);
        int upper = std::min(lower + 1, 3);
        float local_t = (t * 3.0f) - lower;

        uint32_t c1 = DMG_PALETTE[lower];
        uint32_t c2 = DMG_PALETTE[upper];

        uint8_t r = static_cast<uint8_t>(((1.0f - local_t) * ((c1 >> 24) & 0xFF)) + (local_t * ((c2 >> 24) & 0xFF)));
        uint8_t g = static_cast<uint8_t>(((1.0f - local_t) * ((c1 >> 16) & 0xFF)) + (local_t * ((c2 >> 16) & 0xFF)));
        uint8_t b = static_cast<uint8_t>(((1.0f - local_t) * ((c1 >> 8) & 0xFF)) + (local_t * ((c2 >> 8) & 0xFF)));

        blended_palette[i] = rgb888_to_rgb565(r, g, b);
    }
}*/

extern bool useGbcLCDforDmG;



static inline void temperature_tint(double temperature, double* r, double* g, double* b)
{
    if (temperature >= 0) {
        *r = 1.0;
        *g = std::pow(1.0 - temperature, 0.375);
        if (temperature >= 0.75) {
            *b = 0.0;
        }
        else {
            *b = std::sqrt(0.75 - temperature) / std::sqrt(0.75);
        }
    }
    else {
        *b = 1.0;
        double squared = temperature * temperature;
        *g = 0.125 * squared + 0.3 * temperature + 1.0;
        *r = 0.21875 * squared + 0.5 * temperature + 1.0;
    }
}

void  generateGradient();






dmy_renderer::dmy_renderer(int which)
{
    which_gb = which;

    //  if (!rgb565_checked)
    {
        rgb565_checked = true;

        //retro_pixel_format fmt = RETRO_PIXEL_FORMAT_XRGB8888;
        rgb565 = rgb565_mode; // Default

        //gradient for DMG LCD Ghosting effect
        generateGradientInit();
        //const GBPalette& active = GBPaletteManager::paletteDatabase["Black and White"];

        std::fill_n(last_frame, 160 * 144, 0xFFFF);
    }
}


extern bool gyro_motion_landscape_mode; // false = Portrait, true = Landscape
extern float gyro_motion_tilt_deg;      // e.g., 0.0f, 15.0f, 30.0f, 45.0f

uint16_t dmy_renderer::get_sensor(bool x_y) {
    // Neutral value as defined in MBC7
    const uint16_t base_value = 0x81D0;
    static bool sensors_initialized = false;
    static bool sensors_available = false;

    // Initialize sensors on the first call
    if (!sensors_initialized) {
        sensors_initialized = true;
        if (set_sensor_state) {
            // Enable accelerometer and gyroscope at 60 Hz
            sensors_available = set_sensor_state(0, RETRO_SENSOR_ACCELEROMETER_ENABLE, 60);
            set_sensor_state(0, RETRO_SENSOR_GYROSCOPE_ENABLE, 60);
        }
    }

    if (sensors_available && get_sensor_input) {
        float raw_x = get_sensor_input(0, RETRO_SENSOR_ACCELEROMETER_X);
        float raw_y = get_sensor_input(0, RETRO_SENSOR_ACCELEROMETER_Y);

        float horiz_g = 0.0f; // Left/Right axis for MBC7 X
        float vert_g  = 0.0f; // Forward/Backward axis for MBC7 Y

        if (!gyro_motion_landscape_mode) {
            // Portrait orientation
            horiz_g = raw_x;
            vert_g  = raw_y;
        } else {
            // Landscape orientation: swap axes and adjust sign for device rotation
            horiz_g = -raw_y;
            vert_g  = raw_x;
        }

        // Convert comfortable neutral tilt angle from degrees to g (approximate)
        constexpr float deg_to_rad = 3.14159265f / 180.0f;
        float tilt_offset_g = std::sin(gyro_motion_tilt_deg * deg_to_rad);

        // Subtract tilt offset from the vertical axis
        vert_g -= tilt_offset_g;

        float active_g = x_y ? horiz_g : vert_g;

        // Apply deadzone after offset so the neutral holding angle stays steady
        constexpr float deadzone = 0.1f;
        if (std::abs(active_g) < deadzone) {
            return base_value;
        }

        // Clamp values to prevent overflow on steep tilts
        active_g = std::clamp(active_g, -2.0f, 2.0f);

        // Scale accelerometer value (1G ≈ 0x70 variation per MBC7 spec)
        int16_t mapped_value = static_cast<int16_t>(active_g * 0x70);

        if (x_y) {
            // X-axis: tilting left = positive values
            return base_value + mapped_value;
        } else {
            // Y-axis: tilting forward = positive values (inverted)
            return base_value - mapped_value;
        }
    }

    // Fallback: Analog stick
    int16_t analog_x = input_state_cb(0, RETRO_DEVICE_ANALOG, RETRO_DEVICE_INDEX_ANALOG_LEFT, RETRO_DEVICE_ID_ANALOG_X);
    int16_t analog_y = input_state_cb(0, RETRO_DEVICE_ANALOG, RETRO_DEVICE_INDEX_ANALOG_LEFT, RETRO_DEVICE_ID_ANALOG_Y);

    if (x_y) {
        int16_t mapped_x = -analog_x;
        return base_value + (mapped_x / 256);
    } else {
        int16_t mapped_y = -analog_y;
        return base_value + (mapped_y / 256);
    }
}


word dmy_renderer::map_color(word gb_col)
{
    if (is_gbc_rom && gbc_color_correction_enabled)
    {
        const unsigned r = gb_col & 0x1F;
        const unsigned g = gb_col >> 5 & 0x1F;
        const unsigned b = gb_col >> 10 & 0x1F;

        unsigned rFinal = 0;
        unsigned gFinal = 0;
        unsigned bFinal = 0;

        switch (gbc_cc_mode)
        {
            case GAMBATTE_SIMPLE:
            {
                rFinal = ((r * 13) + (g * 2) + b) >> 4;
                gFinal = ((g * 3) + b) >> 2;
                bFinal = ((r * 3) + (g * 2) + (b * 11)) >> 4;
                break;
            }
            case GAMBATTE_ACCURATE:
            {
                // Werte für GBA Enhanced Mode
                bool gba_enhanced = detect_as_gba; // eigene bool Variable
                float ccLum, ccR, ccG, ccB, ccRG, ccRB, ccGR, ccGB, ccBR, ccBG;
                float adjustedGamma;
                constexpr float CC_TARGET_GAMMA = 2.2f;
                constexpr float rgbMax = 31.0f;
                constexpr float rgbMaxInv = 1.0f / rgbMax;
                constexpr float displayGammaInv = 1.0f / CC_TARGET_GAMMA;

                if (gba_enhanced)
                {
                    ccLum = 0.94f; ccR = 0.82f; ccG = 0.665f; ccB = 0.73f;
                    ccRG = 0.125f; ccRB = 0.195f; ccGR = 0.24f; ccGB = 0.075f;
                    ccBR = -0.06f; ccBG = 0.21f;
                    adjustedGamma = CC_TARGET_GAMMA + 1.0f; // GBA_CC_GAMMA_ADJ
                }
                else
                {
                    ccLum = 0.94f; ccR = 0.82f; ccG = 0.665f; ccB = 0.73f;
                    ccRG = 0.125f; ccRB = 0.195f; ccGR = 0.24f; ccGB = 0.075f;
                    ccBR = -0.06f; ccBG = 0.21f;
                    adjustedGamma = CC_TARGET_GAMMA - 0.5f; // GBC_CC_GAMMA_ADJ
                }

                float rFloat = std::pow(static_cast<float>(r) * rgbMaxInv, adjustedGamma);
                float gFloat = std::pow(static_cast<float>(g) * rgbMaxInv, adjustedGamma);
                float bFloat = std::pow(static_cast<float>(b) * rgbMaxInv, adjustedGamma);

                float rCorrect = ccLum * ((ccR * rFloat) + (ccGR * gFloat) + (ccBR * bFloat));
                float gCorrect = ccLum * ((ccRG * rFloat) + (ccG * gFloat) + (ccBG * bFloat));
                float bCorrect = ccLum * ((ccRB * rFloat) + (ccGB * gFloat) + (ccB * bFloat));

                rCorrect = std::clamp(rCorrect, 0.0f, 1.0f);
                gCorrect = std::clamp(gCorrect, 0.0f, 1.0f);
                bCorrect = std::clamp(bCorrect, 0.0f, 1.0f);

                rCorrect = std::pow(rCorrect, displayGammaInv);
                gCorrect = std::pow(gCorrect, displayGammaInv);
                bCorrect = std::pow(bCorrect, displayGammaInv);

                rCorrect = std::clamp(rCorrect, 0.0f, 1.0f);
                gCorrect = std::clamp(gCorrect, 0.0f, 1.0f);
                bCorrect = std::clamp(bCorrect, 0.0f, 1.0f);

                rFinal = static_cast<unsigned>((rCorrect * rgbMax) + 0.5f) & 0x1F;
                gFinal = static_cast<unsigned>((gCorrect * rgbMax) + 0.5f) & 0x1F;
                bFinal = static_cast<unsigned>((bCorrect * rgbMax) + 0.5f) & 0x1F;
                break;
            }
            default:
                break;
        }

        // Licht-Temperatur anwenden
        if (light_temperature != 0.0) {
            double rf = static_cast<double>(rFinal) / 31.0;
            double gf = static_cast<double>(gFinal) / 31.0;
            double bf = static_cast<double>(bFinal) / 31.0;

            double tint_r, tint_g, tint_b;
            temperature_tint(light_temperature, &tint_r, &tint_g, &tint_b);

            rf *= tint_r; gf *= tint_g; bf *= tint_b;

            rFinal = static_cast<unsigned>(std::round(std::clamp(rf, 0.0, 1.0) * 31.0)) & 0x1F;
            gFinal = static_cast<unsigned>(std::round(std::clamp(gf, 0.0, 1.0) * 31.0)) & 0x1F;
            bFinal = static_cast<unsigned>(std::round(std::clamp(bf, 0.0, 1.0) * 31.0)) & 0x1F;
        }

        if (rgb565) return rFinal << 11 | gFinal << 6 | bFinal;
        return bFinal << 10 | gFinal << 5 | rFinal;
    }

    // Fallback:
    if (rgb565)
    {
        return ((gb_col & 0x7C00) >> 10) |   // B -> R
               ((gb_col & 0x03E0) << 1)  |   // G -> G
               ((gb_col & 0x001F) << 11);    // R -> B
    }
    else
    {
        return ((gb_col & 0x001F) << 10) |
               ((gb_col & 0x03E0))       |
               ((gb_col & 0x7C00) >> 10);
    }
}

word dmy_renderer::unmap_color(word gb_col)
{
#ifndef SKIP_COLOR_CORRECTION
#ifndef FRONTEND_SUPPORTS_RGB565
   if(rgb565)
   {
#endif
      return ((gb_col&0x001f) << 10) |
         ((gb_col&0x07c0) >>  1) |
         ((gb_col&0xf800) >> 11);
#ifndef FRONTEND_SUPPORTS_RGB565
   }
   return ((gb_col&0x001f) << 10) |
      ((gb_col&0x03e0)      ) |
      ((gb_col&0x7c00) >> 10);
#endif
#else
   return gb_col;
#endif
}








static inline void gb_hq_process(
    const int16_t* in,
    int16_t* out,
    int frames,
    const gb_audio_profile& profile
)
{
    for (int i = 0; i < frames; ++i)
    {
        // --- 4× oversample (zero stuffing) ---
        for (int o = 0; o < OVERSAMPLE; ++o)
        {
            float l = (o == 0) ? in[i*2 + 0] : 0.0f;
            float r = (o == 0) ? in[i*2 + 1] : 0.0f;
            hq_push(l, r);
        }

        // --- noch nicht genug Daten? ---
        if (hq.filled < (SINC_TAPS * 2 + 1) * OVERSAMPLE)
        {
            out[i*2+0] = in[i*2+0];
            out[i*2+1] = in[i*2+1];
            continue;
        }

        int center =
            (hq.write - 1 - (SINC_TAPS * OVERSAMPLE) + HQ_BUF_SIZE)
            % HQ_BUF_SIZE;

        float l = hq_sinc(hq.l, center);
        float r = hq_sinc(hq.r, center);

        int16_t sl = (int16_t)l;
        int16_t sr = (int16_t)r;

        // --- GB DAC Filter ---
        //gb_filter_sample(sl, sr, profile);

        out[i*2 + 0] = sl;
        out[i*2 + 1] = sr;
    }
}





void dmy_renderer::refresh() {
   // ----------------------------------------------------------------
   // Audio sample count for this frame is now error-diffused so the
   // long-run output rate matches AUDIO_SAMPLE_RATE exactly. All
   // active GBs in multi-GB mode pick the same count (computed by gb0).
   // ----------------------------------------------------------------
   static uint64_t s_audio_accum_cycles = 0;
   static int      s_samples_this_frame = 0;
   if (which_gb == 0)
   {
      s_audio_accum_cycles += (uint64_t)AUDIO_SAMPLE_RATE * GB_CLOCKS_PER_FRAME;
      uint64_t n = s_audio_accum_cycles / GB_CLOCKS_PER_SECOND;
      s_audio_accum_cycles -= n * GB_CLOCKS_PER_SECOND;
      if (n > AUDIO_MAX_SAMPLES_PER_FRAME) n = AUDIO_MAX_SAMPLES_PER_FRAME;
      s_samples_this_frame = (int)n;
   }
   const int samples = s_samples_this_frame;

   constexpr int MAX_GAMEBOYS = 16;
   if (emulated_gbs <= 0 || emulated_gbs > MAX_GAMEBOYS || which_gb < 0 || which_gb >= emulated_gbs)
   {
      return;
   }

   // Akkumulator in int32_t verhindert Überläufe beim Summieren mehrerer GBs
   static int32_t accum_stream[AUDIO_MAX_SAMPLES_PER_FRAME * 2] = {0};
   static int16_t out_stream[AUDIO_MAX_SAMPLES_PER_FRAME * 2]   = {0};

   if (which_gb == 0)
   {
      memset(accum_stream, 0, samples * 2 * sizeof(int32_t));
   }

   int16_t tmp_stream[AUDIO_MAX_SAMPLES_PER_FRAME * 2];
   this->snd_render->render(tmp_stream, samples);

   if (emulated_gbs == 1)
   {
      for (int i = 0; i < samples * 2; ++i)
      {
         accum_stream[i] = tmp_stream[i];
      }
   }
   else if (audio_mix_mode > 0)
   {
      // Dual-/Multi-Channel-Panning über Stereo (L/R), ohne Array-Grenzen zu sprengen
      const int ch = which_gb % 2;
      for (int i = 0; i < samples; ++i)
      {
         int32_t mono = ((int32_t)tmp_stream[(i * 2) + 0] + (int32_t)tmp_stream[(i * 2) + 1]) / 2;
         accum_stream[(i * 2) + ch] += mono;
      }
   }
   else if (audio_2p_mode == which_gb)
   {
      // Nur den ausgewählten Game Boy (0..emulated_gbs-1) ausgeben;
      // alle anderen wurden oben bereits gerendert, um APU-Queues/Clocks aktuell zu halten.
      for (int i = 0; i < samples * 2; ++i)
      {
         accum_stream[i] += tmp_stream[i];
      }
   }

   if (which_gb == emulated_gbs - 1)
   {
      for (int i = 0; i < samples * 2; ++i)
      {
         int32_t s = accum_stream[i];
         if (s > INT16_MAX) s = INT16_MAX;
         if (s < INT16_MIN) s = INT16_MIN;
         out_stream[i] = (int16_t)s;
      }

      if (dcgb_audio_filter_enabled) {
         apply_audio_effects(out_stream, samples);
      }

      audio_batch_cb(out_stream, samples);
   }
}


/*
void dmy_renderer::refresh() {
   static int16_t stream[SAMPLES_PER_FRAME*2];
   // static int16_t stream[SAMPLES_PER_FRAME];

   
   //if (v_gb[1] && gblink_enable)
   //if (emulated_gbs > 1)
   if(true)
   {
        /*
      // if dual gb mode
      if (audio_2p_mode == 2)
      {
         // mix down to one per channel (dual mono)
         int16_t tmp_stream[SAMPLES_PER_FRAME*2];
         this->snd_render->render(tmp_stream, SAMPLES_PER_FRAME);
         for(int i = 0; i < SAMPLES_PER_FRAME; ++i)
         {
            int l = tmp_stream[(i*2)+0], r = tmp_stream[(i*2)+1];
            stream[(i*2)+which_gb] = int16_t( (l+r) / 2 );
         }
      }
      else if (audio_2p_mode == which_gb)
      */
/*
       if (audio_2p_mode == which_gb)
       {
           // only play gb 0 or 1
           static int16_t hq_out[SAMPLES_PER_FRAME * 2];

           this->snd_render->render(stream, SAMPLES_PER_FRAME);

           const gb_audio_profile& profile =
    is_gbc_rom ? GB_PROFILE_GBC : GB_PROFILE_DMG;

    if(dcgb_audio_filter_enabled)
    {
        for (int i = 0; i < SAMPLES_PER_FRAME; ++i)
        {
            gb_filter_sample(
                stream[i*2 + 0],
                stream[i*2 + 1],
                profile
            );

            audio_batch_cb(stream, SAMPLES_PER_FRAME);
            return;
        }
    }

           audio_batch_cb(stream, SAMPLES_PER_FRAME);
           return;
    //TODO: Make options
           gb_hq_process(
               stream,
               hq_out,
               SAMPLES_PER_FRAME,
               profile
           );
           audio_batch_cb(hq_out, SAMPLES_PER_FRAME);
           //audio_batch_cb(stream, SAMPLES_PER_FRAME);

      
       //    memset(stream, 0, sizeof(stream));
       
       }
       if (which_gb >= (emulated_gbs-1))
       {
         // only do audio callback after both gb's are rendered.
         //audio_batch_cb(stream, SAMPLES_PER_FRAME);

         //audio_2p_mode &= 3;
         //memset(stream, 0, sizeof(stream));
        }
   }
   else
   {
      this->snd_render->render(stream, SAMPLES_PER_FRAME);
      audio_batch_cb(stream, SAMPLES_PER_FRAME); 
   }
   fixed_time = time(NULL);

   
}
*/

void dmy_renderer::update_turbo()
{
    bool x = input_state_cb(which_gb, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_X) != 0;
    bool y = input_state_cb(which_gb, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_Y) != 0;

    if (x)
    {
        turbo_a_active = (turbo_a_counter < turbo_pulse_width);
        if (++turbo_a_counter >= turbo_period)
            turbo_a_counter = 0;
    }
    else
    {
        turbo_a_active  = false;
        turbo_a_counter = 0;
    }

    if (y)
    {
        turbo_b_active = (turbo_b_counter < turbo_pulse_width);
        if (++turbo_b_counter >= turbo_period)
            turbo_b_counter = 0;
    }
    else
    {
        turbo_b_active  = false;
        turbo_b_counter = 0;
    }
}
int dmy_renderer::check_pad()
{
    int16_t joypad_bits;
    if (libretro_supports_bitmasks)
        joypad_bits = input_state_cb(which_gb, RETRO_DEVICE_JOYPAD, 0, RETRO_DEVICE_ID_JOYPAD_MASK);
    else
    {
        joypad_bits = 0;
        for (unsigned i = 0; i < (RETRO_DEVICE_ID_JOYPAD_R3 + 1); i++)
            joypad_bits |= input_state_cb(which_gb, RETRO_DEVICE_JOYPAD, 0, i) ? (1 << i) : 0;
    }

    return
       (((joypad_bits & (1 << RETRO_DEVICE_ID_JOYPAD_A))      || turbo_a_active) ? (1 << 0) : 0) |
       (((joypad_bits & (1 << RETRO_DEVICE_ID_JOYPAD_B))      || turbo_b_active) ? (1 << 1) : 0) |
       ((joypad_bits & (1 << RETRO_DEVICE_ID_JOYPAD_SELECT)) ? (1 << 2) : 0) |
       ((joypad_bits & (1 << RETRO_DEVICE_ID_JOYPAD_START))  ? (1 << 3) : 0) |
       ((joypad_bits & (1 << RETRO_DEVICE_ID_JOYPAD_DOWN))   ? (1 << 4) : 0) |
       ((joypad_bits & (1 << RETRO_DEVICE_ID_JOYPAD_UP))     ? (1 << 5) : 0) |
       ((joypad_bits & (1 << RETRO_DEVICE_ID_JOYPAD_LEFT))   ? (1 << 6) : 0) |
       ((joypad_bits & (1 << RETRO_DEVICE_ID_JOYPAD_RIGHT))  ? (1 << 7) : 0);
}

void dmy_renderer::add_gbc_interlacing_effect(byte* buf, int width, int height, int pitch) {

    const float brighten_factor = gbc_lcd_interlacing_brightness;
//    int pitch = width * ((depth + 7) / 8);

    for (int y = is_odd_frame; y < height; y += 2) {


        uint16_t* line = reinterpret_cast<uint16_t*>(buf + y * pitch);


        if (gbc_lcd_interfacing_fast)
        {
            for (int x = 0; x < width; ++x) {
                uint16_t pixel = line[x];

                int r = (pixel >> 11) & 0x1F;
                int g = (pixel >> 5) & 0x3F;
                int b = pixel & 0x1F;

                r = std::min(int(r * brighten_factor), 31);
                g = std::min(int(g * brighten_factor), 63);
                b = std::min(int(b * brighten_factor), 31);

                line[x] = (r << 11) | (g << 5) | b;
            }
        }
        else {

            for (int x = 0; x < width; ++x) {
                line[x] = brighten_rgb565_hsl(line[x], (gbc_lcd_interlacing_brightness - 1.0f));
            }
        }
        
    }
    frame_counter++;
    is_odd_frame = (byte) (frame_counter % 2 == 0);

}

const uint16_t* dmy_renderer::apply_gbc_rgb_subpixel_upscaling(const uint16_t* buffer, int width, int height)
{
    switch (gbc_rgbSubpixel_upscale_factor) {
    case 3:
        return toSubpixel3x3RGB565(buffer, width, height);
    case 6:
        return toSubpixelRGB6x6Bleed(buffer, width, height);
    case 9:
        return toSubpixelRGB9x9Bleed(buffer, width, height);
    default:
        // Wenn kein Upscaling angewendet wird, gib den ursprünglichen Buffer zurück
        return buffer;
    }
}

void dmy_renderer::blend_lastframe(int width, int height, word* frame_buffer)
{
    const int n = width * height;
    if (n > 160 * 144) return;

    if (ghosting_mode == GhostingMode::RGB565_BLEND) {
        for (int i = 0; i < n; ++i) {
            word p = blendRGB565(last_frame[i], frame_buffer[i]);
            last_frame[i] = p;
            frame_buffer[i] = p;
        }
    } else {
        for (int i = 0; i < n; ++i) {
            int idx = mix_toward(last_index[i], pixelToIndex(frame_buffer[i]));
            last_index[i] = (uint8_t)idx;
            frame_buffer[i] = blended_palette[idx];
        }
    }
}

void dmy_renderer::apply_all_gb_effects_and_render(byte* buf, int width, int height, int depth, int pitch)
{
    // DMG Ghosting Effect
    /*
    if (!is_gbc_rom && useDmgGhosting) {
        // Cast buf to 16-bit to work with 16-bit color values
        word* frame_buffer = reinterpret_cast<word*>(buf);

        if (emulated_gbs == 1)
        {
            blend_lastframe(width, height, frame_buffer);
        }

        if (emulated_gbs == 2)
        {
            for (int i = 0; i < width * height; ++i) {
                word blended = blendPixels(last_frame_2p[i], frame_buffer[i]);
                last_frame_2p[i] = frame_buffer[i]; // Update last_frame direkt
                frame_buffer[i] = blended;        // Überschreibe buf sofort
            }
        }
    }*/

    // GBC Interlacing Effect
    if ((is_gbc_rom || useGbcLCDforDmG) && gbc_lcd_interlacing_enabled) {
        add_gbc_interlacing_effect(buf, width, height, pitch);
    }

    // Render DMG
    if (!is_gbc_rom && !useGbcLCDforDmG) {
        if (gb_dotMarix_upscale_factor == 1) {
            video_cb(buf, width, height, pitch);
            return;
        }

        uint16_t gridcolor = v_gb[which_gb]->get_paletteManager()->GetCurrent().colors[1].toRGB565();
        const uint16_t* buffer = DmgDotMatrixUpscale(reinterpret_cast<const word*>(buf),width, height, gb_dotMarix_upscale_factor,gridcolor );
        int new_pitch = width * gb_dotMarix_upscale_factor * ((depth + 7) / 8);
        video_cb(buffer, width * gb_dotMarix_upscale_factor, height * gb_dotMarix_upscale_factor, new_pitch);
        return;
    }

    // Render GBC
    if (gbc_rgbSubpixel_upscale_factor == 1) {
        video_cb(buf, width, height, pitch);
        return;
    }

    const uint16_t* buffer = reinterpret_cast<const word*>(buf);

    // Verwende die neue Funktion für RGB Subpixel Upscaling
    buffer = apply_gbc_rgb_subpixel_upscaling(buffer, width, height);

    if (gbc_lcd_blur_effect_enabled) {
        applyBlurRGB565(const_cast<uint16_t*>(buffer), width * gbc_rgbSubpixel_upscale_factor, height * gbc_rgbSubpixel_upscale_factor);
    }

    int new_pitch = width * gbc_rgbSubpixel_upscale_factor * ((depth + 7) / 8);
    video_cb(buffer, width * gbc_rgbSubpixel_upscale_factor, height * gbc_rgbSubpixel_upscale_factor, new_pitch);
}

void dmy_renderer::render_screen(byte* buf, int width, int height, int depth)
{
    static byte joined_buf[160*144*2*2]; // two screens' worth of 16-bit data
    static byte joined_buf3[160 * 144 * 3 * 2]; // three screens' worth of 16-bit data
    static byte joined_buf4[160 * 144 * 4 * 2]; // four screens' worth of 16-bit data
    //static byte joined_buf8[160 * 144 * 8 * 2];
    static byte joined_buf9[160 * 144 * 9 * 2]; // three screens' worth of 16-bit data
    static byte joined_buf16[160 * 144 * 16 * 2];
    static uint8_t rotate_tmp[160 * 144 * 2]; // RGB565 max

    const int size_single_screen = sizeof(joined_buf) / 2;

    int pitch = width * ((depth + 7) / 8);
    int switched_gb = which_gb;
    if (_screen_switched)
        switched_gb = 1 - switched_gb;


    if (!is_gbc_rom && useDmgGhosting)
    {
        // Cast buf to 16-bit to work with 16-bit color values
        word* frame_buffer = reinterpret_cast<word*>(buf);
        blend_lastframe(width, height, frame_buffer);
    }

    if (_number_of_local_screens == 1 || _show_player_screen == emulated_gbs)
    {
        switch (emulated_gbs)
        {
        case 1: {

                /*
                if (!is_gbc_rom && useDmgGhosting)
                {
                    // Cast buf to 16-bit to work with 16-bit color values
                    word* frame_buffer = reinterpret_cast<word*>(buf);
                    blend_lastframe(width, height, frame_buffer);
                }*/

                apply_all_gb_effects_and_render(buf, width, height, depth, pitch);
                return;
        }
        case 2:
        {
            // are we drawing both gb's to the screen?
            bool show_all_screens = _show_player_screen == emulated_gbs;
            if (show_all_screens)
            {

                uint8_t* src_buf = buf;
                int out_width  = width;
                int out_height = height;
                int out_pitch  = pitch;

                if (cocktail_mode_enabled)
                {
                    if (cocktail_mode_vertical)
                    {
                        if (which_gb == 0)
                        {
                            rotate_framebuffer_90(
                                buf,
                                rotate_tmp,
                                width,
                                height,
                                pitch,
                                height * 2,   // dst_pitch = new_width * bpp
                                2
                            );

                            src_buf    = rotate_tmp;
                            out_width  = height;
                            out_height = width;
                            out_pitch  = height * 2;
                        }
                        else if (which_gb == 1)
                        {

                            rotate_framebuffer_270(
                                buf,
                                rotate_tmp,
                                width,
                                height,
                                pitch,
                                height * 2,
                                2
                            );

                            src_buf    = rotate_tmp;
                            out_width  = height;
                            out_height = width;
                            out_pitch  = height * 2;
                        }
                    }
                    else
                    {
                        if (which_gb == 0)
                        {
                            rotate_framebuffer_180(
                                buf,
                                rotate_tmp,
                                width,
                                height,
                                pitch,
                                2
                            );

                            src_buf = rotate_tmp;
                            // width/height/pitch bleiben gleich
                        }
                    }
                }

                if (_screen_vertical)
                {

                    memcpy(
                        joined_buf + switched_gb * out_pitch * out_height,
                        src_buf,
                        out_pitch * out_height
                    );

                    if (which_gb == 1)
                    {
                        apply_all_gb_effects_and_render(joined_buf, out_width, out_height * 2, depth, out_pitch);
                        return;
                    }
                }
                else
                {
                    //const int final_pitch = out_pitch*2;

                    for (int row = 0; row < out_height; ++row)
                        memcpy(joined_buf + out_pitch * (2 * row + switched_gb), src_buf + out_pitch * row, out_pitch);

                    if (which_gb == 1)
                    {
                        //experimental GBC LCD interlacing effect
                        apply_all_gb_effects_and_render(joined_buf, out_width*2, out_height, depth, out_pitch*2);
                        return;
                    }
                }

            }
            else
            {
                // are we currently on the gb that we want to draw?
                // (this ignores the "switch player screens" setting)
                if (_show_player_screen == which_gb)
                    memcpy(joined_buf, buf, size_single_screen);

                if (which_gb == (emulated_gbs - 1)) {

                    apply_all_gb_effects_and_render(joined_buf, width, height, depth, pitch);
                    return;
                }
            }

            break;
        }
        case 3:
        {

            if (_show_player_screen == emulated_gbs) {
                if (_screen_4p_split)
                {
                    if (which_gb < 2) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf4 + pitch * (2 * row + switched_gb), buf + pitch * row, pitch);
                    }
                    else if (which_gb < 4) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf + pitch * (2 * row + switched_gb % 2), buf + pitch * row, pitch);
                    }
                    if (which_gb == 2) {
                        memcpy(joined_buf4 + sizeof(joined_buf), joined_buf, sizeof(joined_buf));
                        //experimental GBC LCD interlacing effect
                        if (is_gbc_rom && gbc_lcd_interlacing_enabled)
                        {
                            add_gbc_interlacing_effect(joined_buf4, width* 2, height* 2, pitch* 2);
                        }
                        video_cb(joined_buf4, width * 2, height * 2, pitch * 2);
                    }
                }
                else if (_screen_vertical)
                {
                    memcpy(joined_buf3 + switched_gb * size_single_screen, buf, size_single_screen);
                    if (which_gb == 2) {



                        //experimental GBC LCD interlacing effect
                        if (is_gbc_rom && gbc_lcd_interlacing_enabled)
                        {
                            add_gbc_interlacing_effect(joined_buf3, width, height * 3, pitch);
                        }


                        video_cb(joined_buf3, width, height * 3, pitch);
                    }
                       
                }
                else
                {
                    for (int row = 0; row < height; ++row)
                        memcpy(joined_buf3 + pitch * (3 * row + switched_gb), buf + pitch * row, pitch);
                    if (which_gb == 2) {
                        //experimental GBC LCD interlacing effect
                        if (is_gbc_rom && gbc_lcd_interlacing_enabled)
                        {
                            add_gbc_interlacing_effect(joined_buf3, width*3, height, pitch * 3);
                        }
                        video_cb(joined_buf3, width * 3, height, pitch * 3);
                    }
                       
                }
            }
            else
            {
                // are we currently on the gb that we want to draw?
                // (this ignores the "switch player screens" setting)
                if (_show_player_screen == which_gb)
                    memcpy(joined_buf, buf, size_single_screen);

                if (which_gb == (emulated_gbs - 1)) {

                    apply_all_gb_effects_and_render(joined_buf, width, height, depth, pitch);
                    return;
                }
                   
            }


            break;
        }
        case 4:
        {

            if (_show_player_screen == emulated_gbs) {

                if (_screen_4p_split)
                {
                    if (which_gb < 2) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf4 + pitch * (2 * row + switched_gb), buf + pitch * row, pitch);
                    }
                    else if (which_gb < 4) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf + pitch * (2 * row + switched_gb % 2), buf + pitch * row, pitch);
                    }
                    if (which_gb == 3) {
                        memcpy(joined_buf4 + sizeof(joined_buf), joined_buf, sizeof(joined_buf));

                        if (!(is_gbc_rom || useGbcLCDforDmG))
                        {
                            int scale_factor = 1;
                            switch (gb_dotMarix_upscale_factor)
                            {
                            case 8:
                                scale_factor = 4;
                                break;
                            case 9:
                                scale_factor = 4;
                                break;
                            default:
                                //don't apply dotmatrix upscaler
                                int new_pitch = width * 2 * ((depth + 7) / 8);
                                video_cb(joined_buf4, width * 2 , height * 2, new_pitch);
                                return;
                            }

                            uint16_t gridcolor = v_gb[which_gb]->get_paletteManager()->GetCurrent().colors[1].toRGB565();
                            const uint16_t* buffer = DmgDotMatrixUpscale(reinterpret_cast<const word*>(joined_buf4),width*2, height*2, scale_factor,gridcolor );
                            int new_pitch = width * 2 * scale_factor * ((depth + 7) / 8);
                            video_cb(buffer, width * 2 * scale_factor, height * 2 * scale_factor, new_pitch);
                            return;
                        }




                        //GBC Interlacing Effect
                        if ((is_gbc_rom || useGbcLCDforDmG) && gbc_lcd_interlacing_enabled)
                        {
                            pitch = width * 2 * ((depth + 7) / 8);
                            add_gbc_interlacing_effect(joined_buf4, width * 2, height* 2, pitch);
                        }

                        //Render GBC
                        if (gbc_rgbSubpixel_upscale_factor == 1 || !(is_gbc_rom || useGbcLCDforDmG)) {
                            pitch = width * 2 * ((depth + 7) / 8);
                            video_cb(joined_buf4, width * 2, height * 2, pitch);
                            return;
                        }


                        const uint16_t* buffer = reinterpret_cast<const word*>(joined_buf4);

                        int scale_factor = 1;
                        if (is_gbc_rom || useGbcLCDforDmG)
                        {
                            switch (gbc_rgbSubpixel_upscale_factor)
                            {
                            case 3:
                            case 6:
                            case 9:
                                scale_factor = 3;
                                buffer = toSubpixel3x3RGB565(buffer, width * 2, height*2);
                                break;

                            default:
                                // Ensure all cases are handled, even if no specific action is required
                                break;
                            }
                        }

                        pitch = width * 3 * 2 * ((depth + 7) / 8);

                        video_cb(buffer, width * 2 * scale_factor, height * 2 * scale_factor, pitch);
                    }
                }

                else if (_screen_vertical)
                {
                    memcpy(joined_buf4 + switched_gb * size_single_screen, buf, size_single_screen);
                    if (which_gb == emulated_gbs - 1) {
                        if (is_gbc_rom && gbc_lcd_interlacing_enabled)
                        {
                            add_gbc_interlacing_effect(joined_buf4, width, height * emulated_gbs, pitch);
                        }
                        video_cb(joined_buf4, width, height * emulated_gbs, pitch);
                    }
                       
                }
                else
                {
                    for (int row = 0; row < height; ++row)
                        memcpy(joined_buf4 + pitch * (emulated_gbs * row + switched_gb), buf + pitch * row, pitch);

                    if (which_gb == emulated_gbs - 1)
                        {
                        if (is_gbc_rom && gbc_lcd_interlacing_enabled)
                        {
                            add_gbc_interlacing_effect(joined_buf4, width* emulated_gbs, height, pitch* emulated_gbs);
                        }
                        video_cb(joined_buf4, width* emulated_gbs, height, pitch* emulated_gbs);
                    }
                       
                }
            }
            else
            {
                // are we currently on the gb that we want to draw?
                // (this ignores the "switch player screens" setting)
                if (_show_player_screen == which_gb)
                    memcpy(joined_buf, buf, size_single_screen);

                if (which_gb == (emulated_gbs - 1)) {

                    apply_all_gb_effects_and_render(joined_buf, width, height, depth, pitch);
                    return;
                }
            }

            break;
        }
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        {

            if (_show_player_screen == emulated_gbs)
            {
                if (_screen_4p_split)
                {
                    if (which_gb < 3) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf9 + pitch * (3 * row + switched_gb), buf + pitch * row, pitch);
                    }
                    else if (which_gb < 6) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf3 + pitch * (3 * row + (switched_gb % 3)), buf + pitch * row, pitch);
                        if (which_gb == 5 || which_gb == (emulated_gbs - 1)) {
                            memcpy(joined_buf9 + (sizeof(joined_buf3)), joined_buf3, sizeof(joined_buf3));
                            memset(joined_buf3, 0, sizeof(joined_buf3));
                        }

                    }
                    else if (which_gb < 9) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf3 + pitch * (3 * row + (switched_gb % 3)), buf + pitch * row, pitch);
                        if (which_gb == (emulated_gbs - 1)) {
                            memcpy(joined_buf9 + (sizeof(joined_buf3) * 2), joined_buf3, sizeof(joined_buf3));

                        }
                    }

                    if (which_gb == (emulated_gbs - 1)) {
                        //memcpy(joined_buf16 + sizeof(joined_buf8), joined_buf8, sizeof(joined_buf8));
                        video_cb(joined_buf9, width * 3, height * 3, pitch * 3);
                    }
                }

                else if (_screen_vertical)
                {
                    memcpy(joined_buf16 + switched_gb * size_single_screen, buf, size_single_screen);
                    if (which_gb == emulated_gbs - 1)
                        video_cb(joined_buf16, width, height * emulated_gbs, pitch);
                }
                else
                {
                    for (int row = 0; row < height; ++row)
                        memcpy(joined_buf16 + pitch * (emulated_gbs * row + switched_gb), buf + pitch * row, pitch);
                    if (which_gb == emulated_gbs - 1)
                        video_cb(joined_buf16, width * emulated_gbs, height, pitch * emulated_gbs);
                }
            }
            else
            {
                // are we currently on the gb that we want to draw?
                // (this ignores the "switch player screens" setting)
                if (_show_player_screen == which_gb)
                    memcpy(joined_buf, buf, size_single_screen);

                if (which_gb == (emulated_gbs - 1)) {

                    apply_all_gb_effects_and_render(joined_buf, width, height, depth, pitch);
                    return;
                }
            }

            break;
        }
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        {

            if (_show_player_screen == emulated_gbs) {


                if (_screen_4p_split)
                {
                    if (which_gb < 4) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf16 + pitch * (4 * row + switched_gb), buf + pitch * row, pitch);
                    }
                    else if (which_gb < 8) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf4 + pitch * (4 * row + (switched_gb % 4)), buf + pitch * row, pitch);
                        if (which_gb == 7) {
                            memcpy(joined_buf16 + (sizeof(joined_buf4)), joined_buf4, sizeof(joined_buf4));
                            memset(joined_buf4, 0, sizeof(joined_buf4));
                        }

                    }
                    else if (which_gb < 12) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf4 + pitch * (4 * row + (switched_gb % 4)), buf + pitch * row, pitch);
                        if (which_gb == 11 || which_gb == (emulated_gbs - 1)) {
                            memcpy(joined_buf16 + (sizeof(joined_buf4) * 2), joined_buf4, sizeof(joined_buf4));
                            memset(joined_buf4, 0, sizeof(joined_buf4));
                        }
                        /*
                        if (which_gb == (emulated_gbs - 1)) {
                            //memcpy(joined_buf16 + sizeof(joined_buf8), joined_buf8, sizeof(joined_buf8));
                            video_cb(joined_buf16, width * 4, height * 4, pitch * 4);
                        }*/

                    }
                    else if (which_gb < 16) {
                        for (int row = 0; row < height; ++row)
                            memcpy(joined_buf4 + pitch * (4 * row + (switched_gb % 4)), buf + pitch * row, pitch);
                        if (which_gb == (emulated_gbs - 1))
                            memcpy(joined_buf16 + (sizeof(joined_buf4) * 3), joined_buf4, sizeof(joined_buf4));
                    }
                    if (which_gb == (emulated_gbs - 1)) {
                        //memcpy(joined_buf16 + sizeof(joined_buf8), joined_buf8, sizeof(joined_buf8));
                        video_cb(joined_buf16, width * 4, height * 4, pitch * 4);
                    }
                }

                else if (_screen_vertical)
                {
                    memcpy(joined_buf16 + switched_gb * size_single_screen, buf, size_single_screen);
                    if (which_gb == emulated_gbs - 1)
                        video_cb(joined_buf16, width, height * emulated_gbs, pitch);
                }
                else
                {
                    for (int row = 0; row < height; ++row)
                        memcpy(joined_buf16 + pitch * (emulated_gbs * row + switched_gb), buf + pitch * row, pitch);
                    if (which_gb == emulated_gbs - 1)
                        video_cb(joined_buf16, width * emulated_gbs, height, pitch * emulated_gbs);
                }
            }
            else
            {
                // are we currently on the gb that we want to draw?
                // (this ignores the "switch player screens" setting)
                if (_show_player_screen == which_gb)
                    memcpy(joined_buf, buf, size_single_screen);

                if (which_gb == (emulated_gbs - 1)) {

                    apply_all_gb_effects_and_render(joined_buf, width, height, depth, pitch);
                    return;
                }
            }


            break;
        }
        }
    }
    else 
    {
        switch (_number_of_local_screens) {
        case 2:
        {
          
            if (which_gb == _show_player_screen || which_gb == _show_player_screen+1)
            {
                if (_screen_vertical)
                {
                    memcpy(joined_buf + switched_gb * size_single_screen, buf, size_single_screen);
                    if (which_gb == _show_player_screen + 1)
                        video_cb(joined_buf, width, height * 2, pitch);
                }
                else
                {
                    for (int row = 0; row < height; ++row)
                        memcpy(joined_buf + pitch * (2 * row + switched_gb), buf + pitch * row, pitch);
                    if (which_gb == _show_player_screen + 1)
                        video_cb(joined_buf, width * 2, height, pitch * 2);
                }

            }
          
            break;
        }
        }
    }
}

byte dmy_renderer::get_time(int type)
{
   if (use_system_clock)
   {
      time_t rtc_now = time(NULL);
      rtc_now += rtc_offset_seconds;

      struct tm tm_local;
      // libretro-common rtime_localtime konvertiert bereits in die lokale Zeitzone des Host-Systems
      rtime_localtime(&rtc_now, &tm_local);

      switch(type)
      {
         case 8:  // Sekunde (0-59)
            return (byte)tm_local.tm_sec;
         case 9:  // Minute (0-59)
            return (byte)tm_local.tm_min;
         case 10: // Stunde (0-23) -> Jetzt korrekt in Lokalzeit
            return (byte)tm_local.tm_hour;
         case 11: // Tag (Low Byte) -> Nutzen von tm_wday (0=So, 1=Mo, ..., 6=Sa)
            return (byte)(tm_local.tm_wday & 0xff);
         case 12: // Tag (High Byte)
            return (byte)((tm_local.tm_wday >> 8) & 1);
      }
      return 0;
   }

   if (fixed_time < (dword)cur_time) {
       return 0;
   }
   dword now = fixed_time - cur_time;

   switch(type)
   {
      case 8:  return (byte)(now % 60);
      case 9:  return (byte)((now / 60) % 60);
      case 10: return (byte)((now / (60 * 60)) % 24);
      case 11: return (byte)((now / (24 * 60 * 60)) & 0xff);
      case 12: return (byte)((now / (256 * 24 * 60 * 60)) & 1);
   }
   return 0;
}

void dmy_renderer::set_time(int type, byte dat)
{
   if (use_system_clock)
   {
      time_t rtc_now = time(NULL) + rtc_offset_seconds;
      struct tm tm_local;
      rtime_localtime(&rtc_now, &tm_local);

      switch(type)
      {
         case 8:  tm_local.tm_sec  = dat % 60; break;
         case 9:  tm_local.tm_min  = dat % 60; break;
         case 10: tm_local.tm_hour = dat % 24; break;
         case 11:
            // Das Spiel versucht den Wochentag zu setzen.
            // Wir biegen das auf tm_wday um.
            tm_local.tm_wday = dat % 7;
            break;
         case 12:
            // High-Byte wird bei Wochentagen (0-6) im GameBoy nicht wirklich benötigt,
            // aber wir fangen es der Vollständigkeit halber ab.
            break;
         default:
            return;
      }

      // mktime konvertiert lokale Zeit zurück in UTC-Sekunden
      time_t target_time = mktime(&tm_local);

      rtc_offset_seconds = (int32_t)(target_time - time(NULL));
      return;
   }

   dword now = fixed_time;
   dword adj = now - cur_time;

   switch(type)
   {
      case 8:  adj = (adj / 60) * 60 + (dat % 60); break;
      case 9:  adj = (adj / (60 * 60)) * 60 * 60 + (dat % 60) * 60 + (adj % 60); break;
      case 10: adj = (adj / (24 * 60 * 60)) * 24 * 60 * 60 + (dat % 24) * 60 * 60 + (adj % (60 * 60)); break;
      case 11: adj = (adj / (256 * 24 * 60 * 60)) * 256 * 24 * 60 * 60 + (dat * 24 * 60 * 60) + (adj % (24 * 60 * 60)); break;
      case 12: adj = (dat & 1) * 256 * 24 * 60 * 60 + (adj % (256 * 24 * 60 * 60)); break;
   }
   cur_time = now - adj;
}