/*@block
 * kind      hornam
 * title     Horn AM
 * short     AM
 * category  Modulation
 * legacy    no
 * summary   Loudness changes as the horn swings nearer to or farther from one microphone:
 *           gain in dB = depth * (r - d) / r, with d the horn-to-microphone distance.
 *
 * in        in audio
 * in        mod cv label "angle"
 * out       out audio
 *
 * param     depth "Depth" AM dB 0 24 8 expose set_depth
 * param     side "Microphone" MIC - 0 1 0 hidden set_side choices "Left" "Right"
 *
 * type      HornAm
 * state     8
 */
#ifndef RESONA_BLOCK_HORNAM_H
#define RESONA_BLOCK_HORNAM_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

/* Horn geometry (App Note Fig. 2): radius in feet, angle cv = theta / pi. The gain is worked
 * out every kControlEvery samples and ramped in between, which costs far less than a
 * sine, cosine and square root per sample and also smooths a change of depth. */
struct HornAm {
    static constexpr float kRadius = 0.8f;
    float depth;
    uint32_t side;
    float gain, step;
    uint32_t tick, primed;

    static float distance(float theta_cv, uint32_t side)
    {
        const float t = theta_cv * RESONA_PI;
        const float x = kRadius + (side == 0u ? 1.0f : -1.0f) * kRadius * resona_cosf(t);
        const float y = kRadius + kRadius * resona_sinf(t);
        return resona_sqrtf(x * x + y * y);
    }

    void init() { depth = 8.0f; side = 0u; reset(); }
    void reset() { gain = 1.0f; step = 0.0f; tick = 0u; primed = 0u; }
    void set_depth(float db) { depth = clampf(db, 0.0f, 24.0f); }
    void set_side(float s) { side = s < 0.5f ? 0u : 1u; }
    float process_cv(float x, float mod)
    {
        if ((tick++ & (kControlEvery - 1u)) == 0u) {
            const float target = resona_db_to_lin(depth * (kRadius - distance(mod, side)) / kRadius);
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

#endif /* RESONA_BLOCK_HORNAM_H */
