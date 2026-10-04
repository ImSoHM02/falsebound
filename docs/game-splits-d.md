# Game code region D: translation-unit split

Region D is `.text` `0x8008F5A8`-`0x800D7C10` (962 functions, 0x48668 bytes), between HSD's `psappsrt.c` and the SDK's `OSSerial.c`. It is split into 25 units, all `NonMatching` in `configure.py` (`game_d` list) and `config/GYFEA4/splits.txt`. Names are provisional; `unit_XXXXXXXX` means no clear evidence for a name (the number is the unit's first function). The build still prints `main.dol: OK`.

The game code has no small data, so every unit owns `.text` and, where it has any, `.rodata`, `.data` and `.bss` (never `.sdata`, `.sbss` or `.sdata2`).

## Units

| # | Unit | .text | Fns | Bytes | .rodata | .data | .bss | Start boundary |
|---|---|---|---|---|---|---|---|---|
| 1 | game/sys_init.c | 8008F5A8-8008F8D4 | 9 | 0x32C | 800EBE78-800EBE80 | - | 801B7468-801B7478 | region start |
| 2 | game/asset_path.c | 8008F8D4-80090BC4 | 18 | 0x12F0 | 800EBE80-800EC100 | 8018AD90-8018AE98 | 801B7478-801B74A0 | Low |
| 3 | game/text.c | 80090BC4-80091BF4 | 22 | 0x1030 | 800EC100-800EC288 | - | 801B74A0-801B7500 | High |
| 4 | game/dvd_file.c | 80091BF4-80092A08 | 24 | 0xE14 | 800EC288-800EC298 | - | 801B7500-801B99E8 | Medium |
| 5 | game/pad.c | 80092A08-80093064 | 22 | 0x65C | - | - | 801B99E8-801B9AF0 | Medium |
| 6 | game/camera.c | 80093064-80094AD8 | 42 | 0x1A74 | 800EC298-800EC430 | 8018AE98-8018AEA0 | 801B9AF0-801BA990 | Medium |
| 7 | game/unit_80094AD8.c | 80094AD8-80094F68 | 10 | 0x490 | 800EC430-800EC440 | - | 801BA990-801BA9A8 | Medium |
| 8 | game/model.c | 80094F68-8009C110 | 125 | 0x71A8 | 800EC440-800EC640 | 8018AEA0-8018C140 | 801BA9A8-801BBC68 | High |
| 9 | game/unit_8009C110.c | 8009C110-8009F10C | 54 | 0x2FFC | 800EC640-800EC928 | 8018C140-8018C338 | 801BBC68-801BBD38 | High |
| 10 | game/gxstate.c | 8009F10C-800A1FB8 | 84 | 0x2EAC | 800EC928-800ECA08 | 8018C338-8018C340 | 801BBD38-801BC098 | High |
| 11 | game/math.c | 800A1FB8-800A2BA8 | 19 | 0xBF0 | 800ECA08-800ECAA0 | - | - | High |
| 12 | game/unit_800A2BA8.c | 800A2BA8-800A2C24 | 1 | 0x7C | - | - | 801BC098-801BC6B8 | Low |
| 13 | game/light.c | 800A2C24-800A4CB0 | 29 | 0x208C | 80158F40-80159100 | 8018C340-8018C380 | 801BC6B8-801BCA00 | Medium |
| 14 | game/fog.c | 800A4CB0-800A4F74 | 6 | 0x2C4 | 80159100-80159118 | - | 801BCA00-801BCA80 | Medium |
| 15 | game/card_data.c | 800A4F74-800A8684 | 81 | 0x3710 | 80159118-80179210 | 8018C380-8018C3E8 | 801BCA80-801BF220 | High |
| 16 | game/effect_module.c | 800A8684-800A99F4 | 24 | 0x1370 | 80179210-80179260 | - | 801BF220-801BF3E8 | Medium |
| 17 | game/unit_800A99F4.c | 800A99F4-800A9AB8 | 1 | 0xC4 | 80179260-8017A288 | - | - | Low |
| 18 | game/unit_800A9AB8.c | 800A9AB8-800ACDB8 | 31 | 0x3300 | 8017A288-8017A6C0 | - | 801BF3E8-801BF6F0 | High |
| 19 | game/effect.c | 800ACDB8-800C204C | 173 | 0x15294 | 8017A6C0-8017A9E8 | 8018C3E8-8018C950 | 801BF6F0-801BFC00 | Low |
| 20 | game/unit_800C204C.c | 800C204C-800CA3C4 | 62 | 0x8378 | 8017A9E8-8017ACE8 | 8018C950-8018CBA0 | 801BFC00-801C1060 | High |
| 21 | game/sound_if.c | 800CA3C4-800CAF74 | 22 | 0xBB0 | 8017ACE8-8017AD20 | 8018CBA0-8018CBB0 | 801C1060-801D1078 | Medium |
| 22 | game/thp.c | 800CAF74-800CCF1C | 29 | 0x1FA8 | 8017AD20-8017AD78 | 8018CBB0-8018CCE8 | 801D1078-801D1080 | High |
| 23 | game/unit_800CCF1C.c | 800CCF1C-800CFFBC | 14 | 0x30A0 | 8017AD78-801810B8 | 8018CCE8-8018CD40 | 801D1080-801D10B8 | Medium |
| 24 | game/unit_800CFFBC.c | 800CFFBC-800D380C | 40 | 0x3850 | 801810B8-80181338 | 8018CD40-8018CE48 | 801D10B8-801D1290 | High |
| 25 | game/save.c | 800D380C-800D7C10 | 20 | 0x4404 | 80181338-80181438 | - | - | Medium |

"Start boundary" is the confidence that the cut before the unit's first function is real and exactly there (24 internal cuts: 10 High, 10 Medium, 4 Low, counting the cut at 429 as Low and the one at 430 as Medium). Data windows follow the text assignment: a monotone assignment of every `.rodata`/`.data`/`.bss` object to the unit that references it, with each anchored unit's `.rodata` forced to start at its anchor. All data boundaries are 8-byte aligned.

## What each unit is (evidence)

| Unit | Evidence |
|---|---|
| sys_init | `game_init` (calls `HSD_InitComponent`, `CARDInit`, `GXSetMisc`, then each subsystem init), interrupt-guarded `HSD_Free`/`HSD_MemAlloc` wrappers, `OSGetArenaLo`/`OSSetArenaLo` reserve that stores the base in the global `game_arena_base` (read by 45 functions). |
| asset_path | `Texture/0_system/sys%03d.tpl` ... `Texture/BASE.MRG` string table and its jump table (function `0x8009005C`, `snprintf`), `UNKNOWN`, heap-like bss `801B7478` (7 users). |
| text | Anchor `800EC100`; `vsnprintf`, Shift-JIS lookup table. Its text arrays (`800ECAA0`, `800F157C`) are defined elsewhere (see "Data left in auto splits"). |
| dvd_file | `DVD:`/`USB:` strings used by functions 49 and 68, `DVDConvertPathToEntrynum`/`DVDFastOpen`/`DVDReadAsyncPrio`, `OSCreateThread`, bss `801B7500` (0x24E8, 16 users). |
| pad | Wrappers over `HSD_PadCopyStatus` and `HSD_PadLibData` (tiny 0x1C-byte accessors in groups of four), `HSD_PadInit` at the end, bss `801B99E8`. |
| camera | Anchor `800EC298`; `HSD_CObj*` wrappers. |
| unit_80094AD8 | 640x480 rect array at `800EC430`, bss `801BA990` (7 users). Delimited by the init functions at 136 and 146. |
| model | Anchor `800EC440`; bss `801BBBC8` (66 users, 147..271); `custom_class_library`, `custom_hsd_mobj0/1`, `Model/BATTLE%02d.MRG`, `Model/LOCAL%02d.MRG`; JObj/AObj wrappers. |
| unit_8009C110 | Anchor `800EC640`; bss `801BBC70` (39 users); five `.data` tables whose handlers pair with region A functions (`fn_8002F1D8`/`fn_800240F0`, ...); VI/render glue. |
| gxstate | Anchor `800EC928`; GX state-cache wrappers (`GXSetZMode`, `GXSetBlendMode`, ... with one byte flag each in bss `801BBD38`). |
| math | Anchor `800ECA08`; `PSMTX*`/`PSVEC*` wrappers, `sinf`/`cosf`/`sqrtf`/`atan2f`. |
| unit_800A2BA8 | One function: zeroes bss `801BC098` (0x620), `psInitParticle`/`psInitGenerator`/`psInitAppSRT`, particle callbacks. |
| light | Anchor `80158F40`; `HSD_LObj*` and `HSD_Shadow*` wrappers, `shadow.h` assert. |
| fog | `HSD_FogSet`/`HSD_FogLoadDesc`; its own object at `80159100` lies before `card_data`'s anchor, so it cannot belong to `card_data`. |
| card_data | Anchor `80159118`; bss `801BCA80` (0x27A0, 46 users, 465..545); item/spell name strings (`Legendary Sword` ... `Cocoon of Evolution`) and pointer tables; many 0x10-byte getters. |
| effect_module | bss `801BF220` (20 users), `OSLink`/`OSUnlink`/`ICInvalidateRange`, `effect/%c_MODULE.MRG`, `effect/org`. |
| unit_800A99F4 | One function: fast sine with a 4 KB float table at `80179280`. |
| unit_800A9AB8 | Anchor `8017A288`; vsnprintf/MTX/draw helpers. The signed int-to-float magic double at `80179270` repeats at `8017A688`, which forces a cut between 570 and 571. |
| effect | Anchor `8017A6C0`; bss `801BF7E0` (0x420, 141 users, 609..774); particle/effect functions full of `HSD_Rand`. |
| unit_800C204C | Anchor `8017A9E8`; bss `801BFC00` (0x1460); calls the region A pair `fn_800293D0`/`fn_80026D88` (also called from `effect`). |
| sound_if | bss `801C1060` (0x10018, 20 users); one wrapper per sound-driver entry (`fn_800DAF34`, `fn_800DAFB0`, `fn_800DB23C`, ...). |
| thp | Anchor `8017AD20` (`Movi...` table), `THP` string, AI DMA callbacks, bss `801D1078`. |
| unit_800CCF1C | Anchor `8017AD78`; 14 functions including a 0x136C one. |
| unit_800CFFBC | Anchor `801810B8`; bss `801D10B8` (25 users, 902..940). |
| save | Anchor `80181338` (`Yu-G...` header strings); `CARD*` wrappers; every caller of `fn_8002B7EC` is in 942..961. |

## Method

Everything here is derived from the disassembly dtk already produced plus a tracer that follows `lis`/`addi` base registers inside each function (kept in the worktree's `build/`, not committed).

1. **Pools are unit-local.** Float literals, strings and templates live in `.rodata` in first-use order and are not shared between units (`-str readonly,reuse`, no small data). A pool entry used by two functions puts both in one unit. The same literal (for example the signed int-to-float magic double) appearing twice forces a cut between its two users.
2. **Pool anchors.** From region A's finding: a function that uses 3 or more objects of one section reaches them through one base register at the unit's own `.rodata` start. Fifteen anchors in D (`800EC100`, `800EC298`, `800EC440`, `800EC640`, `800EC928`, `800ECA08`, `80158F40`, `80159118`, `8017A288`, `8017A6C0`, `8017A9E8`, `8017AD20`, `8017AD78`, `801810B8`, `80181338`) are 15 unit starts. Rodata read below an anchor belongs to an earlier unit, which pins most cuts to one position.
3. **Multi-referenced data objects are unit-local.** On HSD, where the unit boundaries are known, objects used by 2 or more functions crossed a unit boundary in only 6 of about 250 cases, and treating their spans as unbreakable removes 76% of candidate cut positions while blocking 1 of 39 real boundaries. In D the only crossings are the text arrays, `game_arena_base` (`801B7468`), the `8018AD90` global and two tables read by `unit_800CFFBC`.
4. **Cohesion segmentation for the rest.** Among the 61 positions left, a dynamic program maximizes call, data and adjacency affinity inside segments. It was calibrated on HSD (F1 0.79, precision 0.81, recall 0.77 for the 40 known units) and run with the same parameters.
5. **`game_init` calls each subsystem's init function, and most units end with theirs** (functions 8, 26, 48, 72, 94, 136, 146, 271, 325, 458, 464, 545, 569, 858). Used as supporting evidence for several Medium cuts.

Checks on the final partition: the first-use order of the 360 pool literals is monotone inside their units except for 5; 90 address-of-function references and 565 data-to-function pointers are all within one unit; the only cross-unit data reads are the five listed in item 3.

## Uncertain boundaries and alternatives

- **9** (`sys_init` | `asset_path`): only init-function placement supports the cut. May be one 27-function unit.
- **49, 73, 95**: `dvd_file`, `pad` and `camera` are separated by no hard evidence except that the 22 tiny pad functions (73..94, no data except bss `801B99E8`) could belong to `camera` (the anchor window allows the camera unit to start anywhere from 73 to 95) and `dvd_file`/`text` could merge.
- **137, 147**: at least one cut exists in 137..147; `unit_80094AD8` could belong to `camera` (call from 141 to 95) or to `model`.
- **429 and 430**: a cut exists at 429 or 430; the one-function unit `unit_800A2BA8` could belong to `math` (as its last function) or to `light`.
- **459**: `fog` could be the tail of `light`.
- **546, 570**: `effect_module` could absorb 570, and `card_data` could absorb `effect_module`.
- **602**: the `unit_800A9AB8` | `effect` cut can be anywhere in 599..607. 602 was chosen because 602..608 form one family (same three callees) and 599..601 mirror 594..596.
- **837**: `sound_if` could be the tail of `unit_800C204C` (the rodata anchors allow it).
- **887/888 and 942/943**: single functions at the junction (887 calls from 886; 942 calls `fn_8002B7EC` like the save code) were placed by contiguity and calls.
- Big units are not subdivided: `effect` (173 functions), `model` (125), `gxstate` (84), `card_data` (81), `unit_800C204C` (62) are each tied together by objects and anchors, so any further split would invent an anchor the binary does not have.

## Data left in auto splits

- `.rodata` `800ECAA0`-`80158F40` (0x6C4A0 bytes): message index (`800ECAA0`, 0x4ADC), text blob (`800F157C`, 16-bit codes, about 350 KB), a struct of buffer pointers (`80148EBC`) and two 32 KB zero buffers (`80148F40`, `80150F40`). Only `text` (functions 28, 30, 31, 48 and 45) reads them, through `addi` of their own addresses, so they are defined in another unit that sits between `math` (ends `800ECAA0`) and `light` (starts `80158F40`). It is either a data-only unit or the tail of `math`/`unit_800A2BA8`; no function evidence decides.
- `.rodata` from `80181438` (`%s%s`, `/sd_strm/`, `str.pac`, `/sd_intr/`, `grp.pac`, ...) is the sound driver's, not `save`'s. `save` ends there; the sound split owns the rest.
- `unit_800CCF1C`'s rodata window includes the pointer table `8017AFE8` (0x60D0) and `8017AF80`, which only `unit_800CFFBC` reads. The anchor logic says they are defined in `unit_800CCF1C`; treat as cross-unit data if matching disagrees.

## Compiler flags

- `-str readonly,reuse` (strings in `.rodata`, interleaved with float literals in first-use order). Reproduced with test compiles; it matches the `cflags_game` update on main.
- `-inline`: the evidence points away from `auto`. 49 calls go by `bl` to leaf functions of 0x28 bytes or less (mostly 0x10-byte getters) defined earlier in the same unit, and a test compile shows GC/1.3.2 `-inline auto` inlines such functions while `-inline noauto` keeps the `bl`. So `-inline noauto` (or `off`) fits better than `auto` for the game code. **Settled (2026-10-04): `-inline off`**, confirmed by the matched `pad.c` and `sys_init.c` and by the out-of-line SDK `static inline` GX vertex writers in `gxstate.c` and `thp.c` (see the last addendum of `docs/compiler-id.md`).
- No `.sdata`/`.sbss`/`.sdata2` in D confirms `-sdata 0 -sdata2 0`.
- Zero-initialized (`= 0`) statics are laid out in `.bss` before the uninitialized ones, in declaration order; uninitialized ones follow in first-use order (test compile). The `0x801B7468`/`801B746C` order in `sys_init` follows from this.

## Symbols

`config/GYFEA4/symbols.txt` renames: `fn_8008F5FC` to `game_init`, `fn_8008F7F8` to `game_free`, `fn_8008F83C` to `game_alloc`, `fn_8008F88C` to `game_arena_reserve`, `lbl_801B7468` to `game_arena_base`. Nothing was marked `scope:local`.
