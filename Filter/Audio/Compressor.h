#pragma once

static float compressor_envelope = 0.0f;

static inline void gb_apply_compressor(int16_t& l, int16_t& r, float strength)
{
    if (strength <= 0.0f) return;

    // 16-Bit Integer in Gleitkommazahl [-1.0, 1.0] umwandeln
    float fl = (float)l / 32768.0f;
    float fr = (float)r / 32768.0f;

    // Stereo-Detektor: Maximaler Peak beider Kanäle (Link/Rechts verlinkt)
    float peak = fmaxf(fabsf(fl), fabsf(fr));

    // Einfacher Envelope-Follower (Attack & Release)
    if (peak > compressor_envelope) {
        compressor_envelope += (peak - compressor_envelope) * 0.2f;  // Schneller Attack
    } else {
        compressor_envelope += (peak - compressor_envelope) * 0.05f; // Langsamer Release
    }

    // Schwellenwert (Threshold) und Kompressions-Verhältnis (Ratio) basierend auf Stärke
    float threshold = 0.5f - (strength * 0.2f); // Schwellenwert sinkt bei höherer Stärke
    float ratio = 1.0f + (strength * 3.0f);     // Ratio von 1.3:1 bis 4.0:1

    float gain = 1.0f;
    if (compressor_envelope > threshold) {
        float excess = compressor_envelope - threshold;
        float compressed_excess = excess / ratio;
        float target_level = threshold + compressed_excess;
        gain = target_level / compressor_envelope;
    }

    // Makeup-Gain (hebt das Signal nach der Kompression leicht an)
    float makeup = 1.0f + (strength * 0.25f);

    // Gain auf beide Kanäle gleichermaßen anwenden (erhält die Stereo-Bühne!)
    float final_l = fl * gain * makeup;
    float final_r = fr * gain * makeup;

    // Begrenzung (Clamping) auf den gültigen Bereich
    final_l = fmaxf(-1.0f, fminf(1.0f, final_l));
    final_r = fmaxf(-1.0f, fminf(1.0f, final_r));

    // Zurück nach int16_t konvertieren
    l = (int16_t)(final_l * 32767.0f);
    r = (int16_t)(final_r * 32767.0f);
}