// dsp.h: what your algorithm remembers, and the entry points main.cpp calls.
#ifndef DSP_H
#define DSP_H

#include <stdint.h>

#include "params.h"
#include "blocks/mixer.h"
#include "blocks/lrxover.h"
#include "blocks/hornam.h"
#include "blocks/hornlpf.h"
#include "blocks/hornpeak.h"
#include "blocks/invert.h"
#include "blocks/bassam.h"
#include "blocks/rotmix.h"
#include "blocks/gain.h"
#include "blocks/hornlag.h"
#include "blocks/speedenv.h"
#include "blocks/rotarymotor.h"
namespace resona { namespace blocks {
template<class Base> struct LabMod_bassam : Base {
float labmod_depth_depth = 100.0f; void set_labmod_depth_depth(float v) { labmod_depth_depth=v; }
float labmod_depth_min = 0.0f; void set_labmod_depth_min(float v) { labmod_depth_min=v; }
float labmod_depth_max = 24.0f; void set_labmod_depth_max(float v) { labmod_depth_max=v; }
float labmod_depth_anchor = 0.0f; void set_labmod_depth_anchor(float v) { labmod_depth_anchor=v; }
float labmod_depth_span = 24.0f; void set_labmod_depth_span(float v) { labmod_depth_span=v; }
float labmod_depth_base = 7.0f;
void set_depth(float v) { labmod_depth_base=v; Base::set_depth(v); }
unsigned labmod_depth_tick=0;
void apply_labmod_depth(float cv) { if ((labmod_depth_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_depth_anchor<0.5f ? 0.f : (labmod_depth_anchor<1.5f ? 1.f : -1.f);
float v=labmod_depth_base + (cv+offset)*labmod_depth_span*0.5f*(labmod_depth_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 24.0f ? 24.0f : v); Base::set_depth(v); } }
void init() { Base::init(); labmod_depth_tick=0; labmod_depth_base=7.0f; } void reset() { Base::reset(); labmod_depth_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_gain : Base {
float labmod_level_depth = 100.0f; void set_labmod_level_depth(float v) { labmod_level_depth=v; }
float labmod_level_min = -60.0f; void set_labmod_level_min(float v) { labmod_level_min=v; }
float labmod_level_max = 24.0f; void set_labmod_level_max(float v) { labmod_level_max=v; }
float labmod_level_anchor = 0.0f; void set_labmod_level_anchor(float v) { labmod_level_anchor=v; }
float labmod_level_span = 84.0f; void set_labmod_level_span(float v) { labmod_level_span=v; }
float labmod_level_base = 0.0f;
void set_level(float v) { labmod_level_base=v; Base::set_level(v); }
unsigned labmod_level_tick=0;
void apply_labmod_level(float cv) { if ((labmod_level_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_level_anchor<0.5f ? 0.f : (labmod_level_anchor<1.5f ? 1.f : -1.f);
float v=labmod_level_base + (cv+offset)*labmod_level_span*0.5f*(labmod_level_depth*0.01f);
v=v < -60.0f ? -60.0f : (v > 24.0f ? 24.0f : v); Base::set_level(v); } }
void init() { Base::init(); labmod_level_tick=0; labmod_level_base=0.0f; } void reset() { Base::reset(); labmod_level_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_hornam : Base {
float labmod_depth_depth = 100.0f; void set_labmod_depth_depth(float v) { labmod_depth_depth=v; }
float labmod_depth_min = 0.0f; void set_labmod_depth_min(float v) { labmod_depth_min=v; }
float labmod_depth_max = 24.0f; void set_labmod_depth_max(float v) { labmod_depth_max=v; }
float labmod_depth_anchor = 0.0f; void set_labmod_depth_anchor(float v) { labmod_depth_anchor=v; }
float labmod_depth_span = 24.0f; void set_labmod_depth_span(float v) { labmod_depth_span=v; }
float labmod_depth_base = 8.0f;
void set_depth(float v) { labmod_depth_base=v; Base::set_depth(v); }
unsigned labmod_depth_tick=0;
void apply_labmod_depth(float cv) { if ((labmod_depth_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_depth_anchor<0.5f ? 0.f : (labmod_depth_anchor<1.5f ? 1.f : -1.f);
float v=labmod_depth_base + (cv+offset)*labmod_depth_span*0.5f*(labmod_depth_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 24.0f ? 24.0f : v); Base::set_depth(v); } }
void init() { Base::init(); labmod_depth_tick=0; labmod_depth_base=8.0f; } void reset() { Base::reset(); labmod_depth_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_hornlag : Base {
float labmod_amount_depth = 100.0f; void set_labmod_amount_depth(float v) { labmod_amount_depth=v; }
float labmod_amount_min = 0.0f; void set_labmod_amount_min(float v) { labmod_amount_min=v; }
float labmod_amount_max = 300.0f; void set_labmod_amount_max(float v) { labmod_amount_max=v; }
float labmod_amount_anchor = 0.0f; void set_labmod_amount_anchor(float v) { labmod_amount_anchor=v; }
float labmod_amount_span = 300.0f; void set_labmod_amount_span(float v) { labmod_amount_span=v; }
float labmod_amount_base = 100.0f;
void set_amount(float v) { labmod_amount_base=v; Base::set_amount(v); }
unsigned labmod_amount_tick=0;
void apply_labmod_amount(float cv) { if ((labmod_amount_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_amount_anchor<0.5f ? 0.f : (labmod_amount_anchor<1.5f ? 1.f : -1.f);
float v=labmod_amount_base + (cv+offset)*labmod_amount_span*0.5f*(labmod_amount_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 300.0f ? 300.0f : v); Base::set_amount(v); } }
void init() { Base::init(); labmod_amount_tick=0; labmod_amount_base=100.0f; } void reset() { Base::reset(); labmod_amount_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_hornlpf : Base {
float labmod_depth_depth = 100.0f; void set_labmod_depth_depth(float v) { labmod_depth_depth=v; }
float labmod_depth_min = 0.0f; void set_labmod_depth_min(float v) { labmod_depth_min=v; }
float labmod_depth_max = 3.0f; void set_labmod_depth_max(float v) { labmod_depth_max=v; }
float labmod_depth_anchor = 0.0f; void set_labmod_depth_anchor(float v) { labmod_depth_anchor=v; }
float labmod_depth_span = 3.0f; void set_labmod_depth_span(float v) { labmod_depth_span=v; }
float labmod_depth_base = 1.5f;
void set_depth(float v) { labmod_depth_base=v; Base::set_depth(v); }
unsigned labmod_depth_tick=0;
void apply_labmod_depth(float cv) { if ((labmod_depth_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_depth_anchor<0.5f ? 0.f : (labmod_depth_anchor<1.5f ? 1.f : -1.f);
float v=labmod_depth_base + (cv+offset)*labmod_depth_span*0.5f*(labmod_depth_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 3.0f ? 3.0f : v); Base::set_depth(v); } }
float labmod_center_depth = 100.0f; void set_labmod_center_depth(float v) { labmod_center_depth=v; }
float labmod_center_min = 500.0f; void set_labmod_center_min(float v) { labmod_center_min=v; }
float labmod_center_max = 8000.0f; void set_labmod_center_max(float v) { labmod_center_max=v; }
float labmod_center_anchor = 0.0f; void set_labmod_center_anchor(float v) { labmod_center_anchor=v; }
float labmod_center_span = 7500.0f; void set_labmod_center_span(float v) { labmod_center_span=v; }
float labmod_center_base = 2000.0f;
void set_center(float v) { labmod_center_base=v; Base::set_center(v); }
unsigned labmod_center_tick=0;
void apply_labmod_center(float cv) { if ((labmod_center_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_center_anchor<0.5f ? 0.f : (labmod_center_anchor<1.5f ? 1.f : -1.f);
float v=labmod_center_base + (cv+offset)*labmod_center_span*0.5f*(labmod_center_depth*0.01f);
v=v < 500.0f ? 500.0f : (v > 8000.0f ? 8000.0f : v); Base::set_center(v); } }
void init() { Base::init(); labmod_depth_tick=0;labmod_center_tick=0; labmod_depth_base=1.5f;labmod_center_base=2000.0f; } void reset() { Base::reset(); labmod_depth_tick=0;labmod_center_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_hornpeak : Base {
float labmod_freq_depth = 100.0f; void set_labmod_freq_depth(float v) { labmod_freq_depth=v; }
float labmod_freq_min = 500.0f; void set_labmod_freq_min(float v) { labmod_freq_min=v; }
float labmod_freq_max = 6000.0f; void set_labmod_freq_max(float v) { labmod_freq_max=v; }
float labmod_freq_anchor = 0.0f; void set_labmod_freq_anchor(float v) { labmod_freq_anchor=v; }
float labmod_freq_span = 5500.0f; void set_labmod_freq_span(float v) { labmod_freq_span=v; }
float labmod_freq_base = 2000.0f;
void set_freq(float v) { labmod_freq_base=v; Base::set_freq(v); }
unsigned labmod_freq_tick=0;
void apply_labmod_freq(float cv) { if ((labmod_freq_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_freq_anchor<0.5f ? 0.f : (labmod_freq_anchor<1.5f ? 1.f : -1.f);
float v=labmod_freq_base + (cv+offset)*labmod_freq_span*0.5f*(labmod_freq_depth*0.01f);
v=v < 500.0f ? 500.0f : (v > 6000.0f ? 6000.0f : v); Base::set_freq(v); } }
float labmod_gain_depth = 100.0f; void set_labmod_gain_depth(float v) { labmod_gain_depth=v; }
float labmod_gain_min = 0.0f; void set_labmod_gain_min(float v) { labmod_gain_min=v; }
float labmod_gain_max = 18.0f; void set_labmod_gain_max(float v) { labmod_gain_max=v; }
float labmod_gain_anchor = 0.0f; void set_labmod_gain_anchor(float v) { labmod_gain_anchor=v; }
float labmod_gain_span = 18.0f; void set_labmod_gain_span(float v) { labmod_gain_span=v; }
float labmod_gain_base = 10.0f;
void set_gain(float v) { labmod_gain_base=v; Base::set_gain(v); }
unsigned labmod_gain_tick=0;
void apply_labmod_gain(float cv) { if ((labmod_gain_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_gain_anchor<0.5f ? 0.f : (labmod_gain_anchor<1.5f ? 1.f : -1.f);
float v=labmod_gain_base + (cv+offset)*labmod_gain_span*0.5f*(labmod_gain_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 18.0f ? 18.0f : v); Base::set_gain(v); } }
void init() { Base::init(); labmod_freq_tick=0;labmod_gain_tick=0; labmod_freq_base=2000.0f;labmod_gain_base=10.0f; } void reset() { Base::reset(); labmod_freq_tick=0;labmod_gain_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_lrxover : Base {
float labmod_freq_depth = 100.0f; void set_labmod_freq_depth(float v) { labmod_freq_depth=v; }
float labmod_freq_min = 100.0f; void set_labmod_freq_min(float v) { labmod_freq_min=v; }
float labmod_freq_max = 2000.0f; void set_labmod_freq_max(float v) { labmod_freq_max=v; }
float labmod_freq_anchor = 0.0f; void set_labmod_freq_anchor(float v) { labmod_freq_anchor=v; }
float labmod_freq_span = 4.321928f; void set_labmod_freq_span(float v) { labmod_freq_span=v; }
float labmod_freq_base = 800.0f;
void set_freq(float v) { labmod_freq_base=v; Base::set_freq(v); }
unsigned labmod_freq_tick=0;
void apply_labmod_freq(float cv) { if ((labmod_freq_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_freq_anchor<0.5f ? 0.f : (labmod_freq_anchor<1.5f ? 1.f : -1.f);
float v=labmod_freq_base * resona_exp2f((cv+offset)*labmod_freq_span*0.5f*(labmod_freq_depth*0.01f));
v=v < 100.0f ? 100.0f : (v > 2000.0f ? 2000.0f : v); Base::set_freq(v); } }
void init() { Base::init(); labmod_freq_tick=0; labmod_freq_base=800.0f; } void reset() { Base::reset(); labmod_freq_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_mixer : Base {
float labmod_mix_depth = 100.0f; void set_labmod_mix_depth(float v) { labmod_mix_depth=v; }
float labmod_mix_min = 0.0f; void set_labmod_mix_min(float v) { labmod_mix_min=v; }
float labmod_mix_max = 100.0f; void set_labmod_mix_max(float v) { labmod_mix_max=v; }
float labmod_mix_anchor = 0.0f; void set_labmod_mix_anchor(float v) { labmod_mix_anchor=v; }
float labmod_mix_span = 100.0f; void set_labmod_mix_span(float v) { labmod_mix_span=v; }
float labmod_mix_base = 50.0f;
void set_mix(float v) { labmod_mix_base=v; Base::set_mix(v); }
unsigned labmod_mix_tick=0;
void apply_labmod_mix(float cv) { if ((labmod_mix_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_mix_anchor<0.5f ? 0.f : (labmod_mix_anchor<1.5f ? 1.f : -1.f);
float v=labmod_mix_base + (cv+offset)*labmod_mix_span*0.5f*(labmod_mix_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 100.0f ? 100.0f : v); Base::set_mix(v); } }
void init() { Base::init(); labmod_mix_tick=0; labmod_mix_base=50.0f; } void reset() { Base::reset(); labmod_mix_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_rotarymotor : Base {
float labmod_min_depth = 100.0f; void set_labmod_min_depth(float v) { labmod_min_depth=v; }
float labmod_min_min = 0.5f; void set_labmod_min_min(float v) { labmod_min_min=v; }
float labmod_min_max = 9.0f; void set_labmod_min_max(float v) { labmod_min_max=v; }
float labmod_min_anchor = 0.0f; void set_labmod_min_anchor(float v) { labmod_min_anchor=v; }
float labmod_min_span = 8.5f; void set_labmod_min_span(float v) { labmod_min_span=v; }
float labmod_min_base = 0.5f;
void set_min(float v) { labmod_min_base=v; Base::set_min(v); }
unsigned labmod_min_tick=0;
void apply_labmod_min(float cv) { if ((labmod_min_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_min_anchor<0.5f ? 0.f : (labmod_min_anchor<1.5f ? 1.f : -1.f);
float v=labmod_min_base + (cv+offset)*labmod_min_span*0.5f*(labmod_min_depth*0.01f);
v=v < 0.5f ? 0.5f : (v > 9.0f ? 9.0f : v); Base::set_min(v); } }
float labmod_max_depth = 100.0f; void set_labmod_max_depth(float v) { labmod_max_depth=v; }
float labmod_max_min = 0.5f; void set_labmod_max_min(float v) { labmod_max_min=v; }
float labmod_max_max = 9.0f; void set_labmod_max_max(float v) { labmod_max_max=v; }
float labmod_max_anchor = 0.0f; void set_labmod_max_anchor(float v) { labmod_max_anchor=v; }
float labmod_max_span = 8.5f; void set_labmod_max_span(float v) { labmod_max_span=v; }
float labmod_max_base = 9.0f;
void set_max(float v) { labmod_max_base=v; Base::set_max(v); }
unsigned labmod_max_tick=0;
void apply_labmod_max(float cv) { if ((labmod_max_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_max_anchor<0.5f ? 0.f : (labmod_max_anchor<1.5f ? 1.f : -1.f);
float v=labmod_max_base + (cv+offset)*labmod_max_span*0.5f*(labmod_max_depth*0.01f);
v=v < 0.5f ? 0.5f : (v > 9.0f ? 9.0f : v); Base::set_max(v); } }
void init() { Base::init(); labmod_min_tick=0;labmod_max_tick=0; labmod_min_base=0.5f;labmod_max_base=9.0f; } void reset() { Base::reset(); labmod_min_tick=0;labmod_max_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_rotmix : Base {
float labmod_balance_depth = 100.0f; void set_labmod_balance_depth(float v) { labmod_balance_depth=v; }
float labmod_balance_min = 0.0f; void set_labmod_balance_min(float v) { labmod_balance_min=v; }
float labmod_balance_max = 100.0f; void set_labmod_balance_max(float v) { labmod_balance_max=v; }
float labmod_balance_anchor = 0.0f; void set_labmod_balance_anchor(float v) { labmod_balance_anchor=v; }
float labmod_balance_span = 100.0f; void set_labmod_balance_span(float v) { labmod_balance_span=v; }
float labmod_balance_base = 50.0f;
void set_balance(float v) { labmod_balance_base=v; Base::set_balance(v); }
unsigned labmod_balance_tick=0;
void apply_labmod_balance(float cv) { if ((labmod_balance_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_balance_anchor<0.5f ? 0.f : (labmod_balance_anchor<1.5f ? 1.f : -1.f);
float v=labmod_balance_base + (cv+offset)*labmod_balance_span*0.5f*(labmod_balance_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 100.0f ? 100.0f : v); Base::set_balance(v); } }
void init() { Base::init(); labmod_balance_tick=0; labmod_balance_base=50.0f; } void reset() { Base::reset(); labmod_balance_tick=0; }
};
}}
namespace resona { namespace blocks {
template<class Base> struct LabMod_speedenv : Base {
float labmod_sens_depth = 100.0f; void set_labmod_sens_depth(float v) { labmod_sens_depth=v; }
float labmod_sens_min = 0.0f; void set_labmod_sens_min(float v) { labmod_sens_min=v; }
float labmod_sens_max = 100.0f; void set_labmod_sens_max(float v) { labmod_sens_max=v; }
float labmod_sens_anchor = 0.0f; void set_labmod_sens_anchor(float v) { labmod_sens_anchor=v; }
float labmod_sens_span = 100.0f; void set_labmod_sens_span(float v) { labmod_sens_span=v; }
float labmod_sens_base = 50.0f;
void set_sensitivity(float v) { labmod_sens_base=v; Base::set_sensitivity(v); }
unsigned labmod_sens_tick=0;
void apply_labmod_sens(float cv) { if ((labmod_sens_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_sens_anchor<0.5f ? 0.f : (labmod_sens_anchor<1.5f ? 1.f : -1.f);
float v=labmod_sens_base + (cv+offset)*labmod_sens_span*0.5f*(labmod_sens_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 100.0f ? 100.0f : v); Base::set_sensitivity(v); } }
float labmod_slope_depth = 100.0f; void set_labmod_slope_depth(float v) { labmod_slope_depth=v; }
float labmod_slope_min = 0.0f; void set_labmod_slope_min(float v) { labmod_slope_min=v; }
float labmod_slope_max = 127.0f; void set_labmod_slope_max(float v) { labmod_slope_max=v; }
float labmod_slope_anchor = 0.0f; void set_labmod_slope_anchor(float v) { labmod_slope_anchor=v; }
float labmod_slope_span = 127.0f; void set_labmod_slope_span(float v) { labmod_slope_span=v; }
float labmod_slope_base = 18.0f;
void set_slope(float v) { labmod_slope_base=v; Base::set_slope(v); }
unsigned labmod_slope_tick=0;
void apply_labmod_slope(float cv) { if ((labmod_slope_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_slope_anchor<0.5f ? 0.f : (labmod_slope_anchor<1.5f ? 1.f : -1.f);
float v=labmod_slope_base + (cv+offset)*labmod_slope_span*0.5f*(labmod_slope_depth*0.01f);
v=v < 0.0f ? 0.0f : (v > 127.0f ? 127.0f : v); Base::set_slope(v); } }
float labmod_attack_depth = 100.0f; void set_labmod_attack_depth(float v) { labmod_attack_depth=v; }
float labmod_attack_min = 0.5f; void set_labmod_attack_min(float v) { labmod_attack_min=v; }
float labmod_attack_max = 200.0f; void set_labmod_attack_max(float v) { labmod_attack_max=v; }
float labmod_attack_anchor = 0.0f; void set_labmod_attack_anchor(float v) { labmod_attack_anchor=v; }
float labmod_attack_span = 8.643856f; void set_labmod_attack_span(float v) { labmod_attack_span=v; }
float labmod_attack_base = 10.0f;
void set_attack(float v) { labmod_attack_base=v; Base::set_attack(v); }
unsigned labmod_attack_tick=0;
void apply_labmod_attack(float cv) { if ((labmod_attack_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_attack_anchor<0.5f ? 0.f : (labmod_attack_anchor<1.5f ? 1.f : -1.f);
float v=labmod_attack_base * resona_exp2f((cv+offset)*labmod_attack_span*0.5f*(labmod_attack_depth*0.01f));
v=v < 0.5f ? 0.5f : (v > 200.0f ? 200.0f : v); Base::set_attack(v); } }
float labmod_release_depth = 100.0f; void set_labmod_release_depth(float v) { labmod_release_depth=v; }
float labmod_release_min = 10.0f; void set_labmod_release_min(float v) { labmod_release_min=v; }
float labmod_release_max = 2000.0f; void set_labmod_release_max(float v) { labmod_release_max=v; }
float labmod_release_anchor = 0.0f; void set_labmod_release_anchor(float v) { labmod_release_anchor=v; }
float labmod_release_span = 7.643856f; void set_labmod_release_span(float v) { labmod_release_span=v; }
float labmod_release_base = 300.0f;
void set_release(float v) { labmod_release_base=v; Base::set_release(v); }
unsigned labmod_release_tick=0;
void apply_labmod_release(float cv) { if ((labmod_release_tick++ & 15u)==0u) {
cv = cv==cv ? (cv < -1.f ? -1.f : (cv > 1.f ? 1.f : cv)) : 0.f;
const float offset=labmod_release_anchor<0.5f ? 0.f : (labmod_release_anchor<1.5f ? 1.f : -1.f);
float v=labmod_release_base * resona_exp2f((cv+offset)*labmod_release_span*0.5f*(labmod_release_depth*0.01f));
v=v < 10.0f ? 10.0f : (v > 2000.0f ? 2000.0f : v); Base::set_release(v); } }
void init() { Base::init(); labmod_sens_tick=0;labmod_slope_tick=0;labmod_attack_tick=0;labmod_release_tick=0; labmod_sens_base=50.0f;labmod_slope_base=18.0f;labmod_attack_base=10.0f;labmod_release_base=300.0f; } void reset() { Base::reset(); labmod_sens_tick=0;labmod_slope_tick=0;labmod_attack_tick=0;labmod_release_tick=0; }
};
}}

// Everything the algorithm keeps between calls lives here: one member per block. A block is a
// struct in blocks/; open its file to read or change it.
struct Dsp {
    resona::blocks::Mixer mixer1;   // MIXER 1
    resona::blocks::LrXover lrxover1;   // CROSSOVER 1
    resona::blocks::LrXover lrxover2;   // CROSSOVER 2
    resona::blocks::HornAm hornam1;   // HORN AM 1
    resona::blocks::HornLpf hornlpf1;   // HORN TONE 1
    resona::blocks::HornPeak hornpeak1;   // HORN RESPONSE 1
    resona::blocks::Invert invert1;   // INVERT 1
    resona::blocks::BassAm bassam1;   // BASS AM 1
    resona::blocks::RotMix rotmix1;   // TREBLE/BASS MIX 1
    resona::blocks::Gain gain1;   // GAIN 1
    resona::blocks::HornLag hornlag1;   // HORN DELAY 1
    resona::blocks::SpeedEnv speedenv1;   // SPEED ENVELOPE 1
    resona::blocks::RotaryMotor rotarymotor1;   // ROTOR MOTOR 1
};

void dsp_init(Dsp &d);                                  // once, when the module loads
void dsp_reset(Dsp &d);                                 // clear the signal history, keep the settings
void dsp_param(Dsp &d, uint32_t index, float value);    // a parameter changed (also once at start)
void dsp_process(Dsp &d, const float *in, float *out, uint32_t frames);

#endif
