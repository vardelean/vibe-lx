/*@block
 * kind      speedenv
 * title     Speed Envelope
 * short     ENV
 * category  Dynamics
 * legacy    no
 * summary   Follows how loud the playing is and outputs it as a control (0 to 1) that sets
 *           the rotor speed: loud playing gives 1 (the rotors go to their Max speeds), quiet
 *           playing gives 0 (they fall back to their lowest speeds). Sensitivity sets how
 *           loud you have to play to reach 1. Slope shapes the response, as a value from 0
 *           to 127 (so MIDI can set it) in seven zones of 18: 0-17 Off (always 0), 18-35 Lin,
 *           36-53 Log, 54-71 Exp, 72-89 Inv Lin, 90-107 Inv Log, 108-127 Inv Exp. Log rises
 *           fast then flattens, Exp is its mirror image, and the Inv curves are flipped
 *           (loud playing slows the rotors). Attack and Release set how fast the envelope
 *           rises and falls.
 *
 * in        in audio
 * out       out cv
 *
 * param     sens "Sensitivity" SENS % 0 100 50 expose set_sensitivity
 * param     slope "Env Slope" SLP - 0 127 18 expose set_slope
 * param     attack "Attack" ATK ms 0.5 200 10 hidden set_attack
 * param     release "Release" REL ms 10 2000 300 hidden set_release
 *
 * type      SpeedEnv
 * state     32
 */
#ifndef RESONA_BLOCK_SPEEDENV_H
#define RESONA_BLOCK_SPEEDENV_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

struct SpeedEnv {
    float level, att, rel, gain;
    uint32_t zone;   /* 0 Off, 1 Lin, 2 Log, 3 Exp, 4 Inv Lin, 5 Inv Log, 6 Inv Exp */

    static float coef(float ms) { return resona_exp2f(-1.442695f / (clampf(ms, 0.1f, 5000.0f) * 0.001f * kRate)); }
    void init() { level = 0.0f; att = coef(10.0f); rel = coef(300.0f); zone = 1u; set_sensitivity(50.0f); }
    void reset() { level = 0.0f; }
    /* 0 % is -24 dB of gain, 100 % is +36 dB: the envelope hits 1 when the level reaches
     * 1 / gain (50 % is +6 dB, so a signal at half scale tops it out). */
    void set_sensitivity(float percent) { gain = resona_db_to_lin(-24.0f + 0.6f * clampf(percent, 0.0f, 100.0f)); }
    /* Half a unit of slack, so a value that arrives as 71.99999 (a host converting a step
     * index or a normalized value) still lands in its own zone. */
    void set_slope(float v) { zone = (uint32_t)((clampf(v, 0.0f, 127.0f) + 0.5f) * (1.0f / 18.0f)); if (zone > 6u) zone = 6u; }
    void set_attack(float ms) { att = coef(ms); }
    void set_release(float ms) { rel = coef(ms); }

    /* Log: log2(1 + 15 e) / 4. Exp is its inverse, (2^(4 e) - 1) / 15. Both map 0 to 0 and 1 to 1. */
    static float log_curve(float e) { return clampf(resona_log2f(1.0f + 15.0f * e) * 0.25f, 0.0f, 1.0f); }
    static float exp_curve(float e) { return clampf((resona_exp2f(4.0f * e) - 1.0f) * (1.0f / 15.0f), 0.0f, 1.0f); }

    float process(float x)
    {
        const float a = absf(x);
        const float c = a > level ? att : rel;
        level = flush(c * level + (1.0f - c) * a);
        const float e = clampf(level * gain, 0.0f, 1.0f);
        switch (zone) {
        case 1u: return e;
        case 2u: return log_curve(e);
        case 3u: return exp_curve(e);
        case 4u: return 1.0f - e;
        case 5u: return 1.0f - log_curve(e);
        case 6u: return 1.0f - exp_curve(e);
        default: return 0.0f;
        }
    }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_SPEEDENV_H */
