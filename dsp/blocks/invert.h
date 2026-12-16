/*@block
 * kind      invert
 * title     Invert
 * short     INV
 * category  Level
 * legacy    no
 * summary   Flips the polarity of a signal.
 *
 * in        in audio
 * out       out audio
 *
 * type      Invert
 * state     4
 */
#ifndef RESONA_BLOCK_INVERT_H
#define RESONA_BLOCK_INVERT_H

#include "resona/blocks/common.h"

namespace resona {
namespace blocks {

struct Invert {
    void init() {}
    void reset() {}
    float process(float x) const { return -x; }
};

}  // namespace blocks
}  // namespace resona

#endif /* RESONA_BLOCK_INVERT_H */
