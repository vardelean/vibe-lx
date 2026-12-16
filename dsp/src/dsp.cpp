// dsp.cpp: the algorithm of Vibe LX, built from blocks.
//
// dsp_process() runs the blocks in signal order: each `const float x_out = d.x.process(...)`
// is one block, and its inputs are the values computed above it. Change a call, add your
// own maths between them, or write a new block in blocks/. No malloc, no new, no C library
// math (use <resona/math.h>), and no waiting.
#include "dsp.h"

#include <resona/math.h>

// A linked knob (0 to 100 %) inside one block value's bracket: `lo` at 0 %, `hi` at 100 %.
static inline float link_value(float lo, float hi, float percent)
{
    const float t = percent / 100.0f;
    const float span = hi - lo;
    const float d = span * t;
    return lo + d;
}

void dsp_init(Dsp &d)
{
    d.mixer1.init();
    d.lrxover1.init();
    d.lrxover1.set_freq(800.0f);  // frequency (fixed)
    d.lrxover2.init();
    d.lrxover2.set_freq(200.0f);  // frequency (fixed)
    d.hornam1.init();
    d.hornam1.set_side(0.0f);  // microphone (fixed)
    d.hornlpf1.init();
    d.hornlpf1.set_depth(1.32f);  // depth (fixed)
    d.hornlpf1.set_center(2100.0f);  // centre (fixed)
    d.hornlpf1.set_side(0.0f);  // microphone (fixed)
    d.hornpeak1.init();
    d.hornpeak1.set_freq(1890.0f);  // frequency (fixed)
    d.hornpeak1.set_gain(10.0f);  // gain (fixed)
    d.invert1.init();
    d.bassam1.init();
    d.rotmix1.init();
    d.gain1.init();
    d.hornlag1.init();
    d.hornlag1.set_amount(96.0f);  // amount (fixed)
    d.hornlag1.set_side(0.0f);  // microphone (fixed)
    d.speedenv1.init();
    d.speedenv1.set_attack(6.4f);  // attack (fixed)
    d.speedenv1.set_release(1056.0f);  // release (fixed)
    d.rotarymotor1.init();
}

void dsp_reset(Dsp &d)
{
    d.mixer1.reset();
    d.lrxover1.reset();
    d.lrxover2.reset();
    d.hornam1.reset();
    d.hornlpf1.reset();
    d.hornpeak1.reset();
    d.invert1.reset();
    d.bassam1.reset();
    d.rotmix1.reset();
    d.gain1.reset();
    d.hornlag1.reset();
    d.speedenv1.reset();
    d.rotarymotor1.reset();
}

void dsp_param(Dsp &d, uint32_t index, float value)
{
    switch (index) {
    case P_MIX:
        d.mixer1.set_mix(value);
        break;
    case P_BALANCE:
        d.rotmix1.set_balance(value);
        break;
    case P_INPUT_GAIN:
        d.gain1.set_level(value);
        break;
    case P_SENSITIVITY:
        d.speedenv1.set_sensitivity(value);
        break;
    case P_ENV_SLOPE:
        d.speedenv1.set_slope(value * 18.0f);
        break;
    case P_SPEED_MIN:
        d.rotarymotor1.set_min(value);
        break;
    case P_SPEED_MAX:
        d.rotarymotor1.set_max(value);
        break;
    case P_MOD:
        d.hornam1.set_depth(link_value(0.0f, 24.0f, value));
        d.bassam1.set_depth(link_value(0.0f, 24.0f, value));
        break;
    default:
        (void)d;
        (void)value;
        break;
    }
}

void dsp_process(Dsp &d, const float *in, float *out, uint32_t frames)
{
    for (uint32_t i = 0; i < frames; ++i) {
        const float input_out = in[i];  // Input
        const float gain1_out = d.gain1.process(input_out);  // Gain
        float lrxover1_high = 0.0f; const float lrxover1_low = d.lrxover1.process(gain1_out, lrxover1_high);  // Crossover
        float lrxover2_high = 0.0f; const float lrxover2_low = d.lrxover2.process(lrxover1_low, lrxover2_high);  // Crossover
        const float invert1_out = d.invert1.process(lrxover2_high);  // Invert
        const float speedenv1_out = d.speedenv1.process(gain1_out);  // Speed Envelope
        const float rotarymotor1_angle = d.rotarymotor1.process(speedenv1_out);  // Rotor Motor
        const float bassam1_out = d.bassam1.process_cv(invert1_out, rotarymotor1_angle);  // Bass AM
        const float hornlag1_out = d.hornlag1.process_cv(lrxover1_high, rotarymotor1_angle);  // Horn Delay
        const float hornam1_out = d.hornam1.process_cv(hornlag1_out, rotarymotor1_angle);  // Horn AM
        const float hornlpf1_out = d.hornlpf1.process_cv(hornam1_out, rotarymotor1_angle);  // Horn Tone
        const float hornpeak1_out = d.hornpeak1.process(hornlpf1_out);  // Horn Response
        const float rotmix1_out = d.rotmix1.process(hornpeak1_out, (bassam1_out + lrxover2_low));  // Treble/Bass Mix
        const float mixer1_out = d.mixer1.process(gain1_out, rotmix1_out);  // Mixer
        out[i] = mixer1_out;  // Output
    }
}
