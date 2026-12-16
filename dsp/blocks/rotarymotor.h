/*@block
 * kind      rotarymotor
 * title     Rotor Motor
 * short     MOT
 * category  Source
 * legacy    no
 * summary   The motor control of the rotors. Both turn at the same speed, between Speed Min
 *           and Speed Max (0.5 to 9 Hz). The env input (0 to 1) picks the speed between
 *           Min and Max. The envelope's own attack and release make the rotors speed up
 *           and slow down gradually. The output is the rotation angle (angle / pi, a
 *           sawtooth from -1 to 1), used by both the horn and the bass drum; the horn's
 *           delay line keeps the two from sounding in step.
 *
 * in        env cv
 * out       angle cv
 *
 * param     min "Speed Min" MIN Hz 0.5 9 0.5 expose set_min
 * param     max "Speed Max" MAX Hz 0.5 9 9 expose set_max
 *
 * type      RotaryMotor
 * state     24
 */
#ifndef RESONA_BLOCK_ROTARYMOTOR_H
#define RESONA_BLOCK_ROTARYMOTOR_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

struct RotaryMotor {
    float lo, hi;   /* Speed Min and Max, Hz */
    float phase;    /* turns, [0, 1) */

    void init() { lo = 0.5f; hi = 9.0f; reset(); }
    void reset() { phase = 0.0f; }
    void set_min(float hz) { lo = clampf(hz, 0.5f, 9.0f); }
    void set_max(float hz) { hi = clampf(hz, 0.5f, 9.0f); }

    float process(float env)
    {
        const float speed = lo + clampf(env, 0.0f, 1.0f) * (hi - lo);
        phase += speed * (1.0f / kRate);
        if (phase >= 1.0f) phase -= 1.0f;
        const float c = 2.0f * phase;
        return c >= 1.0f ? c - 2.0f : c;
    }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_ROTARYMOTOR_H */
