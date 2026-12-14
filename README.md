# ToneDeff: dial-up modem handshakes

The sound of getting online, from 300 bit/s to 56k: eleven complete modem
calls, each as audio with a log of what happened, plus the C program that
made them.

Every call was **generated in software by
[libv90modem](https://github.com/v9x-labs/libv90modem)**, not recorded from a
real modem on a real phone line. Two instances of the library, one calling and
one answering, were joined back to back on a simulated 4-wire line, and every
sample that crossed the line was written to audio. In each call the modems
reached data mode and a line of text crossed both ways. No tone was made by
hand.

**Just want to listen?** Open any `mp3` link below.

**Free to share and reuse.** The recordings and documentation are CC BY 4.0; the
generator code is GPL-2.0-only. See [Licence](#licence).

## Contents

- [The recordings](#the-recordings)
- [Repository layout](#repository-layout)
- [Files in each recording folder](#files-in-each-recording-folder)
- [Folder by folder](#folder-by-folder)
- [Top-level files](#top-level-files)
- [The generator](#the-generator)
- [What is not here, and why](#what-is-not-here-and-why)
- [Licence](#licence)
- [Provenance](#provenance)

## The recordings

| folder | standard and speed | CONNECT at | length | files |
|---|---|---|---|---|
| [`01_0300_bell103/`](01_0300_bell103) | Bell 103, 300 bit/s | 5.7 s | 8.0 s | [mp3](01_0300_bell103/bell103_300.mp3) · [wav](01_0300_bell103/bell103_300.wav) · [stereo](01_0300_bell103/bell103_300.stereo.wav) · [log](01_0300_bell103/bell103_300.log) |
| [`02_0300_v21/`](02_0300_v21) | ITU-T V.21, 300 bit/s | 5.7 s | 8.0 s | [mp3](02_0300_v21/v21_300.mp3) · [wav](02_0300_v21/v21_300.wav) · [stereo](02_0300_v21/v21_300.stereo.wav) · [log](02_0300_v21/v21_300.log) |
| [`03_1200_bell212a/`](03_1200_bell212a) | Bell 212A, 1200 bit/s | 1.5 s | 3.2 s | [mp3](03_1200_bell212a/bell212a_1200.mp3) · [wav](03_1200_bell212a/bell212a_1200.wav) · [stereo](03_1200_bell212a/bell212a_1200.stereo.wav) · [log](03_1200_bell212a/bell212a_1200.log) |
| [`04_1200_v22/`](04_1200_v22) | ITU-T V.22, 1200 bit/s | 7.3 s | 9.0 s | [mp3](04_1200_v22/v22_1200.mp3) · [wav](04_1200_v22/v22_1200.wav) · [stereo](04_1200_v22/v22_1200.stereo.wav) · [log](04_1200_v22/v22_1200.log) |
| [`05_2400_v22bis/`](05_2400_v22bis) | ITU-T V.22bis, 2400 bit/s | 6.9 s | 8.6 s | [mp3](05_2400_v22bis/v22bis_2400.mp3) · [wav](05_2400_v22bis/v22bis_2400.wav) · [stereo](05_2400_v22bis/v22bis_2400.stereo.wav) · [log](05_2400_v22bis/v22bis_2400.log) |
| [`06_9600_v32/`](06_9600_v32) | ITU-T V.32, 9600 bit/s | 7.2 s | 8.7 s | [mp3](06_9600_v32/v32_9600.mp3) · [wav](06_9600_v32/v32_9600.wav) · [stereo](06_9600_v32/v32_9600.stereo.wav) · [log](06_9600_v32/v32_9600.log) |
| [`07_14400_v32bis/`](07_14400_v32bis) | ITU-T V.32bis, 14400 bit/s | 7.2 s | 8.7 s | [mp3](07_14400_v32bis/v32bis_14400.mp3) · [wav](07_14400_v32bis/v32bis_14400.wav) · [stereo](07_14400_v32bis/v32bis_14400.stereo.wav) · [log](07_14400_v32bis/v32bis_14400.log) |
| [`08_28800_v34/`](08_28800_v34) | ITU-T V.34, 28800 bit/s | 8.4 s | 10.2 s | [mp3](08_28800_v34/v34_28800.mp3) · [wav](08_28800_v34/v34_28800.wav) · [stereo](08_28800_v34/v34_28800.stereo.wav) · [log](08_28800_v34/v34_28800.log) |
| [`09_31200_v34/`](09_31200_v34) | ITU-T V.34, 31200 bit/s | 8.4 s | 10.2 s | [mp3](09_31200_v34/v34_31200.mp3) · [wav](09_31200_v34/v34_31200.wav) · [stereo](09_31200_v34/v34_31200.stereo.wav) · [log](09_31200_v34/v34_31200.log) |
| [`10_56k_v90/`](10_56k_v90) | ITU-T V.90, 52000 down / 31200 up | 9.7 s | 11.9 s | [mp3](10_56k_v90/v90_52000down_31200up.mp3) · [wav](10_56k_v90/v90_52000down_31200up.wav) · [stereo](10_56k_v90/v90_52000down_31200up.stereo.wav) · [log](10_56k_v90/v90_52000down_31200up.log) |
| [`11_56k_v92/`](11_56k_v92) | ITU-T V.92, 52000 down / 38666 up | 12.6 s | 14.4 s | [mp3](11_56k_v92/v92_52000down_38666up.mp3) · [wav](11_56k_v92/v92_52000down_38666up.wav) · [stereo](11_56k_v92/v92_52000down_38666up.stereo.wav) · [log](11_56k_v92/v92_52000down_38666up.log) |

"CONNECT at" is when both ends had connected. Folder names are
`NN_SPEED_STANDARD`, numbered from slowest to fastest.

## Repository layout

```
.
├── README.md            this guide
├── index.csv            machine-readable index of every recording
├── LICENSE              GPL-2.0 text, for the generator code
├── LICENSE-CC-BY-4.0.txt   CC BY 4.0 text, for recordings and docs
├── .gitignore           keeps build output and macOS clutter out of git
├── 01_0300_bell103/     one folder per call, each holding four files:
│   ├── bell103_300.mp3          quick-listen copy
│   ├── bell103_300.wav          mono mix
│   ├── bell103_300.stereo.wav   caller left, answerer right
│   └── bell103_300.log          what happened in the call
├── 02_0300_v21/ ... 11_56k_v92/    same four-file pattern
└── generator/
    ├── gen_handshake.c  the program that makes the calls
    └── build.sh         fetches the library, builds, renders every profile
```

## Files in each recording folder

`NAME` is the standard plus the speed, for example `v22bis_2400`.

| file | format | use it for |
|---|---|---|
| `NAME.mp3` | mono, 8000 Hz, 64 kbit/s | Quick listening. Made from the mono mix. |
| `NAME.wav` | mono, 8000 Hz, 16-bit PCM | Both modems mixed: what a speaker on the line would carry. Use this for playback in a project. |
| `NAME.stereo.wav` | stereo, 8000 Hz, 16-bit PCM | Left is the calling modem, right is the answering modem. Use this to hear or analyse who sends what. |
| `NAME.log` | plain text | The run: settings, CONNECT times and rates, the data check. |

Each recording starts about when the call is answered and runs through CONNECT,
about 1.5 s of data, and the cleardown where the modulation has one (V.34, V.90,
V.92). Gain is fixed for every file (the line's linear samples x4 in stereo, the
sum x2 in the mix), so levels compare across files.

### Reading a log

From `05_2400_v22bis/v22bis_2400.log`:

```
caller modulations 0x2 options 0x0; answerer modulations 0x2 options 0x8000; rate ceiling 0; legacy -1
  6.811 s  answerer CONNECT 2400/2400 V.22bis (no V.8)
  6.930 s  caller   CONNECT 2400/2400 V.22bis (no V.8)
  6.930 s  data moving both ways
  7.053 s  caller got "hello from the answerer"; answerer got "hello from the caller"
  8.553 s  caller hangs up (no cleardown in V.22bis)
data verified both ways; line time 8.55 s
```

- **Times** are seconds from the start of the recording, so you can seek to them.
- **`CONNECT a/b`** is that modem's transmit/receive rate in bit/s. In V.90 and
  V.92 the two differ, and the caller's and answerer's lines mirror each other.
- **`modulations`** is a bit mask of the standards that end was allowed to use.
- **`options 0x8000`** means the answerer skipped V.8 (`V90M_OPT_NO_V8`).
- **`rate ceiling`** is a forced maximum in bit/s; 0 means none.
- **`legacy`** is the library's code for a forced older standard; -1 means none.
- **`peak sample`** is the loudest sample on the line, before the file's gain.

## Folder by folder

V.8 is the negotiation step later modems use to agree on a standard; its answer
tone, ANSam, is a modulated form of the plain 2100 Hz one. The pre-V.34 calls
here answer without V.8, as modems of that time did. V.34 and later need it.

### `01_0300_bell103/`: Bell 103, 300 bit/s

The original American 300-baud sound: FSK, two tones per direction. No V.8. A 2100 Hz answer tone, then the 2225 Hz Bell carrier; the caller answers on 1270 Hz.

- `bell103_300.mp3`: quick-listen copy of the mono mix
- `bell103_300.wav`: both modems mixed
- `bell103_300.stereo.wav`: caller left, answerer right
- `bell103_300.log`: settings, timings and data check for this call

### `02_0300_v21/`: ITU-T V.21, 300 bit/s

The international 300 bit/s FSK standard. No V.8; plain 2100 Hz answer tone (ANS).

- `v21_300.mp3`: quick-listen copy of the mono mix
- `v21_300.wav`: both modems mixed
- `v21_300.stereo.wav`: caller left, answerer right
- `v21_300.log`: settings, timings and data check for this call

### `03_1200_bell212a/`: Bell 212A, 1200 bit/s

The American 1200 bit/s standard, and the shortest call here. 2225 Hz Bell answer tone from the start.

- `bell212a_1200.mp3`: quick-listen copy of the mono mix
- `bell212a_1200.wav`: both modems mixed
- `bell212a_1200.stereo.wav`: caller left, answerer right
- `bell212a_1200.log`: settings, timings and data check for this call

### `04_1200_v22/`: ITU-T V.22, 1200 bit/s

The international 1200 bit/s standard, held to plain V.22 so it does not step up to V.22bis. Plain ANS.

- `v22_1200.mp3`: quick-listen copy of the mono mix
- `v22_1200.wav`: both modems mixed
- `v22_1200.stereo.wav`: caller left, answerer right
- `v22_1200.log`: settings, timings and data check for this call

### `05_2400_v22bis/`: ITU-T V.22bis, 2400 bit/s

The 2400 bit/s successor to V.22. Plain ANS.

- `v22bis_2400.mp3`: quick-listen copy of the mono mix
- `v22bis_2400.wav`: both modems mixed
- `v22bis_2400.stereo.wav`: caller left, answerer right
- `v22bis_2400.log`: settings, timings and data check for this call

### `06_9600_v32/`: ITU-T V.32, 9600 bit/s

V.32 forced (no bis), with a 9600 ceiling. Plain ANS.

- `v32_9600.mp3`: quick-listen copy of the mono mix
- `v32_9600.wav`: both modems mixed
- `v32_9600.stereo.wav`: caller left, answerer right
- `v32_9600.log`: settings, timings and data check for this call

### `07_14400_v32bis/`: ITU-T V.32bis, 14400 bit/s

The same start-up family as V.32, at 14400. Plain ANS.

- `v32bis_14400.mp3`: quick-listen copy of the mono mix
- `v32bis_14400.wav`: both modems mixed
- `v32bis_14400.stereo.wav`: caller left, answerer right
- `v32bis_14400.log`: settings, timings and data check for this call

### `08_28800_v34/`: ITU-T V.34, 28800 bit/s

V.8 negotiation (ANSam), then V.34 training, with a 28800 rate ceiling. Ends with a proper cleardown.

- `v34_28800.mp3`: quick-listen copy of the mono mix
- `v34_28800.wav`: both modems mixed
- `v34_28800.stereo.wav`: caller left, answerer right
- `v34_28800.log`: settings, timings and data check for this call

### `09_31200_v34/`: ITU-T V.34, 31200 bit/s

The same call with no ceiling; the library chose 31200. Its log names the profile `v34_33600`, meaning "up to 33600".

- `v34_31200.mp3`: quick-listen copy of the mono mix
- `v34_31200.wav`: both modems mixed
- `v34_31200.stereo.wav`: caller left, answerer right
- `v34_31200.log`: settings, timings and data check for this call

### `10_56k_v90/`: ITU-T V.90, 52000 down / 31200 up

56k-class: PCM downstream, V.34 upstream. V.8 start.

- `v90_52000down_31200up.mp3`: quick-listen copy of the mono mix
- `v90_52000down_31200up.wav`: both modems mixed
- `v90_52000down_31200up.stereo.wav`: caller left, answerer right
- `v90_52000down_31200up.log`: settings, timings and data check for this call

### `11_56k_v92/`: ITU-T V.92, 52000 down / 38666 up

56k-class with PCM in both directions. V.8 start, and the longest call here.

- `v92_52000down_38666up.mp3`: quick-listen copy of the mono mix
- `v92_52000down_38666up.wav`: both modems mixed
- `v92_52000down_38666up.stereo.wav`: caller left, answerer right
- `v92_52000down_38666up.log`: settings, timings and data check for this call

## Top-level files

**`README.md`** is this guide.

**`index.csv`** has one row per recording, for scripts and players:

| column | meaning |
|---|---|
| `folder` | folder name |
| `file_base` | file name without its extension; add `.wav`, `.stereo.wav`, `.mp3` or `.log` |
| `speed_bps` | speed as text; V.90 and V.92 read like `52000 down / 31200 up` |
| `standard` | modem standard |
| `start` | how the call starts: V.8, or which answer tone |
| `connect_s` | seconds until both ends had connected |
| `length_s` | length of the recording in seconds |
| `generated_with` | library version and commit |
| `settings` | modulations and options given to each end |
| `data_check` | result of the two-way text check |

**`LICENSE`** is the GPL-2.0 text, covering `generator/`.

**`LICENSE-CC-BY-4.0.txt`** is the CC BY 4.0 text, covering everything else.

**`.gitignore`** excludes `.DS_Store` and what `build.sh` leaves in `generator/`.

## The generator

**`generator/gen_handshake.c`** is a single-file C99 program using only
libv90modem's public API, based on the library's `examples/call_loop.c`. It:

1. looks up a named profile in its `profiles[]` table;
2. creates a calling and an answering modem and feeds each one's output to the
   other, one sample at a time at 8000 Hz;
3. sends a line of text each way once data is moving, and checks both arrive;
4. waits 1.5 s, then clears down or hangs up;
5. writes `OUTBASE.wav` and `OUTBASE.stereo.wav`, and prints the log.

It exits 0 only if the text crossed both ways. To add a call, add a row to
`profiles[]`.

**`generator/build.sh`** clones libv90modem, checks out the pinned commit,
builds it, compiles `gen_handshake`, and renders every profile. It needs `git`,
`make`, a C compiler and a network connection:

```sh
cd generator
sh build.sh
```

Or, once it is built, run one profile:

```sh
./gen_handshake v22bis my_call > my_call.log
```

Things to know:

- Output lands in `generator/` under **profile names**, not the published names:
  `v22bis.wav`, not `v22bis_2400.wav`. Profile `v34_33600` is the source of
  `v34_31200`. The published files were renamed and sorted into folders.
- It does **not** make the MP3s; they were encoded separately from the mono mix.
- Delete `generator/libv90modem/` before running the script again, or the clone
  step stops it.
- The published files were built on Linux (gcc, `-O2`).

Profiles: `bell103`, `v21`, `bell212a`, `v22`, `v22bis`, `v32`, `v32bis`,
`v34_28800`, `v34_33600`, `v90`, `v92`.

## What is not here, and why

- **33600 bit/s V.34.** On this line the library's own rate rule stops at 31200.
  Its test suite reaches 33600 only through internal hooks the public API does
  not offer. The start-up sounds the same; only the rate bits differ.
- **A true 56000 bit/s download.** The library's V.90 and V.92 picked 52000 down
  on this line. Real 56k modems also topped out below 56000 in practice.
- **x2 and K56flex**, the 1997 56k standards. libv90modem implements only the
  answering, server side of both. Its callers for them are internal test peers
  that its author says "do not prove x2", so they were not used.
- **Dial tone, dialling and ringing.** The library starts when the call is
  answered, so each recording does too.
- **Line character.** The simulated line has no echo, noise or loss, so these
  sound cleaner than a real telephone call.

## Licence

Everything here may be freely copied, changed and redistributed, including
commercially, under these terms:

| what | licence | in short |
|---|---|---|
| Recordings, logs, `index.csv`, `README.md` | [CC BY 4.0](LICENSE-CC-BY-4.0.txt) | Use and share them for any purpose; give credit, link the licence and say if you changed anything. |
| `generator/` | [GPL-2.0-only](LICENSE) | Use and share it; if you distribute it or a modified version, do so under GPL-2.0 with source. |

The generator is GPL-2.0-only because it links, and is based on an example from,
libv90modem, which is GPL-2.0-only.

Suggested credit:

> "ToneDeff dial-up modem handshakes" by diverdale,
> https://github.com/diverdale/tonedeff, CC BY 4.0. Generated with libv90modem.

## Provenance

- **Library:** libv90modem 0.9.1, commit
  `b1db83aaf6cf2ec4bc6a47c816aa6b5c7908a39c`, GPL-2.0-only, unmodified. It is
  downloaded by `build.sh`, not included here.
- **Content credentials:** the WAV and MP3 files carry an embedded C2PA block
  saying that Claude provided the file and may have created or modified it. The
  audio samples are unaffected.
- **Generated:** 2026-12-14.
