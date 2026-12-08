#pragma once

static inline void gb_apply_bitcrusher(int16_t& l, int16_t& r, float strength)
{
    if (strength <= 0.0f) return;

    // In Gleitkommazahl umwandeln [-1.0, 1.0]
    float fl = (float)l / 32768.0f;
    float fr = (float)r / 32768.0f;

    // Mappe Stärke (0.0 - 1.0) auf effektive Bit-Tiefe (16 bis 4 Bits)
    // 0.0 = 16 Bit (keine Reduktion)
    // 1.0 = 4 Bit (extremes Retro-Knirschen)
    float target_bits = 16.0f - (strength * 12.0f);
    if (target_bits < 2.0f) target_bits = 2.0f;

    float levels = powf(2.0f, target_bits);

    // Quantisierungs-Schritt (Amplituden-Reduktion)
    // Von [-1, 1] auf [0, 1] mappen, runden auf diskrete Stufen, zurück mappen
    fl = floorf((fl * 0.5f + 0.5f) * levels + 0.5f) / levels;
    fl = fl * 2.0f - 1.0f;

    fr = floorf((fr * 0.5f + 0.5f) * levels + 0.5f) / levels;
    fr = fr * 2.0f - 1.0f;

    // Zurück nach int16_t konvertieren
    l = (int16_t)(fl * 32767.0f);
    r = (int16_t)(fr * 32767.0f);
}