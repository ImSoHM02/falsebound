# Proposed symbol names

Names that workers proposed for matched units, not yet applied to `config/GYFEA4/symbols.txt`. Renaming a symbol means changing `symbols.txt` and every use in `src/`, `include/`, the PC port, the toolkit and the living docs in one commit. Do it in a batch at a quiet point (few workers in flight), because an in-flight worker that still uses the old `fn_`/`lbl_` name would see relocation-name mismatches in objdiff.

Names are proposals inferred from the code; they can be refined later. Use `snake_case` with a subsystem prefix (`cam_`, `model_`, `gfx_`, `snd_`, `scene_`, ...).

**The entries applied by the batch rename of 2026-10-18 moved to `docs/renamed-symbols.md`** (old name, new name, unit; it also says where a proposal was changed). What is left:

## Not applied yet

| Symbol | Proposed | Why it waits |
|---|---|---|
| `lbl_800EBFE0` | `float_magic_2p52` (8 bytes) | `symbols.txt` sizes it 0x118: the rest is nine path strings from `0x800EBFE8` (`asset_path.c`). Fix the size (and check the split) before naming it. |
| `lbl_801BBC68` | `dbg_x`, `dbg_y` | dtk's 8-byte object is the scene core's two 4-byte statics (`unit_8009C110.c`); needs a split in `symbols.txt` (and their order checked against the code). |
| `lbl_8018C140` / `lbl_8018C144` | `dbg_vx` / `dbg_vy` | `.data` statics of `unit_8009C110.c` (both initialised to 16, so check which is which in the code first). |

## Unit renames

- `unit_80094AD8.c` (screen fade): proposed unit name `game/fade.c` (its own module: own state, own init as the last function, separate from `cam_init` in `game_init`). Renaming the unit means changing `splits.txt`, `configure.py` and the source/header file names together.
- `unit_800A2BA8.c` is the particle-system init (`particle_init`); the evidence favours keeping it as its own unit.
- `unit_8002D674.c` (mission hub scene): proposed unit name `game/hub.c`.

## Prototype notes

- `fn_800ACB0C(style, x, y, w, h, alpha)` and `fn_800ABB84(id, x, y, sx, sy, alpha)` take alpha last (`save.c` declares alpha second; same code only because it passes a constant: unify). `fn_8002CC58`/`fn_8002CBC8` are `(u8* p, u8 limit, u8 step)`.
- `fog_init`, `dvd_loader_init`, `fade_start`, `fade_set_paused` and `fade_set_auto_idle` return `int`; check the local declarations in `sys_init.c` against them.
