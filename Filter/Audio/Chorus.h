#pragma once

// Chorus-Delay-Puffer (ca. 2000 Samples reichen völlig für kurze Modulationen)
#define CHORUS_BUFFER_SIZE 2048
static int16_t chorus_buffer_l[CHORUS_BUFFER_SIZE];
static int16_t chorus_buffer_r[CHORUS_BUFFER_SIZE];
static int     chorus_index = 0;
static float   chorus_lfo_phase = 0.0f;

static inline void gb_apply_chorus(int16_t& l, int16_t& r, float strength)
{
    if (strength <= 0.0f) return;

    // In Gleitkommazahl umwandeln [-1.0, 1.0]
    float fl = (float)l / 32768.0f;
    float fr = (float)r / 32768.0f;

    // Aktuelles Sample in den Puffer schreiben
    chorus_buffer_l[chorus_index] = l;
    chorus_buffer_r[chorus_index] = r;

    // LFO für die Modulation weiterdrehen (sanfte Sinus-Bewegung)
    chorus_lfo_phase += 0.05f;
    if (chorus_lfo_phase > 6.2831853f) chorus_lfo_phase -= 6.2831853f;

    // Modulations-Versatz berechnen (variiert zwischen 150 und 450 Samples Verzögerung)
    float lfo_val = sinf(chorus_lfo_phase);
    int delay_offset = (int)(300.0f + lfo_val * 150.0f);

    // Leseposition im Ringpuffer berechnen
    int read_idx = (chorus_index - delay_offset + CHORUS_BUFFER_SIZE) % CHORUS_BUFFER_SIZE;

    // Verzögertes Signal auslesen und normalisieren
    float delayed_l = (float)chorus_buffer_l[read_idx] / 32768.0f;
    float delayed_r = (float)chorus_buffer_r[read_idx] / 32768.0f;

    chorus_index = (chorus_index + 1) % CHORUS_BUFFER_SIZE;

    // Kreuzweise beimischen (linkes Signal bekommt etwas modifiziertes rechtes und umgekehrt)
    // Das erzeugt die enorme Stereo-Weite
    float wet_l = fl + delayed_r * 0.5f * strength;
    float wet_r = fr + delayed_l * 0.5f * strength;

    // Trocken/Nass-Mix basierend auf der Stärke
    float final_l = fl * (1.0f - (strength * 0.4f)) + wet_l * (strength * 0.4f);
    float final_r = fr * (1.0f - (strength * 0.4f)) + wet_r * (strength * 0.4f);

    // Begrenzung (Clamping)
    final_l = fmaxf(-1.0f, fminf(1.0f, final_l));
    final_r = fmaxf(-1.0f, fminf(1.0f, final_r));

    // Zurück nach int16_t konvertieren
    l = (int16_t)(final_l * 32767.0f);
    r = (int16_t)(final_r * 32767.0f);
}