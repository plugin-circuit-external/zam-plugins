# zam-plugins

A WCLAP port of [zam-plugins](https://github.com/zamaudio/zam-plugins) by Damien Zammit. It is not an official build. Every plugin is a
bundle of its own: ZamComp, ZamCompX2, ZamGate, ZamGateX2, ZaMaximX2, ZamGEQ31, ZamPhono, ZamEcho, ZamDelay, ZamTube, ZamAutoSat, ZamEQ2,
ZamDynamicEQ, ZamGrains, ZaMultiComp and ZaMultiCompX2.

It is made from the newest commit, b4dd63e of December 2026, not from release 4.5 of the same version number: in the release ZamTube,
ZamEcho and the knee of the compressors are broken. Licence: GPL-2.0-or-later.

Build: `git submodule update --init dpf`, in `dpf` the same for `dgl/src/pugl-upstream`, then `scripts/build-port.sh ../zam-plugins zamcomp`
in `circuit-forge`, or another name in lower case.

## Left out

- ZamVerb and ZamHeadX2: their impulse responses and head recordings have no known origin, and they do nothing without them.
- ZamNoise: what it does depends on the host's block size, blocks above 8192 samples overflow, and two instances share their memory.
- ZamChild670, ZamPiano, ZamSFZ and ZamSynth: the original's own Makefile doesn't build them.

## What was compared

`module.wasm` was compared with the original's engine, built natively with the same maths library: default, random and moving settings at
44.1 to 192 kHz, Echo and Delay also with a tempo. 13 plugins are identical, and ZamEQ2 is as long as its high shelf is below half the sample
rate. ZamPhono differs by less than -100 dB when cutting a record. ZamTube differs by -63 to -90 dB with default settings at 44.1 and 48 kHz,
and by up to -30 dB at 192 kHz (see below): two builds of the original, with and without the compiler option `-ffast-math` that it uses,
differ from each other just as much. The editors have the original's pictures, except for the two named below.

## What was repaired

- A sample that is no number, or a very loud one, stayed in filters and delay lines for good. Such samples count as 0, and inputs and outputs end
  at 40 dBFS. With a feedback of 100 % ZamDelay and ZamEcho still never fade out, as in the original. With a high feedback they can need more
  than 6 seconds to get over broken input; restarting the plugin clears them at once.
- ZamEcho and ZamDelay read outside of their memory at slow tempos, and a host without a tempo made the delay time infinite. ZamDelay's
  longest time, 8 seconds, now fits at 192 kHz too.
- ZamGrains with short loops and many grains divided by zero.
- ZamPhono's filters for cutting records could grow without end from rounding.
- ZamTube's tone stack was calculated in `float` and became unstable with some settings from 88.2 kHz on, until nothing but silence or noise
  came out. It is calculated in `double` now, and a tube stage that breaks down starts again.
- A program or a switch of ZamDynamicEQ cleared filters and delay lines while the audio thread was using them. `plugins/ZamRestart.hpp`
  leaves that to the audio thread. Loading a state does it too, since it loads a program first.
- ZamPhono, ZamGEQ31, ZamDelay, ZamTube, ZamGrains, ZaMultiComp and ZaMultiCompX2 read a parameter once to calculate with it and again to
  remember it. A value that arrived in between was never noticed: the knob was right, the sound wasn't. They read it once now, and loading
  a program no longer writes what ZamTube remembers.
- A click on the lit band switch of ZamDynamicEQ turned its light off, but the band stayed on.
- Filters above half the sample rate (ZamDelay's low-pass, ZamEQ2's high shelf) stop just below it.

## What was changed

- **Two pictures are new**, because nobody says where the old ones are from: the record player in ZamPhono (it was a photo of a branded one)
  and the cassette in ZamAutoSat. `artwork/draw.py` draws them.
- The curves, dots and knobs were drawn with `glBegin`, which OpenGL ES doesn't have. `widgets/ZamPaint.hpp` draws them with DPF's NanoVG, all of a
  picture in one frame. Curves are smooth instead of in steps of whole pixels.
- ZamGrains reports its three positions 30 times a second, not with every block: slow pages couldn't keep up with them.
- The original's `.github/workflows/build.yml` is gone.

## What doesn't work, as in the original

- The programs can't be chosen in the editor, and CLAP hosts don't get them from DPF.
- The names of amplifiers in ZamTube are those of the original. This port has nothing to do with their makers.
- Some knobs of ZamComp, ZamCompX2 and ZamDynamicEQ go further than their parameter: attack ends at 100 ms, not 200, and trim of the first two
  starts at 0 dB, not -30. ZamEQ2's master slider goes to 12 dB, its parameter to 10. Its input gain has no control in the editor.
- ZamAutoSat has no controls. It folds back what is louder than full scale.
- The curve ZamDynamicEQ shows and its knee use the ratio of the straight line.
- Plugins in mono (without X2) have one channel. ZaMaximX2 and the X2 versions are stereo. A sidechain is an extra input.

Not tested: the page in a native host, touch.
