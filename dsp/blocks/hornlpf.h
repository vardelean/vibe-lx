/*@block
 * kind      hornlpf
 * title     Horn Tone
 * short     LPF
 * category  Tone
 * legacy    no
 * summary   A second-order Butterworth low-pass whose cutoff follows the off-axis angle
 *           between the horn and one microphone (App Note Fig. 5): bright when the horn
 *           points at the microphone, muffled when it points away. The angle is a
 *           sawtooth, so the cutoff moves as a triangle, in octaves.
 *
 * in        in audio
 * in        mod cv label "angle"
 * out       out audio
 *
 * param     depth "Depth" LPF oct 0 3 1.5 expose set_depth
 * param     center "Centre" FC Hz 500 8000 2000 hidden set_center
 * param     side "Microphone" MIC - 0 1 0 hidden set_side choices "Left" "Right"
 *
 * type      HornLpf
 * state     64
 */
#ifndef RESONA_BLOCK_HORNLPF_H
#define RESONA_BLOCK_HORNLPF_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

/* The angle between the horn and a microphone (Fig. 5). Angles are cvs: theta / pi, in
 * [-1, 1). The left microphone is at -135 degrees, the right one at -45 degrees. */
struct HornLpf {
    static float off_axis(float theta_cv, uint32_t side)
    {
        float c = (side == 0u ? -0.75f : -0.25f) - theta_cv;
        if (c >= 1.0f) c -= 2.0f;
        if (c < -1.0f) c += 2.0f;
        return c;   /* 0 when the horn points at the microphone, -1 or +1 when it points away */
    }

    float z1, z2;
    float b0, b1, a1, a2;
    float depth, center;
    uint32_t side, tick;

    void coefficients(float fc)
    {
        const float k = tan_hz(clampf(fc, 40.0f, 12000.0f));
        const float k2 = k * k;
        const float norm = 1.0f / (1.0f + 1.41421356f * k + k2);
        b0 = k2 * norm;
        b1 = 2.0f * b0;
        a1 = 2.0f * (k2 - 1.0f) * norm;
        a2 = (1.0f - 1.41421356f * k + k2) * norm;
    }
    void init() { z1 = z2 = 0.0f; depth = 1.5f; center = 2000.0f; side = 0u; tick = 0u; coefficients(center); }
    void reset() { z1 = z2 = 0.0f; tick = 0u; }
    void set_depth(float oct) { depth = clampf(oct, 0.0f, 3.0f); }
    void set_center(float hz) { center = clampf(hz, 500.0f, 8000.0f); }
    void set_side(float s) { side = s < 0.5f ? 0u : 1u; }

    float process_cv(float x, float mod)
    {
        if ((tick++ & (kControlEvery - 1u)) == 0u) {
            const float tone = 1.0f - 2.0f * absf(off_axis(mod, side));   /* +1 on axis, -1 away */
            coefficients(center * resona_exp2f(depth * tone));
        }
        const float y = b0 * x + z1;
        z1 = flush(b1 * x - a1 * y + z2);
        z2 = flush(b0 * x - a2 * y);
        return y;
    }
    float process(float x) { return process_cv(x, 0.0f); }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_HORNLPF_H */
