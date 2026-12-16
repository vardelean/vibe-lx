// params.h: the parameters of Vibe LX, in one place.
//
// To add one: put a name in the enum and a line in kParams, in the same order. The screen
// grows a knob for it, the host and the Lab app show it as a control, and dsp_param() in
// dsp.cpp is called whenever it changes. A module can have up to 12.
#ifndef PARAMS_H
#define PARAMS_H

#include <stdint.h>

#include <resona/module.h>

// One name per parameter, in the order of kParams. Keep P_COUNT last.
enum Param : uint32_t {
    P_INPUT_GAIN,
    P_MOD,
    P_SPEED_MIN,
    P_SPEED_MAX,
    P_ENV_SLOPE,
    P_SENSITIVITY,
    P_BALANCE,
    P_MIX,
    P_COUNT,
};

// name (12 characters at most), minimum, maximum, default, unit
const resona_param kParams[P_COUNT] = {
    {"GAIN", -60.0f, 24.0f, -6.7f, "dB"},
    {"DEPTH", 0.0f, 100.0f, 30.0f, "%"},
    {"SPD MIN", 0.5f, 9.0f, 0.5f, "Hz"},
    {"SPD MAX", 0.5f, 9.0f, 6.03f, "Hz"},
    {"ENVELOPE", 0.0f, 6.0f, 2.0f, ""},
    {"SENS", 0.0f, 100.0f, 74.0f, "%"},
    {"BALANCE", 0.0f, 100.0f, 31.0f, "%"},
    {"MIX", 0.0f, 100.0f, 93.0f, "%"},
};

// Where each knob sits on the box screen: index 0-11 = slot 1-12, four to a page (ui.cpp places them).
#define P_SLOTS 1
const uint8_t kSlot[P_COUNT] = {0, 1, 2, 3, 4, 5, 6, 7};

#endif
