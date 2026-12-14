# Licence notes for Dead Man's Catch (expanded)

This is a plain-language summary. Each source file's own header is what applies.

## Peaks firmware code (STM32): MIT

Emilie Gillet's Peaks firmware, Tim Churches' Dead Man's Catch changes and the expanded modes are all under the MIT licence. Their copyright and permission notices are at the top of each file. The new files are:

- `peaks/modulations/range_window.h`
- `peaks/modulations/range_lfo.h`, `range_lfo.cc`
- `peaks/modulations/random_voltage.h`, `random_voltage.cc`
- `peaks/modulations/random_decay_envelope.h`, `random_decay_envelope.cc`
- `peaks/tools/*`

They are Copyright 2026 Zelikovich, under the same MIT terms. `peaks/tools/fsk_encode.py` is a Python 3 port of Mutable Instruments' `stm_audio_bootloader` encoder (MIT, Emilie Gillet). Changed files carry a "Further modifications" line in their headers, and the exact changes are in this repository's git history.

## One GPLv3 header in the firmware build

`stmlib/ui/event_queue.h` (Copyright Emilie Gillet) is licensed under the GNU GPL version 3, and Peaks' `ui.h` includes it. This is also true of the stock Peaks and Dead Man's Catch firmware.

Because GPLv3 code is compiled in, the firmware binary (`.bin` / `.wav`) is distributed together with its complete source code: this repository. Anyone who redistributes the binary should do the same, and keep all licence notices.

## Other code in this repository

Mutable Instruments' AVR projects in this repository are GPLv3, and the STMicroelectronics files under `stmlib/third_party` carry their own licences. None of these AVR projects are part of the Peaks firmware build.

## Hardware and trademarks

- Mutable Instruments hardware designs are licensed CC-BY-SA 3.0.
- "Mutable Instruments" is a registered trademark. Mutable's guidelines ask that derivative works not use the name, so this firmware has its own name and mentions Peaks only to describe compatibility.
- "Pique" is a product of After Later Audio, mentioned only to describe compatibility.
