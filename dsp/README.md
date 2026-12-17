# Vibe LX

<!--
  This README is the project's page in Creator Lab. Resona Lab uploads it with every
  release, so write it for players, not developers (developer notes go in DEVELOPING.md).
  Keep it current: when controls or behaviour change, update "How to use it" and "Controls".
  Images: put them in images/ and add a Markdown image link to a relative path such as images/screen.png.
  Comments like this one are not shown on the page.
-->

A rotary (Leslie-style) speaker effect for the Resona Box, built from the signal flow of
Ross Penniman's Rotary Speaker Sim: an 800 Hz Linkwitz-Riley crossover, a turning treble
horn heard by one virtual microphone, and a rotating bass baffle split off at 200 Hz.
The signal is mono, so there is a single horn path and a single microphone.

How the horn is modelled: as it turns, its distance to the microphone changes, which
delays the sound (a short moving delay, so the pitch bends: Doppler), swings the loudness
(AM), and, because the horn is directional, muffles the highs when it points away from the
microphone (a low-pass whose cutoff follows the horn-to-microphone angle). A 2 kHz bump
gives the horn its character. There is no distortion stage.

## How to use it

1. Set Speed Min and Speed Max in Hz, 0.5 to 9 Hz. The horn and the woofer turn at the same
   speed; the horn's short delay keeps them from sounding in step.
2. Just play. The harder you play, the faster the rotors turn: a quiet signal runs them at
   Speed Min, a loud one at Speed Max, and in between they scale with the level.
   Sensitivity sets how loud you have to play to reach the maximum, and Envelope sets how
   the level maps to speed (see below). The envelope's attack and release make the speed
   rise and fall gradually.
3. Use Gain to set the level into the effect (the envelope listens to it too), Modulation
   for the depth of the horn and woofer loudness swing, Balance for horn against woofer,
   and Mix for dry against effect.

## Controls

| Control | What it does |
| --- | --- |
| Gain | Level into the effect, -60 to +24 dB. |
| Modulation | Depth of the loudness swing of the horn and the woofer together, 0 to 100 % (0 to 24 dB each). |
| Speed Min | Lowest speed of the horn and the woofer, 0.5 to 9 Hz. |
| Speed Max | Highest speed of the horn and the woofer, 0.5 to 9 Hz. |
| Envelope | How the playing level maps to rotor speed. Choose Off (rotors stay at Speed Min), Lin, Log, Exp, Inv Lin, Inv Log, or Inv Exp (the inverted curves make the rotors slow down as you play harder). |
| Sensitivity | How easily your playing level pushes the rotors toward Speed Max, 0 to 100 %. At 50 % a signal at about half of full scale reaches the maximum; at 100 % a quiet one does. |
| Balance | At 50 % the horn and woofer are at full level; lower turns the horn down, higher turns the woofer down. |
| Mix | Dry input (0 %) to the rotary effect (100 %). |

Horn Delay (100 % is the App Note's geometry: 0.3 to 1.7 ms) and LPF Depth are not box
controls: they are set in the project's Flow and stay at the values saved with it. The
envelope's attack (10 ms) and release (300 ms) are set there too.

On the Box, ENC1 turns to select a control and clicks to change page; turning ENC2 changes
the selected control.

## Using it in RBOX95

If you run the RBOX95 Box App, Vibe LX may show as **ID ?** in its ADD EFFECT list, with
"Install effect using web manager". RBOX95 does not know this effect's ID yet. Save it once
in the RBOX95 Web Manager (https://asibal.github.io/rbox95/web/):

1. Close Resona Lab and other MIDI programs, then connect your Box on that page.
2. Select the installed effect **Vibe LX**.
3. Upload the Vibe LX `.rpk` file, or type the ID `org.vard.vibe-lx`, and click **Save**.

Vibe LX can then be added from RBOX95's ADD EFFECT list.

## Changes

- 0.8.6: Envelope status now displays seven text labels on screen instead of numeric values.
- 0.8.5: Envelope displays named modes instead of numeric values.
- 0.8.4: Aligned the physical Box's native control order with the Flow's On the Box order.
- 0.8.3: Reordered the eight Box controls and renamed Input Gain to Gain, Mod to Modulation,
  and Env Slope to Envelope.
- 0.8.2: Env Slope zones tolerate a value a hair under a zone start.
- 0.8.1: Speed Min and Speed Max now cover 0.5 to 9 Hz and set one common speed for the horn
  and the woofer.
- 0.8.0: One Speed Min and one Speed Max knob for both rotors (replacing the four horn and
  woofer speed knobs), and one Mod knob for horn and woofer loudness swing. Env Slope now
  declares its step of 18 to the Box, so each detent moves one zone.
- 0.7.0: Ramp Time is removed (the envelope's attack and release set how gradually the speed
  changes). New Env Slope control with Off, Lin, Log, Exp, Inv Lin, Inv Log and Inv Exp
  response, a 0 to 127 value that steps by 18 per detent on the Box.
- 0.6.0: The rotor speed now follows how loud you play (new envelope with a Sensitivity
  control): quiet runs at Horn Speed and Woofer Speed, loud at Horn Max and Woofer Max.
  The Fast and Bypass controls and the ENC2 click and long-press actions are removed.
- 0.5.0: Horn Max and Woofer Max bring back the fast-speed limits; Fast ramps from the
  normal speeds to them. The horn delay (Doppler) is back, with an adjustable amount. New
  Input Gain at the front. Fast and Bypass are plain 0 to 1 controls again.
- 0.4.1: Fast and Bypass are two-state controls (Normal/Fast, Effect On/Bypassed) on the
  first page with the speeds.
- 0.4.0: One Ramp Time control for both rotors. ENC2 click ramps both rotors to fast and
  back; ENC2 long press switches the effect off and on (new Fast and Bypass controls).
- 0.3.0: The slow/fast speed limits are fixed (horn 0.8 to 6.6 Hz, woofer 0.6 to 6 Hz) and
  the Slow/Fast limit knobs, the Speed toggle and the linked Ramp are replaced by a Speed
  and a Ramp knob for each rotor, with speeds in Hz. The horn delay (Doppler) is removed.
  Loudness changes are worked out at a lower rate, so the effect is several times lighter
  on the CPU.
- 0.2.0: Rebuilt to follow the Rotary Speaker Sim block diagram: 800 Hz and 200 Hz
  Linkwitz-Riley crossovers, AM, tone low-pass and 2 kHz response for one horn
  microphone, and an inverted, amplitude-modulated bass band. The horn-to-microphone
  distance and the off-axis angle follow the app note's geometry (the tone filter follows
  the angle, a sawtooth that makes the cutoff move as a triangle). The Drive control and
  its waveshaper are removed.
- 0.1.0: Initial implementation with independent horn and woofer rotors, Doppler delay,
  tonal modulation, all-pass diffusion, ramped speed changes, mix, balance, and drive.
