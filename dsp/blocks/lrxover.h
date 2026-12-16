/*@block
 * kind      lrxover
 * title     Crossover
 * short     XOV
 * category  Tone
 * legacy    no
 * summary   A second-order Linkwitz-Riley crossover. Splits a signal into a low and a high
 *           band that sum flat when one of them is inverted.
 *
 * in        in audio
 * out       low audio
 * out       high audio
 *
 * param     freq "Frequency" FREQ Hz 100 2000 800 expose set_freq
 *
 * type      LrXover
 * state     48
 */
#ifndef RESONA_BLOCK_LRXOVER_H
#define RESONA_BLOCK_LRXOVER_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

/* LR2 = Butterworth with Q = 0.5. With K = tan(pi fc / fs) and d = (1 + K)^2:
 * low  b = K^2 (1, 2, 1) / d,   high b = (1, -2, 1) / d,   a1 = 2 (K^2 - 1) / d,
 * a2 = (1 - K)^2 / d. Transposed direct form II. */
struct LrXover {
    float lz1, lz2, hz1, hz2;
    float lb0, hb0, a1, a2;

    void set_freq(float hz)
    {
        const float k = tan_hz(clampf(hz, 20.0f, 12000.0f));
        const float d = (1.0f + k) * (1.0f + k);
        lb0 = k * k / d;
        hb0 = 1.0f / d;
        a1 = 2.0f * (k * k - 1.0f) / d;
        a2 = (1.0f - k) * (1.0f - k) / d;
    }
    void init() { lz1 = lz2 = hz1 = hz2 = 0.0f; set_freq(800.0f); }
    void reset() { lz1 = lz2 = hz1 = hz2 = 0.0f; }

    /* Returns the low band; `high` receives the high band. */
    float process(float x, float &high)
    {
        const float lo = lb0 * x + lz1;
        lz1 = flush(2.0f * lb0 * x - a1 * lo + lz2);
        lz2 = flush(lb0 * x - a2 * lo);
        const float hi = hb0 * x + hz1;
        hz1 = flush(-2.0f * hb0 * x - a1 * hi + hz2);
        hz2 = flush(hb0 * x - a2 * hi);
        high = hi;
        return lo;
    }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_LRXOVER_H */
