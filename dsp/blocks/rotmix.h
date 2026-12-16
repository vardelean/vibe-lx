/*@block
 * kind      rotmix
 * title     Treble/Bass Mix
 * short     BAL
 * category  Level
 * legacy    no
 * summary   The diagram's output stage: treble volume on the horn signal, bass volume on
 *           the bass signal, summed. The horn is inverted so that it sums flat with the
 *           bass at the 800 Hz crossover. Balance 50 % leaves both at unity; below it turns
 *           the horn down, above it the bass.
 *
 * in        treble audio
 * in        bass audio
 * out       out audio
 *
 * param     balance "Balance" BAL % 0 100 50 expose set_balance
 *
 * type      RotMix
 * state     8
 */
#ifndef RESONA_BLOCK_ROTMIX_H
#define RESONA_BLOCK_ROTMIX_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

struct RotMix {
    float treble, bass;

    void init() { treble = 1.0f; bass = 1.0f; }
    void reset() {}
    void set_balance(float percent)
    {
        const float b = clampf(percent * 0.01f, 0.0f, 1.0f);
        treble = b < 0.5f ? 2.0f * b : 1.0f;
        bass = b > 0.5f ? 2.0f * (1.0f - b) : 1.0f;
    }
    float process(float treble_in, float bass_in) const
    {
        /* 0.6 (-4.4 dB) keeps the wet level close to the dry one: the 2 kHz horn peak and the
         * loudness swing of the horn add about 5 dB on a typical phrase. */
        return 0.6f * (bass * bass_in - treble * treble_in);
    }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_ROTMIX_H */
