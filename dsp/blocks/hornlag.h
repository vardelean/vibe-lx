/*@block
 * kind      hornlag
 * title     Horn Delay
 * short     Z-D
 * category  Time
 * legacy    no
 * summary   The sound's travel time from the turning horn to the microphone (z^-D). The
 *           delay follows the horn-to-microphone distance, so the Doppler pitch shift comes
 *           from the motion itself. Amount scales the delay: 100 % is the App Note's
 *           geometry (0.33 to 1.93 ft, 0.3 to 1.7 ms), 0 % is no delay, 300 % is three times
 *           as much.
 *
 * in        in audio
 * in        mod cv label "angle"
 * out       out audio
 *
 * param     amount "Amount" DLY % 0 300 100 expose set_amount
 * param     side "Microphone" MIC - 0 1 0 hidden set_side choices "Left" "Right"
 *
 * type      HornLag
 * state     4*512 + 24
 */
#ifndef RESONA_BLOCK_HORNLAG_H
#define RESONA_BLOCK_HORNLAG_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

/* Horn geometry (App Note Fig. 2): radius in feet, angle cv = theta / pi. The farthest
 * distance is 2.414 r = 1.93 ft, 83 samples; at 300 % that is 247, so 512 is plenty.
 * The delay is worked out every kControlEvery samples and glides in between. */
struct HornLag {
    static constexpr float kRadius = 0.8f;       /* feet */
    static constexpr float kSound = 1125.0f;     /* feet per second */
    float line[512];
    uint32_t write;
    uint32_t side, tick, primed;
    float amount;                                /* 1 = the App Note's geometry */
    float delay, step;                           /* samples, now and per sample */

    static float distance(float theta_cv, uint32_t side)
    {
        const float t = theta_cv * RESONA_PI;
        const float x = kRadius + (side == 0u ? 1.0f : -1.0f) * kRadius * resona_cosf(t);
        const float y = kRadius + kRadius * resona_sinf(t);
        return resona_sqrtf(x * x + y * y);
    }
    void init() { amount = 1.0f; side = 0u; reset(); }
    void reset()
    {
        for (uint32_t i = 0; i < 512u; ++i) line[i] = 0.0f;
        write = 0u; tick = 0u; primed = 0u; delay = 0.0f; step = 0.0f;
    }
    void set_amount(float percent) { amount = clampf(percent, 0.0f, 300.0f) * 0.01f; }
    void set_side(float s) { side = s < 0.5f ? 0u : 1u; }

    float process_cv(float x, float mod)
    {
        if ((tick++ & (kControlEvery - 1u)) == 0u) {
            const float target = distance(mod, side) * (kRate / kSound) * amount;
            if (!primed) { delay = target; primed = 1u; }
            step = (target - delay) * (1.0f / (float)kControlEvery);
        }
        delay += step;
        line[write] = x;
        const float d = clampf(delay, 0.0f, 500.0f);
        const uint32_t n = (uint32_t)d;
        const float frac = d - (float)n;
        const float a = line[(write - n) & 511u];
        const float b = line[(write - n - 1u) & 511u];
        write = (write + 1u) & 511u;
        return a * (1.0f - frac) + b * frac;   /* linear interpolation */
    }
    float process(float x) { return process_cv(x, 0.0f); }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_HORNLAG_H */
