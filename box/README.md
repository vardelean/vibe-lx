# Vibe LX App

<!--
  This README is the project's page in Creator Lab. Resona Lab uploads it with every
  release, so write it for players, not developers (developer notes go in DEVELOPING.md).
  Keep it current: when controls or behaviour change, update "How to use it" and "Controls".
  Comments like this one are not shown on the page.
-->

Turns the Resona Box into a dedicated rotary-speaker pedal. It plays the Vibe LX effect, with
its eight controls in large type on two pages of four. The ENVELOPE control shows its response
by name and as a curve, not as a number.

![Page 1: GAIN, DEPTH, SPD MIN, SPD MAX](images/screen-page1.png)
![Page 2: ENVELOPE, SENS, BALANCE, MIX](images/screen.png)

## How to use it

1. Install the **Vibe LX** effect pack (`org.vard.vibe-lx`) on your Box first. The App
   plays it. Without it the guitar plays dry and the screen says **NO PACK**.
2. Install this App. The Box starts in it.
3. Turn the top encoder (SELECTOR) to pick a control, push it, turn to change the value, and
   push again when done. Press the footswitch to switch the effect on or off.

This App replaces the Box's usual screens. While it is installed there is no preset
browsing, no settings pages and no factory chain (amp, NAM, cab). Installing another App,
such as the factory App, brings them back.

Your settings and the on/off state are saved automatically about a second and a half after
you stop turning. They come back the next time you power on.

USB and Bluetooth audio still play through to the output.

## Controls

| Control | What it does |
| --- | --- |
| SELECTOR (top) turn | Choose a control (amber frame). Going past the fourth one moves to the other page (1: GAIN, DEPTH, SPD MIN, SPD MAX / 2: ENVELOPE, SENS, BALANCE, MIX) |
| SELECTOR push | Start editing the chosen control (its tile darkens to amber and its value turns amber); push again to finish |
| SELECTOR turn while editing | Change the value |
| Footswitch (ENC2) press | Effect on / off (bypass: the guitar plays dry); switches as soon as it goes down |

| On screen | What it does |
| --- | --- |
| GAIN | Input level into the effect, −60 to +24 dB (steps of 0.5 dB) |
| DEPTH | How strongly the horn and bass rotors modulate the sound, 0–100 % |
| SPD MIN | Rotor speed when you play quietly, 0.5–9 Hz |
| SPD MAX | Rotor speed when you play loudly, 0.5–9 Hz |
| ENVELOPE | How your playing level sets the rotor speed: OFF (always SPD MIN), LIN, LOG (speeds up quickly, then flattens), EXP (speeds up slowly, then sharply), and INV LIN / INV LOG / INV EXP (the same curves reversed, so loud playing slows the rotors). The small graph shows the curve: playing level across, rotor speed up. |
| SENS | How loud you need to play to reach SPD MAX, 0–100 % |
| BALANCE | Mix between the bass rotor and the treble horn, 0–100 % |
| MIX | Dry/effect mix, 0–100 % |

The two small squares next to the title show which page you are on. The **IN** and **OUT**
meters show the Box's levels, and the status box shows **ON**, **BYPASS** or **NO PACK**.
In the Resona Lab preview it shows **PREVIEW**: the preview runs the screen and controls,
but the effect itself only plays on the Box.

## Changes

- 0.1.1: Brighter rings and envelope curve: the ring track is visible, the chosen control's ring is bolder, and only bypass dims them. Clearer status: PREVIEW in Resona Lab, and an install hint when the Sound Module is missing.
- 0.1.0: First version.
