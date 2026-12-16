# Vibe LX: Rotary Speaker for RESONA BOX

![Vibe LX](dsp/images/cover.png)

A rotary speaker (Leslie-style) Sound Module and a dedicated Box App for the RESONA BOX.

The Sound Module models a turning treble horn and a rotating bass baffle. It uses an 800 Hz
crossover, Doppler delay, amplitude modulation and a directional tone filter on the horn,
and a 200 Hz split for the bass rotor. The rotor speed follows how hard you play, through
seven envelope curves. The Box App turns the RESONA BOX into a dedicated Vibe LX pedal: two
pages of four large controls, the envelope curves shown by name, and the footswitch for
on/off.

![The Vibe LX App running on the RESONA BOX](box/images/screen.png)

## Repository Structure

```
dsp/      Sound Module (org.vard.vibe-lx): the rotary speaker effect
box/      Box App (org.vard.vibe-lx-app): the dedicated Vibe LX pedal UI
LICENSE
```

See [dsp/README.md](dsp/README.md) for the effect's controls and
[box/README.md](box/README.md) for the App's controls.

## Building from Source

```sh
cd dsp
resona-lab build .
resona-lab check .
resona-lab pack build .        # -> dsp/build/org-vard-vibe-lx.rpk

cd ../box
resona-lab app build .         # -> box/build/org-vard-vibe-lx-app.rpk
```

Install the Sound Module (`org-vard-vibe-lx.rpk`) on the Box first, then the App
(`org-vard-vibe-lx-app.rpk`). The App plays the Sound Module and does not contain it.

Requires LIVTRA Creator Lab with the Resona SDK 1.0.0 (Platform API 1, RBX1 target).

## Credits

These works inspired this effect:

- Clifford A. Henricksen, "Unearthing the Mysteries of the Leslie Cabinet":
  http://www.theatreorgans.com/hammond/faq/mystery/mystery.html
- Ross Penniman, "A Rotary Speaker Modeling Plug-In"
- Ryan Brennan, "Rotary Loudspeaker Effect"

Thanks to them for sharing their work.

## License

GPL-3.0. See [LICENSE](LICENSE). Built against the Resona SDK (GPL-3.0).
