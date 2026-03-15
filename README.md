# Pulsar

Pulsar synthesis for the Daisy Patch SM (patch.init()), based on Curtis Roads' technique and Nathan Ho's implementation notes.

A pulsar is a brief windowed sinusoidal burst (pulsaret) followed by silence, repeated at a fundamental frequency. The formant ratio determines the pulsaret duration relative to the period: higher ratio = shorter pulsaret = brighter, buzzier timbre.

## Controls

| Control | Function |
|---------|----------|
| CV_1 (knob) | Pitch (MIDI -12 to 60) |
| CV_2 (knob) | Formant ratio (2x-16x fundamental = brightness) |
| CV_3 (knob) | Envelope shape (Hann window to exponential decay) |
| CV_4 (knob) | Sine cycles per pulsaret (1-4) |
| CV_5 (jack) | V/Oct pitch offset |
| CV_6 (jack) | Formant ratio modulation |
| CV_7 (jack) | Envelope shape modulation |
| CV_8 (jack) | Sine cycles modulation |
| Gate In 1 | Phase reset (rising edge) |
| Audio Out L/R | Pulsar output (mono) |

## Building

Requires [libDaisy](https://github.com/electro-smith/libDaisy) and [DaisySP](https://github.com/electro-smith/DaisySP).

```sh
# Inside DaisyExamples (default paths work automatically)
make

# Standalone (specify library locations)
make LIBDAISY_DIR=/path/to/libDaisy DAISYSP_DIR=/path/to/DaisySP

# Flash via DFU
make program-dfu
```

## License

BSD 3-Clause. See [LICENSE](LICENSE).
