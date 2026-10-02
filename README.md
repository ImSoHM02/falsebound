Yu-Gi-Oh! The Falsebound Kingdom
=================================

A work-in-progress decompilation of Yu-Gi-Oh! The Falsebound Kingdom (GameCube), the basis for a native PC port.
See `CLAUDE.md` for project goals and `docs/recon.md` for the binary layout.

This repository does **not** contain any game assets or assembly whatsoever. An existing copy of the game is required.

Supported versions:

- `GYFEA4`: USA. `sys/main.dol` SHA-1 `1fad2150196a99221f9f52bf748eb25b17076825`

Status: scaffold only. Nothing is decompiled yet. `ninja` links dtk's split objects back into a `main.dol` that is
byte-identical to the original.

Dependencies
============

- [Python](https://www.python.org/downloads/) 3 (developed with 3.12), on `PATH`.
- [ninja](https://github.com/ninja-build/ninja/releases), on `PATH` (or `pip install ninja`).

On Windows the CodeWarrior compilers run natively. On Linux and macOS, [wibo](https://github.com/decompals/wibo)
is downloaded and used automatically.

The build downloads decomp-toolkit, objdiff-cli, binutils and the compilers into `build/` on first use.

Building
========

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

Diffing
=======

Once the initial build succeeds, an `objdiff.json` should exist in the project root. Download the latest release from
[encounter/objdiff](https://github.com/encounter/objdiff) and set the project directory to this repository.

Layout
======

- `configure.py`: build configuration (compiler flags, per-object status, progress categories).
- `config/GYFEA4/`: dtk `config.yml`, `symbols.txt`, `splits.txt` and `build.sha1`.
- `tools/`: build helpers from the [dtk-template](https://github.com/encounter/dtk-template).
- `orig/`, `build/`: gitignored. Original game files and build output.
