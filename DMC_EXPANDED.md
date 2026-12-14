# Dead Man's Catch (expanded)

An **unofficial** expansion of Tim Churches' [Dead Man's Catch](http://timchurches.github.io/Mutated-Mutables/) firmware for Peaks-compatible modules. It adds four new modes and keeps every existing mode.

- **Runs on:** Mutable Instruments Peaks and compatible hardware such as the After Later Audio Pique (4 HP).
- **Tested on:** a Pique. Not yet tested on an original Peaks.
- **Not affiliated with** Mutable Instruments, Tim Churches or After Later Audio.
- **Use at your own risk.** You can always go back by flashing the stock Dead Man's Catch or Peaks update file.

## What's new

| Mode | Bank | What it does |
|---|---|---|
| Random decay envelope | Envelope | Trigger → instant peak → decay, with random decay time and random peak level |
| Range LFO | LFO | LFO with an output window from −8..0 V through ±5 V to 0..+8 V, plus attenuation |
| Range LFO, clocked | LFO | The same, locked to a clock or tap tempo, with ÷4 to ×4 ratios |
| Random (Marbles X-style) | Tap | Random voltage on each trigger, with Marbles-style Steps, Spread and Bias |

Knob descriptions are for Expert mode (all four knobs control one channel).

### Random decay envelope

A trigger jumps to the peak (in about 0.5 ms), then decays. A trigger arriving mid-decay restarts from the current level.

| Knob | Function |
|---|---|
| 1 | **Decay** time, 0.2 ms to 8 s |
| 2 | **Decay random:** each trigger adds a random amount to the decay, up to about a quarter of the decay knob's travel (less near the longest setting) |
| 3 | **Velocity:** peak level, 0 V to +8 V |
| 4 | **Velocity variation:** each trigger adds a random amount to the peak, up to 4 V, limited to the room left below 8 V |

In Twin and Split modes: knob A = Decay, knob B = Velocity, with no randomisation.

### Range LFO and Range LFO, clocked

| Knob | Range LFO | Range LFO, clocked |
|---|---|---|
| 1 | **Freq** | **Ratio** to the clock: ÷4, ÷3, ÷2, ×1, ×2, ×3, ×4 |
| 2 | **Wave:** sine, triangle, ramp, square, staircase, random steps, smooth random | same |
| 3 | **Range:** fully left −8..0 V, noon −5..+5 V, fully right 0..+8 V, moving smoothly in between | same |
| 4 | **Attenuation:** shrinks the swing towards the middle of the range window | same |
| Trig | Restarts the cycle | Clock input; the button works as tap tempo. When dividing, the cycle restarts on every Nth clock |

In Twin and Split modes: knob A = Freq (or Ratio), knob B = Range, with a sine wave and full swing.

### Random (Marbles X-style)

Each trigger (or button press) picks a new random voltage. There is no déjà vu, locking or quantizer: use an external quantizer for pitches.

| Knob | Function |
|---|---|
| 1 | **Steps:** fully left = smooth glides between values; fully right = instant steps. The glide time follows the time between triggers |
| 2 | **Spread:** noon = no randomness (holds the middle of the range). Noon to fully left works like Marbles' Spread: about 10 o'clock gives a bell curve, about 9 o'clock an even spread, fully left values pushed to the extremes. Noon to fully right gives an even spread that widens from nothing to the full range (half width at about 2:30) |
| 3 | **Bias:** tilts the odds towards low (left) or high (right) values |
| 4 | **Range:** same window as the Range LFO |

In Twin and Split modes: knob A = Spread, knob B = Bias, stepped output, range ±5 V.

## Finding the modes: LED patterns

Select a basic mode with short presses of **Function**. Hold **Function** to enter that mode's bank, then short-press to step through it. In a bank, the bank's LED stays lit and the other LEDs flash in the mode's pattern.

LEDs are listed top to bottom: ● solid, ◎ flashing, ○ off.

| Basic | LEDs |
|---|---|
| Envelope | ● ○ ○ ○ |
| LFO | ○ ● ○ ○ |
| Tap | ○ ○ ● ○ |
| Drum | ○ ○ ○ ● |

| Envelope bank | LEDs | LFO bank | LEDs |
|---|---|---|---|
| Double Attack | ● ◎ ○ ○ | Folded Sine FM | ○ ● ◎ ○ |
| Repeating Attack | ● ○ ◎ ○ | Random FM | ◎ ● ◎ ○ |
| Looping Env | ● ○ ○ ◎ | Folded Sine Mods Shape | ○ ● ○ ◎ |
| Randomized AD | ● ◎ ◎ ○ | Random Shape Modulation | ◎ ● ○ ◎ |
| Bouncing Ball | ● ○ ◎ ◎ | Phase Locked Loop Osc | ○ ● ◎ ◎ |
| **Random Decay Env** | ● ◎ ○ ◎ | **Range LFO** | ◎ ● ○ ○ |
| | | **Range LFO Clocked** | ◎ ● ◎ ◎ |

| Tap bank | LEDs | Drum bank | LEDs |
|---|---|---|---|
| Sequencer | ◎ ○ ● ○ | FM Drums | ◎ ○ ○ ● |
| ModSequencer | ○ ◎ ● ○ | Randomized Drums | ○ ○ ◎ ● |
| Pulse Shaper | ○ ○ ● ◎ | Randomized High Hat | ○ ◎ ○ ● |
| Pulse Randomizer | ○ ◎ ● ◎ | | |
| Turing Machine | ◎ ○ ● ◎ | | |
| Byte Beats | ◎ ◎ ● ◎ | | |
| **Random (Marbles X)** | ◎ ◎ ● ○ | | |

## Cheat sheet

| Modes | Knob 1 | Knob 2 | Knob 3 | Knob 4 | Trig |
|---|---|---|---|---|---|
| LFO | Freq | Wave | Wave Vari | Rst Phase | RST |
| Tap LFO | Amplitude | Wave | Wave Vari | Rst Phase | CLK |
| Rand AD | Attack | Decay | Amp Rand | Decay Rand | TRG |
| Bouncing Ball | Gravity | Energy Loss | Init Amp | Init Vel | TRG |
| Rand Decay Env | Decay | Decay Rand | Velocity | Velocity Var | TRG |
| Folded Sine FM | Freq | Wave | FM Freq | FM Depth | RST |
| Random FM | Freq | Wave | Rand Update | Mod Depth | RST |
| Folded Sine Mods | Freq | Wave | Frq WVS LFO | WVS Depth | RST |
| Rand Shape Mod | Freq | Wave | Rand Update | Mod Depth | RST |
| Range LFO | Freq | Wave | Range | Atten | RST |
| Range LFO Clk | Ratio ÷4–×4 | Wave | Range | Atten | CLK |
| Sequencer | Step 1 | Step 2 | Step 3 | Step 4 | TRG |
| ModSequencer | Step 1 (x-1) | Step 2 (x-1) | Step 3 (x-1) | Step 4 (x-1) | TRG |
| Pulse Shaper | Pre-Delay | Gate Time | Delay | # of Repeats | TRG |
| Pulse Randomizer | Trig Prob | Regen Prob | Delay Time | Jitter | TRG |
| Turing Machine | Probability | Volt Range | # of Steps | Clk Div (1-8) | TRG |
| Random (Marbles X) | Steps | Spread | Bias | Range | TRG |

## Installing

Download `dead-mans-catch-expanded-v1.0.wav` from the [Releases](https://github.com/slicetwo/Mutated-Mutables/releases) page.

1. Power off. Hold **Function** and power on. Release it once the module is in update mode: the mode LEDs stay dark and the other LEDs blink quickly.
2. Patch your audio output into the **Trig 1 input**. Play the `.wav` from the start at full volume, with no other sounds, effects or notifications.
3. While receiving, the mode LEDs run in a chasing pattern. It takes about 1½ minutes.
4. When the file ends, the module restarts into the new firmware.
5. If the LEDs start blinking slowly in an alternating pattern, there was an error. Press the **Trig 1 button**, then play the file again from the start, trying a little more or less volume.

The new modes shift the saved position of some existing modes. The first time it starts, the module may come up on a different mode than before: just select yours again.

## Building from source

You need an `arm-none-eabi` GCC toolchain and Python 3 with NumPy. On Debian or Ubuntu:

```sh
sudo apt install gcc-arm-none-eabi libnewlib-arm-none-eabi python3-numpy
git clone --recursive https://github.com/slicetwo/Mutated-Mutables.git
cd Mutated-Mutables
git submodule update --init stmlib stm_audio_bootloader
touch peaks/resources.cc peaks/resources.h   # use the committed tables (the generator is Python 2 only)
make -f peaks/makefile TOOLCHAIN_PATH=/usr/ wav
```

This writes `build/peaks/peaks.bin` and `build/peaks/peaks.wav`, and checks that the `.wav` decodes back to the `.bin`.

The Random mode's distribution tables come from `peaks/tools/make_dist_tables.py`. To regenerate them, run it and paste its output into `peaks/modulations/random_voltage.cc`.

### Desktop test

`peaks/tools/host_test.cc` runs the new modes' code on a computer with simulated knobs and triggers, and prints the output voltages. The build command is at the top of the file.

## Credits

- **Peaks firmware:** Emilie Gillet, Mutable Instruments.
- **Dead Man's Catch:** Tim Churches, with contributions from others in the [Mutated Mutables](https://github.com/timchurches/Mutated-Mutables) repository.
- **Expanded modes:** Zelikovich, 2026. The Random mode is inspired by the X section of Mutable Instruments Marbles.

## Licence and trademarks

The Peaks and Dead Man's Catch code, and the additions here, are MIT-licensed. One header used in the build is GPLv3. See [LICENSE-NOTES.md](LICENSE-NOTES.md) for details.

"Mutable Instruments" is a registered trademark of Mutable Instruments. "Pique" is a product of After Later Audio. Both names are used here only to say what hardware this firmware runs on. This project is not endorsed by either company, or by Tim Churches.
