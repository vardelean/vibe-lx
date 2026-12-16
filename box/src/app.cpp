// Vibe LX App: the Resona Box as a dedicated rotary-speaker pedal.
//
//   - runs the Vibe LX pack (org.vard.vibe-lx, built from ../dsp) in the
//     App's own effect graph: Guitar -> Vibe LX -> Output; USB and Bluetooth play through
//   - shows the eight parameters on two pages of four; ENVELOPE is shown by name and curve
//   - keeps the values and the on/off state across reboots (app storage)
//   - without the pack installed, plays the guitar dry and says why on the screen
//
// Encoder 1 (SELECTOR, top): turn = choose a parameter (pages follow), or change it while editing
//                            click = start / finish editing the chosen parameter
// Encoder 2 (footswitch):    press = effect on/off (bypass), as the switch goes down
#include <resona/platform.h>
#include <resona/ui.h>
#include <resona/effects.hpp>

// The pack's parameter table (names, ranges, defaults, units): one source of truth.
#include "../../dsp/src/params.h"

namespace {

const resona_platform *P;
resona::Effects g_fx;
resona_effect_handle g_vibe;

constexpr const char *kPackId = "org.vard.vibe-lx";
// Used only when several versions of the pack are installed and the plain ID is ambiguous.
// Keep it equal to "version" in ../dsp/resona.project.json.
constexpr const char *kPackVersion = "0.8.6";

constexpr uint32_t kTimerSave = 1;
constexpr uint32_t kSaveDelayMs = 1500;     // write storage once the knob has rested
constexpr uint32_t kStoreMagic = 0x56424C58; // 'VBLX'
constexpr uint32_t kStoreVersion = 1;

// How far one detent of Encoder 2 moves each parameter, in its own units.
const float kStep[P_COUNT] = {0.5f, 1.0f, 0.1f, 0.1f, 1.0f, 1.0f, 1.0f, 1.0f};
// Decimals shown for each parameter.
const uint8_t kDecimals[P_COUNT] = {1, 0, 1, 1, 0, 0, 0, 0};

constexpr uint32_t kEnvCount = 7;
const char *const kEnvName[kEnvCount] = {"OFF", "LIN", "LOG", "EXP", "LIN", "LOG", "EXP"};
// Envelope curves, as in blocks/speedenv.h, sampled at 9 points (thousandths).
const int16_t kLogCurve[9] = {0, 381, 562, 682, 772, 844, 904, 955, 1000};
const int16_t kExpCurve[9] = {0, 28, 67, 122, 200, 311, 467, 688, 1000};

struct Saved {
    uint32_t magic, version;
    float value[P_COUNT];
    uint8_t on, selected, reserved[2];
};

struct State {
    Saved s;
    int owned;            // the App owns audio (effects_begin succeeded)
    int ready;            // Vibe LX runs in the graph
    int error;            // why not, when not ready
    int editing;          // Encoder 1 turns change the chosen parameter instead of choosing
    int map[P_COUNT];     // our parameter -> the pack's parameter index
    uint8_t in_level, out_level;
    int dirty;
};

// Colours.
const uint16_t kBg = RESONA_RGB(8, 10, 16);
const uint16_t kTile = RESONA_RGB(20, 24, 34);
const uint16_t kTileSel = RESONA_RGB(34, 30, 22);
const uint16_t kTileEdit = RESONA_RGB(58, 42, 14);
const uint16_t kInk = RESONA_RGB(232, 227, 211);
const uint16_t kDim = RESONA_RGB(84, 90, 108);
const uint16_t kFaint = RESONA_RGB(44, 50, 64);
const uint16_t kTrack = RESONA_RGB(78, 88, 112);   // unlit ring dots and curve axes: visible on the Box
const uint16_t kAmber = RESONA_RGB(255, 160, 0);
const uint16_t kCyan = RESONA_RGB(39, 206, 212);
const uint16_t kRed = RESONA_RGB(240, 70, 60);

bool streq(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}

float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
int32_t iround(float v) { return (int32_t)(v >= 0.0f ? v + 0.5f : v - 0.5f); }
bool finite(float v) { return v == v && v > -1e30f && v < 1e30f; }

uint32_t env_zone(float v)
{
    const int32_t z = iround(v);
    return z < 0 ? 0u : (z > 6 ? 6u : (uint32_t)z);
}

// ---------------------------------------------------------------------------------------------
// Sound

void send_param(State *st, uint32_t i)
{
    if (st->ready && st->map[i] >= 0) P->effect_param_set(g_vibe, (uint32_t)st->map[i], st->s.value[i]);
}

// Guitar through Vibe LX when it runs and is on; otherwise dry. USB and Bluetooth always play.
int route(State *st)
{
    if (!st->owned) return RESONA_ERR_STATE;
    const bool wet = st->ready && st->s.on;
    const uint32_t src = wet ? (uint32_t)g_vibe : resona::Effects::Guitar;
    g_fx.clear_routes();
    if (wet) g_fx.connect(resona::Effects::Guitar, g_vibe, 1.0f, 0, 0);
    g_fx.output(src);
    g_fx.capture(src);
    g_fx.connect(resona::Effects::Usb, resona::Effects::Output, 1.0f, 0, 0);
    g_fx.connect(resona::Effects::Usb, resona::Effects::Output, 1.0f, 1, 1);
    g_fx.connect(resona::Effects::Bluetooth, resona::Effects::Output, 1.0f, 0, 0);
    g_fx.connect(resona::Effects::Bluetooth, resona::Effects::Output, 1.0f, 1, 1);
    const int rc = g_fx.commit();
    if (rc) P->log("vibe lx app: graph commit failed");
    return rc;
}

void map_params(State *st)
{
    resona_effect_info info = {};
    info.version = RESONA_EFFECTS_VERSION;
    info.size = sizeof info;
    const uint32_t count = g_fx.info(g_vibe, &info) == RESONA_OK ? info.param_count : 0u;
    for (uint32_t i = 0; i < P_COUNT; ++i) {
        st->map[i] = -1;
        for (uint32_t j = 0; j < count && j < 32u; ++j) {
            resona_effect_param pi;
            if (g_fx.param_info(g_vibe, j, &pi) == RESONA_OK && streq(pi.name, kParams[i].name)) {
                st->map[i] = (int)j;
                break;
            }
        }
        if (st->map[i] < 0 && count == P_COUNT) st->map[i] = (int)i;  // same table, same order
    }
}

void setup_audio(State *st)
{
    if (!st->owned) {
        const int rc = g_fx.begin(P);
        if (rc) { st->error = rc; return; }
        st->owned = 1;
    }
    if (!g_vibe) {
        g_fx.clear_error();
        g_vibe = g_fx.pack(kPackId);
        if (!g_vibe && g_fx.error() == RESONA_ERR_PACK_AMBIGUOUS) {
            g_fx.clear_error();
            g_vibe = g_fx.pack(kPackId, kPackVersion);
        }
        if (!g_vibe) st->error = g_fx.error();
        g_fx.clear_error();
    }
    st->ready = g_vibe != 0;
    if (st->ready) {
        st->error = 0;
        map_params(st);
        for (uint32_t i = 0; i < P_COUNT; ++i) send_param(st, i);
    }
    const int rc = route(st);
    if (rc && st->ready) { st->ready = 0; st->error = rc; route(st); }
    P->log(st->ready ? "vibe lx app: Vibe LX running" : "vibe lx app: Vibe LX pack not available, dry");
}

// ---------------------------------------------------------------------------------------------
// Storage

void defaults(Saved &s)
{
    s.magic = kStoreMagic;
    s.version = kStoreVersion;
    for (uint32_t i = 0; i < P_COUNT; ++i) s.value[i] = kParams[i].def;
    s.on = 1;
    s.selected = 0;
}

void load(State *st)
{
    Saved s;
    if (P->app_store_read(0, &s, sizeof s) != RESONA_OK || s.magic != kStoreMagic ||
        s.version != kStoreVersion) {
        defaults(st->s);
        return;
    }
    for (uint32_t i = 0; i < P_COUNT; ++i) {
        s.value[i] = finite(s.value[i]) ? clampf(s.value[i], kParams[i].min, kParams[i].max) : kParams[i].def;
    }
    s.on = s.on ? 1 : 0;
    if (s.selected >= P_COUNT) s.selected = 0;
    st->s = s;
}

void save_later() { P->timer_start(kTimerSave, kSaveDelayMs, 1); }

// ---------------------------------------------------------------------------------------------
// Drawing

void text_center(const resona_ui *ui, int32_t cx, int32_t y, uint32_t scale, uint16_t c, const char *t)
{
    ui->text(ui->ctx, cx - resona_ui_text_width(scale, t) / 2, y, scale, c, t);
}

// "6.5", "-12.0", "74": the value at its parameter's precision, without float formatting.
void format_value(uint32_t i, float v, char *out, uint32_t cap)
{
    if (kDecimals[i] == 0) { P->format(out, cap, "%d", (int)iround(v)); return; }
    const int32_t tenths = iround(v * 10.0f);
    const int32_t a = tenths < 0 ? -tenths : tenths;
    P->format(out, cap, "%s%d.%d", tenths < 0 ? "-" : "", (int)(a / 10), (int)(a % 10));
}

const char *unit_of(uint32_t i)
{
    if (i == P_INPUT_GAIN) return "DB";
    if (i == P_SPEED_MIN || i == P_SPEED_MAX) return "HZ";
    return kParams[i].unit;
}

// Tile geometry: two pages of four, a 2 x 2 grid. Name top left, value below it, and the
// ring (or the ENVELOPE curve) on the right.
constexpr uint32_t kPerPage = 4;
constexpr int32_t kTileW = 158, kTileH = 71;
constexpr int32_t kTextW = 106;            // room for name and value, left of the ring
constexpr int32_t kRingX = 134, kRingY = 42, kRingR = 20;

uint32_t page_of(uint32_t i) { return i / kPerPage; }

// The ENVELOPE tile: the response curve (playing level -> rotor speed) and its name.
void draw_envelope(const resona_ui *ui, int32_t x, int32_t y, uint32_t zone, uint16_t ink, uint16_t acc)
{
    const int32_t w = 44, h = 36, x0 = x + kRingX - w / 2, y0 = y + kRingY - h / 2;
    ui->rect(ui->ctx, x0, y0 + h, w + 1, 2, kTrack);   // level axis
    ui->rect(ui->ctx, x0, y0, 2, h + 1, kTrack);       // speed axis
    if (zone == 0) {
        ui->rect(ui->ctx, x0, y0 + h, w + 1, 2, acc);  // always the lowest speed
    } else {
        const uint32_t shape = (zone - 1) % 3;         // 0 lin, 1 log, 2 exp
        const bool inv = zone >= 4;
        int16_t xy[18];
        for (int32_t k = 0; k < 9; ++k) {
            const int32_t s = shape == 0 ? k * 125 : (shape == 1 ? kLogCurve[k] : kExpCurve[k]);
            const int32_t yy = inv ? 1000 - s : s;
            xy[2 * k] = (int16_t)(x0 + k * w / 8);
            xy[2 * k + 1] = (int16_t)(y0 + h - yy * h / 1000);
        }
        for (int32_t k = 0; k < 8; ++k) {   // three pixels thick
            for (int32_t d = -1; d <= 1; ++d) {
                resona_ui_line(ui, xy[2 * k], xy[2 * k + 1] + d, xy[2 * k + 2], xy[2 * k + 3] + d, acc);
            }
        }
    }
    // The name, large: "LOG", or "INV LOG" with a smaller "INV" for the inverted curves.
    const char *name = kEnvName[zone];
    const int32_t vy = y + 34;
    if (zone >= 4) {
        ui->text(ui->ctx, x + 8, vy + 7, 2, ink, "INV");
        ui->text(ui->ctx, x + 8 + resona_ui_text_width(2, "INV") + 5, vy, 3, ink, name);
    } else {
        ui->text(ui->ctx, x + 8, vy, 3, ink, name);
    }
}

void draw_tile(const State *st, const resona_ui *ui, uint32_t i)
{
    const uint32_t at = i % kPerPage;
    const int32_t x = 1 + (int32_t)(at % 2) * 160, y = 25 + (int32_t)(at / 2) * 73;
    const bool sel = i == st->s.selected;
    const bool edit = sel && st->editing;
    // Rings and curves stay bright; only bypass dims them (NO PACK has its own red status).
    const uint16_t acc = st->s.on ? (sel ? kAmber : kCyan) : kDim;
    // While editing, the value itself turns amber: that is what Encoder 1 now changes.
    const uint16_t ink = edit ? kAmber : (st->s.on ? kInk : kDim);
    const float v = st->s.value[i];

    ui->rect(ui->ctx, x, y, kTileW, kTileH, edit ? kTileEdit : (sel ? kTileSel : kTile));
    if (sel) resona_ui_frame(ui, x, y, kTileW, kTileH, edit ? 3 : 2, kAmber);
    ui->text(ui->ctx, x + 8, y + 8, 2, sel ? kAmber : kDim, kParams[i].name);

    if (i == P_ENV_SLOPE) {
        draw_envelope(ui, x, y, env_zone(v), ink, acc);
        return;
    }
    // A ring of dots from 7 to 5 o'clock, lit up to the value.
    const float t = (v - kParams[i].min) / (kParams[i].max - kParams[i].min);
    const uint32_t lit = 1u + (uint32_t)iround(clampf(t, 0.0f, 1.0f) * 16.0f);
    const int32_t cx = x + kRingX, cy = y + kRingY;
    const uint32_t dot = sel ? 5u : 4u;   // the chosen control's ring is bolder
    resona_ui_dots(ui, cx, cy, kRingR, kRingR, -135, 270, 17, 17, dot, kTrack);
    resona_ui_dots(ui, cx, cy, kRingR, kRingR, -135, 270, 17, lit, dot, acc);

    // The value, large, with its unit beside it (smaller when a long value needs the room).
    char buf[16];
    format_value(i, v, buf, sizeof buf);
    const char *unit = unit_of(i);
    const int32_t vy = y + 34, wv = resona_ui_text_width(3, buf);
    ui->text(ui->ctx, x + 8, vy, 3, ink, buf);
    if (unit[0]) {
        const uint32_t us = wv + 4 + resona_ui_text_width(2, unit) <= kTextW ? 2u : 1u;
        ui->text(ui->ctx, x + 8 + wv + 4, vy + 21 - 7 * (int32_t)us, us, kDim, unit);
    }
}

void draw_meters(const State *st, const resona_ui *ui)
{
    ui->rect(ui->ctx, 118, 4, 120, 16, kBg);
    ui->text(ui->ctx, 120, 9, 1, kDim, "IN");
    ui->text(ui->ctx, 178, 9, 1, kDim, "OUT");
    for (uint32_t k = 0; k < 9; ++k) {
        ui->rect(ui->ctx, 134 + (int32_t)k * 4, 7, 3, 10, k < st->in_level ? kCyan : kFaint);
        ui->rect(ui->ctx, 198 + (int32_t)k * 4, 7, 3, 10, k < st->out_level ? (k >= 8 ? kRed : kAmber) : kFaint);
    }
}

void upper(char *s)
{
    for (; *s; ++s) if (*s >= 'a' && *s <= 'z') *s = (char)(*s - 'a' + 'A');
}

void draw(State *st)
{
    uint16_t *px;
    uint32_t stride;
    resona_ui *ui = P->screen_begin(&px, &stride);
    if (!ui) return;

    ui->clear(ui->ctx, kBg);
    ui->text(ui->ctx, 8, 5, 2, kAmber, "VIBE LX");

    // Page dots: which of the two pages is showing.
    const uint32_t page = page_of(st->s.selected);
    const uint32_t pages = (P_COUNT + kPerPage - 1) / kPerPage;
    for (uint32_t p = 0; p < pages; ++p) {
        ui->rect(ui->ctx, 96 + (int32_t)p * 9, 9, 6, 6, p == page ? kAmber : kFaint);
    }
    draw_meters(st, ui);

    // Status chip: ON, BYPASS, NO PACK, or PREVIEW. Lab's preview cannot load packs at all and
    // answers UNSUPPORTED; the Box answers PACK_ID when the Sound Module is not installed.
    const bool preview = !st->ready && st->error == RESONA_ERR_UNSUPPORTED;
    const char *chip = preview ? "PREVIEW" : (!st->ready ? "NO PACK" : (st->s.on ? "ON" : "BYPASS"));
    const uint16_t cc = preview ? kDim : (!st->ready ? kRed : (st->s.on ? kCyan : kDim));
    ui->rect(ui->ctx, 244, 4, 72, 16, cc);
    text_center(ui, 280, 9, 1, kBg, chip);

    for (uint32_t i = page * kPerPage; i < P_COUNT && i < (page + 1) * kPerPage; ++i) draw_tile(st, ui, i);

    if (!st->ready) {
        char msg[64];
        if (preview) {
            P->format(msg, sizeof msg, "LAB PREVIEW: THE EFFECT ITSELF RUNS ON THE BOX");
        } else if (st->error == RESONA_ERR_PACK_ID) {
            P->format(msg, sizeof msg, "INSTALL THE VIBE LX SOUND MODULE (%s)", kPackId);
        } else {
            P->format(msg, sizeof msg, "VIBE LX PACK: %s", resona_error_string(st->error));
        }
        upper(msg);
        ui->rect(ui->ctx, 0, 161, 320, 11, kBg);
        ui->text(ui->ctx, 6, 163, 1, preview ? kDim : kRed, msg);
    }
    P->screen_present(0, 0, 0, 0);
    st->dirty = 0;
}

// ---------------------------------------------------------------------------------------------
// Input

void adjust(State *st, int32_t detents)
{
    const uint32_t i = st->s.selected;
    const float step = kStep[i];
    const float snapped = (float)iround(st->s.value[i] / step) * step;   // onto the step grid
    st->s.value[i] = clampf(snapped + (float)detents * step, kParams[i].min, kParams[i].max);
    send_param(st, i);
    save_later();
}

void handle_input(State *st, const resona_event &in)
{
    if (in.input == RESONA_INPUT_SELECTOR) {
        if (in.kind == RESONA_EVENT_TURN) {
            if (st->editing) {
                adjust(st, in.value);
            } else {
                const int32_t n = (int32_t)st->s.selected + in.value;
                st->s.selected = (uint8_t)(n < 0 ? 0 : (n >= (int32_t)P_COUNT ? P_COUNT - 1 : n));
                save_later();
            }
        } else if (in.kind == RESONA_EVENT_CLICK) {
            st->editing = !st->editing;
            P->led_set(st->editing ? RESONA_LED_EDIT : (st->s.on ? RESONA_LED_OFF : RESONA_LED_BYPASS));
        }
    } else if (in.input == RESONA_INPUT_CUSTOMIZE) {
        if (in.kind == RESONA_EVENT_CLICK) {
            // The footswitch: effect on/off.
            st->s.on = st->s.on ? 0 : 1;
            route(st);
            P->led_set(st->s.on ? RESONA_LED_OFF : RESONA_LED_BYPASS);
            save_later();
        }
    }
    st->dirty = 1;
}

// ---------------------------------------------------------------------------------------------
// The App

int init(void *state, const resona_platform *platform)
{
    State *st = static_cast<State *>(state);
    P = platform;
    load(st);
    P->input_config(RESONA_INPUT_SELECTOR, 0);
    // The footswitch acts as it goes down, like a stomp switch.
    P->input_config(RESONA_INPUT_CUSTOMIZE, RESONA_INPUT_PRESS_ON_DOWN);
    setup_audio(st);
    P->led_set(st->s.on ? RESONA_LED_OFF : RESONA_LED_BYPASS);
    st->dirty = 1;
    return 0;
}

void event(void *state, const resona_app_event *ev)
{
    State *st = static_cast<State *>(state);
    switch (ev->kind) {
    case RESONA_APP_EV_INPUT:
        handle_input(st, ev->u.input);
        break;
    case RESONA_APP_EV_TIMER:
        if (ev->u.timer.id == kTimerSave) P->app_store_write(0, &st->s, sizeof st->s);
        break;
    case RESONA_APP_EV_CHANGED:
        // The pack was installed while we run: pick it up.
        if (ev->u.changed.what == RESONA_CHANGED_MODELS && !st->ready) setup_audio(st);
        st->dirty = 1;
        break;
    default:
        break;
    }
}

void frame(void *state, uint32_t)
{
    State *st = static_cast<State *>(state);
    uint8_t in = 0, out = 0;
    P->meters(&in, &out, nullptr);
    if (st->dirty) {
        st->in_level = in;
        st->out_level = out;
        draw(st);
    } else if (in != st->in_level || out != st->out_level) {
        st->in_level = in;
        st->out_level = out;
        uint16_t *px;
        uint32_t stride;
        resona_ui *ui = P->screen_begin(&px, &stride);
        if (!ui) return;
        draw_meters(st, ui);
        P->screen_present(100, 4, 140, 16);
    }
}

const resona_app kApp = {
    RESONA_PLATFORM_VERSION, sizeof(resona_app),
    RESONA_APP_ID, RESONA_APP_NAME, RESONA_APP_VERSION, /* from resona.project.json */
    sizeof(State), 0,
    init, event, frame,
};

}  // namespace

extern "C" const resona_app *resona_app_get(void) { return &kApp; }
