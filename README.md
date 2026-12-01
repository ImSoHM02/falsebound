# Yu-Gi-Oh! The Falsebound Kingdom

A decompilation of Yu-Gi-Oh! The Falsebound Kingdom (GameCube, USA). From your own copy of the game, `ninja` rebuilds a
`main.dol` that is byte-identical to the original, and all 233 effect modules (RELs) byte-identical too. Every unit
with code is built from C: each function either matches the original exactly or is functionally equivalent C. The exact
function counts are in the progress section below.

How the game works (systems, file formats, quirks and bugs) is written up on the project's website:
<https://snorl.ax/fbk/>.

This repository does **not** contain any game assets or assembly. An existing copy of the game is required.

Supported version:

- `GYFEA4`: USA. `sys/main.dol` SHA-1 `1fad2150196a99221f9f52bf748eb25b17076825`

A native PC port built on these sources lives in its own repository,
[Yu-Gi-Oh---The-Falsebound-Kingdom-PC](https://github.com/ImSoHM02/Yu-Gi-Oh---The-Falsebound-Kingdom-PC), which carries
this repository as a git submodule. Paths written as `port/...` in some docs name files of that repository.

See [docs/contributing.md](docs/contributing.md) for the project's rules and [docs/recon.md](docs/recon.md) for the
binary layout. [docs/game-engine.md](docs/game-engine.md) is the handbook of the game's engine.
Imported code and community research are credited in [CREDITS.md](CREDITS.md).

## Use of AI

This project was made with heavy use of AI: most of the C, the tools and the docs were written by Claude (Anthropic) working as
coding agents under the maintainer's direction, and the maintainer decides, reviews and tests. Nothing is taken on trust: a
function counts as matched only when objdiff shows it exact with the right relocations and the build itself confirms a
byte-identical `main.dol` and modules, and the code that does not match exactly is checked for equivalence by
`tools/equiv_check.py`, `behav_check.py` and `defuse_check.py`.

## Progress

<!-- progress:start -->
![matched code](docs/progress/badge-code.svg) ![functions](docs/progress/badge-functions.svg) ![linked code](docs/progress/badge-linked.svg) ![matched data](docs/progress/badge-data.svg) ![effect modules](docs/progress/badge-effect.svg)

![Decompilation progress chart](docs/progress/progress.svg)

**main.dol**

| Category | Functions matched | Matched code | Fuzzy match | Linked code |
|---|---:|---:|---:|---:|
| Game code | 1106 / 1112 | 96.50% | 99.93% | 100.00% |
| HSD (sysdolphin) | 518 / 518 | 100.00% | 100.00% | 100.00% |
| Dolphin SDK | 754 / 754 | 100.00% | 100.00% | 100.00% |
| Runtime / MSL / TRK | 272 / 272 | 100.00% | 100.00% | 100.00% |
| Sound driver | 72 / 76 | 94.46% | 99.84% | 100.00% |
| **Total** | 2722 / 2732 | 98.07% | 99.96% | 100.00% |

Linked code includes 10 functions (18,284 bytes) linked as original-code stand-ins (`config/GYFEA4/standins.txt`): their units count as linked, the functions as not matched.

**Effect modules (REL)**

| Modules | Functions matched | Matched code | Fuzzy match | Linked code |
|---|---:|---:|---:|---:|
| 233 modules configured (233 linked) | 3994 / 3997 | 99.76% | 99.99% | 100.00% |

Linked code includes 3 functions (9,980 bytes) linked as original-code stand-ins (`config/GYFEA4/standins.txt`): their units count as linked, the functions as not matched.

*Matched code* counts bytes of functions that match exactly; *fuzzy* is objdiff's partial-match score; *linked* is code in units built from C into the rebuilt binary. Generated locally by `tools/progress_report.py` from the build's objdiff report (`build/GYFEA4/report.json`) on every `ninja`; the output depends only on that report.
<!-- progress:end -->

## Dependencies

- [Python](https://www.python.org/downloads/) 3 (developed with 3.12), on `PATH`.
- [ninja](https://github.com/ninja-build/ninja/releases), on `PATH` (or `pip install ninja`).

On Windows the CodeWarrior compilers run natively. On Linux and macOS, [wibo](https://github.com/decompals/wibo)
is downloaded and used automatically.

The build downloads decomp-toolkit, objdiff-cli, binutils and the compilers into `build/` on first use.

## Building

- Clone the repository:

  ```sh
  git clone https://github.com/ImSoHM02/falsebound.git
  cd falsebound
  ```

- Put your game files in `orig/GYFEA4`. Either:
  - copy your disc image there (ISO/GCM, RVZ, WIA, WBFS, CISO, NFS, GCZ, TGC). `main.dol` is extracted on the first
    build and the image can be deleted afterwards, or
  - extract the disc and place the DOL at `orig/GYFEA4/sys/main.dol`.

- Configure:

  ```sh
  python configure.py
  ```

- Build. This ends with the hash check against `config/GYFEA4/build.sha1`:

  ```sh
  ninja
  ```

  A successful build prints `build/GYFEA4/main.dol: OK`.

- Show progress:

  ```sh
  ninja progress
  ```

## Diffing

Once the initial build succeeds, an `objdiff.json` should exist in the project root. Download the latest release from
[encounter/objdiff](https://github.com/encounter/objdiff) and set the project directory to this repository.

## Layout

- `configure.py`: build configuration (compiler flags, per-object status, progress categories).
- `config/GYFEA4/`: dtk `config.yml`, `symbols.txt`, `splits.txt` and `build.sha1`.
- `tools/`: build helpers from the [dtk-template](https://github.com/encounter/dtk-template), plus the decomp
  checkers and `progress_report.py`.
- `docs/progress/`: the generated chart and badges shown above (regenerated by `ninja`).
- `orig/`, `build/`: gitignored. Original game files and build output.

## Licence

No licence has been chosen yet: all rights reserved. The credits for imported code, libraries and community research are in CREDITS.md.
