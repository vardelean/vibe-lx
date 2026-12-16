/*@block
 * kind      hornpeak
 * title     Horn Response
 * short     PK
 * category  Tone
 * legacy    no
 * summary   The horn's own band-pass character: a peaking filter at 2 kHz, +10 dB.
 *
 * in        in audio
 * out       out audio
 *
 * param     freq "Frequency" FREQ Hz 500 6000 2000 hidden set_freq
 * param     gain "Gain" GAIN dB 0 18 10 hidden set_gain
 *
 * type      HornPeak
 * state     48
 */
#ifndef RESONA_BLOCK_HORNPEAK_H
#define RESONA_BLOCK_HORNPEAK_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

/* Peaking EQ, Q = 1 (transposed direct form II). */
struct HornPeak {
    float z1, z2;
    float b0, b1, b2, a1, a2;
    float freq, gain;

    void coefficients()
    {
        const float a = resona_exp2f(gain * 0.0830482f);          /* 10^(gain / 40) */
        const float w = 2.0f * RESONA_PI * freq / kRate;
        const float alpha = 0.5f * resona_sinf(w);                /* sin(w) / (2 Q), Q = 1 */
        const float c = resona_cosf(w);
        const float a0 = 1.0f + alpha / a;
        const float inv = 1.0f / a0;
        b0 = (1.0f + alpha * a) * inv;
        b1 = -2.0f * c * inv;
        b2 = (1.0f - alpha * a) * inv;
        a1 = b1;
        a2 = (1.0f - alpha / a) * inv;
    }
    void init() { z1 = z2 = 0.0f; freq = 2000.0f; gain = 10.0f; coefficients(); }
    void reset() { z1 = z2 = 0.0f; }
    void set_freq(float hz) { freq = clampf(hz, 500.0f, 6000.0f); coefficients(); }
    void set_gain(float db) { gain = clampf(db, 0.0f, 18.0f); coefficients(); }
    float process(float x)
    {
        const float y = b0 * x + z1;
        z1 = flush(b1 * x - a1 * y + z2);
        z2 = flush(b2 * x - a2 * y);
        return y;
    }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_HORNPEAK_H */
