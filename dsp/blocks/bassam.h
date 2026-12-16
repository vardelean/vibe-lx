/*@block
 * kind      bassam
 * title     Bass AM
 * short     BAM
 * category  Modulation
 * legacy    no
 * summary   The rotating bass baffle: loudness follows a sine in decibels,
 *           gain in dB = depth * sin(angle).
 *
 * in        in audio
 * in        mod cv label "angle"
 * out       out audio
 *
 * param     depth "Depth" AM dB 0 24 7 expose set_depth
 *
 * type      BassAm
 * state     4
 */
#ifndef RESONA_BLOCK_BASSAM_H
#define RESONA_BLOCK_BASSAM_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

struct BassAm {
    float depth;
    float gain, step;
    uint32_t tick, primed;

    void init() { depth = 7.0f; reset(); }
    void reset() { gain = 1.0f; step = 0.0f; tick = 0u; primed = 0u; }
    void set_depth(float db) { depth = clampf(db, 0.0f, 24.0f); }
    /* The gain is worked out every kControlEvery samples and ramped in between. */
    float process_cv(float x, float mod)
    {
        if ((tick++ & (kControlEvery - 1u)) == 0u) {
            const float target = resona_db_to_lin(depth * resona_sinf(mod * RESONA_PI));
            if (!primed) { gain = target; primed = 1u; }
            step = (target - gain) * (1.0f / (float)kControlEvery);
        }
        gain += step;
        return x * gain;
    }
    float process(float x) { return process_cv(x, 0.0f); }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_BASSAM_H */
