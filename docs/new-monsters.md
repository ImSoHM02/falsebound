# Adding new monsters to the PC port: audit and plan

Status: audit of 2026-10-08 (base commit `f8f8aa1`; its line numbers are of that tree). **Phase 1 implemented on 2026-10-16**
(steps 1 to 7 of section 9, user decision of 2026-10-16: ids stay 8-bit, `MONSTER_NONE` is 0xFF on the PC build only): section 11
lists what the game code got and every site; the PC-side layer (mod format, saves, tests) is described in the port's mods documentation
("Mods, stage 3"). Every claim of the audit cites a `file:line` or a measurement taken from the user's own disc files
(`orig/GYFEA4/files`, read only); a statement taken from an older doc and not re-checked says so. Goal (`docs/contributing.md`): add
monsters to the PC version without replacing existing ones.

## 1. Summary

**There is no monster list to append to.** A monster is an 8-bit id that indexes about a dozen fixed-size tables and files.
Two values are reserved: `0xBB` (`MONSTER_NONE`, "empty slot") and `0xFF` (empty byte in ranking and script data).

* **Ids.** 187 table entries (`0..0xBA`). Only `0..0xB0` (177) are roster monsters (the per-player roster has 0xB1 entries).
  `0xB1..0xBA` are model-only entries: `0xB4..0xB6` are the second forms of the three monsters `0xA1..0xA3` (summon,
  battle.c:6562-6566, and the roster alias in card_data.c:27), `0xB8..0xBA` are the three title models (card numbers
  0x37A/0x37B/0x37C, title.c:40); all ten draw the pictures of `0xA1..0xA3` (card numbers 0x372..0x37C are remapped
  to 0x360..0x362, asset_path.c:330-358). All ten are variants of the three Egyptian God monsters `0xA1..0xA3` (Obelisk the Tormentor, Slifer the Sky Dragon, The Winged Dragon of Ra): their name messages (`id + 0xB7`) decode to Obelisk/Slifer/Ra for `0xB1..0xB3`, `0xB4..0xB6` and `0xB8..0xBA`, and to Ra for `0xB7`; `0xB1..0xB3` and `0xB7` are referenced nowhere: no game code, none of the 51 event scripts (`evt_commands`, model load command kind 0) and none of the 56 mission scripts (opcodes 35, 36, 41, 43; only Obelisk `0xA1` in Y22 and Slifer `0xA2` in S21 appear, as enemies) name them or their card numbers 0x372..0x374, 0x379. They carry the title models' placeholder stats (9999 HP, 0 ATK/DEF, size 200, no special attack) and archive sizes like the title models (0x38000..0x5B000 bytes, 1,267..1,752 relocations, against 0x65000..0x7E000 and 3,602..5,180 for the battle models). Swapped into the title screen (`title.c:40`, local experiment) `0xB1..0xB3` are not in the title camera's view and `0xB7` shows only a small part at the bottom centre, so they are posed for another camera. Answered 2026-10-15 with a model viewer: `0xB1..0xB3` are appearance cut-scene animations of the three Gods (the same meshes and textures as `0xA1..0xA3`, one animation of 330, 200 and 120 frames) and `0xB7` is Ra's golden sphere splitting open (one 740-frame animation); see `docs/game-engine.md` 4.2. None of them is arena scenery (arena and stage scenery comes from `Model/BATTLE%02d.MRG`/`LOCAL%02d.MRG` through the placements of `scene_def.h`, not from monster ids). Every stored id is a `u8` (`Formation`, `ArmySlotMonster`,
  `RankEntry`, `UnitSetupMonster`, `CardMenu.list`, the picture registry key, script operands of opcodes 36 and 41).
  **Hard limit with 8-bit ids: 68 new ids (`0xBB..0xFE`), and only if `MONSTER_NONE` moves from `0xBB` to `0xFF` on the PC
  build. More needs 16-bit ids (section 7.4).**
* **The card number is the key for assets, not the id.** `model_load(slot, card)` loads a model and
  `asset_load(1, id, card)` a picture; both convert the card number back to a table index with `monster_from_card_number` (first
  match). The table `monster_card_numbers` is `u16[0xBC]`. Consequently a new monster with the *same card number as an existing
  one* borrows that monster's model and picture with no file work.
* **Fixed-size files** (measured): `Model/MONSTER.MRG` is exactly 187 records of 0x80000 bytes (the largest model is 518,035
  bytes, 98.8% of the cap). `Texture/PICTURE.MRG` is 0xBC members of 0x1240 bytes (96x96 CMPR TPL). `sd_intr/SECTL.MRG` is
  0xF800 bytes = 248 cue slots (187 monsters, then 61 items). `sd_intr/grp.pac` has a 192-entry bank table of which 189 are
  used (bank 0 = UI, `1..0xBB` = monster id + 1, `0xBC` = common) and the driver indexes it without a bound.
  `effect/B_MODULE.MRG` has 183 slots (monster ids `0..0xB6`), `Z_MODULE.MRG` 311 (50 valid).
* **Text is packed by formula** into the DOL's message table (4,791 messages): name = `id + 0xB7`, trait names =
  `id * 3 + i + 0x321`, special names `id + 0x1AB` / `id + 0x266`, descriptions `id + 0x690` / `id + 0x747`. The
  blocks are adjacent (the name block ends where the marshal names begin), so a new id would read another block's text.
  25 call sites build these ids.
* **Save.** The saved payload is the pointer-free head of `GameData` (`0x114C` bytes, `game_get_save_payload` rounds to `0x1160`).
  Per-monster data: `player.roster[0xB1]` (`MonsterRoster`, 0x14 bytes each = 0xDD4), the ids in `formation[10]` (3 bytes
  each) and in `ranking[5]` (3 bytes each). The opponent side is rebuilt per battle and is not saved. Saves are PC-native
  (user decision 2026-10-08) so the roster array may grow, but ids must stay stable between sessions (section 7.5).
* **Where monsters come from today:** start units (`start_units`), script opcode 35 in `*.lsc` (a `u16` id), challenge mode
  (`challenge_roster_init` owns every monster whose `slot_mask` bit 2 is set), and the card menu's fusion (`cmenu_fusion_rules`, 7 rules).
  No shop and no battle reward gives monsters: shops sell skill cards (`MapNode.shop[3]` is `u8` SkillDef ids, map_types.h:669)
  and a won mission pays gold plus three skill ids (map.c:1868-1900).

**Counts (details in sections 3 to 6).** 51 classified rows: 13 class (a), 26 class (b), 6 class (c), 5 class (d), 1 not
applicable (no bit arrays exist). Editing work (section 8): about 110 source lines in 11 decomp files, 93 of them
literal-to-macro substitutions that are byte-identical on the GameCube build, 16 real `#ifdef TARGET_PC` blocks. Not
mechanical: the sound path (banks, cue slots) waits for the audio backend, and per-monster visual effects stay stubs until the
REL modules are decompiled.

**Smallest first step (section 9):** one test monster at id `0xBB`, cloned from an existing definition with the *same card
number* (model, picture and borrowed sound bank come for free), granted through challenge mode, shown in the card menu and
fielded in a battle.

## 2. How a monster id flows through the game (verified)

```
monster id (u8)
 |- MonsterDef            monster_defs[id]    monster_def_get (card_data.c:278), monster_slot_mask_bit (:225), monster_get_size (:262)
 |- card number (u16)     monster_card_numbers[id]    monster_card_number (:179); inverse monster_from_card_number (:193, scans 0xBC entries, first match)
 |    |- model            model_load(slot, card): index = monster_from_card_number(card); Model/MONSTER.MRG at index << 19, 0x80000 bytes
 |    |                   (model.c:383-431; `index >= 0xBB` releases the slot, :419); slot.model_index = index (model.c:401)
 |    '- picture          asset_load(1, sub = id, card): index = monster_from_card_number(card); PICTURE.MRG at index * 0x1240
 |                        (asset_path.c:325-370; `index > 0xBB` returns 0, :364); registry key (kind 1, sub = id, u8)
 |- text                  text_get_message(max, out, id + 0xB7 ...)   formulas in 3.3
 |- sound                 battle: battle_mon_load_sounds (battle.c:3967): group = mon + side*3 + 1; bank = id + 1 (snd_set_group_bank);
 |                        cue slot = id (snd_get_cues(0, id): battle.c:4001, event.c:1002)
 |- effect modules        kind 0 = B_MODULE slot id: effect_module_load(0, id, 2, 0), effect_start_simple(0, id, ...) (battle.c:848,867,2771,2781)
 |                        kind 1 = Z_MODULE slot MonsterDef.fxm.w.fx_module (12 bits, 0xFFF none): battle.c:999-1363
 |- roster record         GameData.player.roster[id] / opponent.roster[id]   roster_get (:845); alias 0xB4..0xB6 -> 0xA1..0xA3
 '- formations / armies   Formation.monster[3] (u8); ArmySlotMonster.id (u8), MONSTER_NONE when empty
```

Two consequences that shape the design:

1. `monster_from_card_number` returns the first table entry with that card number, so duplicate card numbers are harmless for lookups.
   The code compares loaded-model ids with `monster_card_number(id)` (battle.c:2518,2705; unit_8009C110.c:1364; card_menu.c:1399),
   which stays consistent.
2. `ModelSlot.model_index` (s16, model.h:152) is the id of the first table entry with the loaded card number; size and
   animation-set gates read *that* entry's `MonsterDef` (`monster_get_size(m->model_index)` model.c:2873,2948;
   `monster_slot_mask_bit(m->model_index, bit)` model.c:1949-1955). A borrowed model keeps the donor's size and sets.

## 3. Tables, files and arrays keyed by monster id or card number (items 1, 2, 4)

Classes: (a) data a PC loader can extend with no decomp edit (once the groundwork exists), (b) small edit (macro or
`#ifdef TARGET_PC`), (c) larger work or touches matched code, (d) asset or content work. One letter per row; where phase 2
(16-bit ids) changes the class, the note says so.

### 3.1 Tables in the DOL

| Row | Table | Element, size | Defined / read | How the index is bounded | Class |
|---|---|---|---|---|---|
| T01 | `MonsterDef` table `monster_defs` | `MonsterDef` 0x3A x 0xBB (0x2A5E) | defined card_tables.c:3604 (`const`); read only through `monster_def_get` (card_data.c:278), `monster_slot_mask_bit` (:225), `monster_get_size` (:262); no other reader (grep) | `id < MONSTER_COUNT` in each getter (NULL, -1 or 0 otherwise) | b |
| T02 | card number `monster_card_numbers` | `u16[0xBC]` (docs say 0xBB; the table and the scan use 0xBC) | card_tables.c:4427; `monster_card_number` (:179, 9999 if bad), `monster_from_card_number` (:193) | `id < MONSTER_COUNT`; entry 0xBB is 0x378 (blank card); `card >= 9999` is "none" | b |
| T03 | `roster` of `PlayerData` / `OpponentData` | `MonsterRoster[0xB1]`, 0x14 each (0xDD4) | save.h:46,54; accessors in card_data.c: `roster_get` :845, `roster_set_formation` :1160, `roster_get_formation` :1184, `monster_set_seen` :1204, `monster_is_seen` :1225, `monster_set_owned` :1289, `monster_is_owned` :1313 | `id < ROSTER_COUNT` after `ROSTER_ALIAS` (:27) | b |
| T04 | `Formation.monster[3]` | `u8` x3, 10 per side | marshal.h:52; written by `formation_set` (:788), which clamps `>= ROSTER_COUNT` to `MONSTER_NONE` (:798-811) | `ROSTER_COUNT` | b (c in phase 2) |
| T05 | `CardMenu.stats`, `CardMenu.list` | `MonsterStats[0xB1]` (0x1A each, 0x11FA at offset 0), `u8[0xB1]` at 0x1378 | card_menu.h:54,59; indexed by id with no bound at card_menu.c:1110,1547-1680,2959-2976 and by raw offset `id*0x1A + 8/0xA/0xC` at :2962,2966,2970 | none: an id `>= 0xB1` writes into `text`/`rect`/`mode` (struct is 0x1460 bytes) | b |
| T06 | card-menu grid scroll | rows `0..0x37` (55), 3 columns | card_menu.c:562,606 (`0x37`), :2457 (`/ 55.0f`) | 0x37 = 59 rows (0xB1 / 3) - 4 visible | b |
| T07 | battle combos | `battle_combo_pair[9][3]`, `battle_combo_trio[3][4]`, `u8` ids | battle.c:93-103; `battle_pair_combo` / `battle_side_combo` (:3912-3960) | table length | b |
| T08 | fusion rules | `cmenu_fusion_rules[7][3]` `u16` {monster, skill, result} | card_menu.c:33; `fn_800C7C78` :1248, `fn_800C798C` :1316 | 7 | b |
| T09 | skill eligibility by id | literals `0xA7..0xA9`, `0x67`, `0x54` | card_menu.c:1219,1224,1229 (`fn_800C7C78`, SkillDef `target_mode` 9..11) | n/a: names original monsters | a |
| T10 | start units | `UnitSetup[3][10]` `start_units` (0x11 each) | card_data_missions.inc; `start_unit_give` :1473, `challenge_roster_init` :1518, `game_next_hero_setup` :1587, `game_data_init` :1638 | 10 | b |
| T11 | enemy armies | `MissionDef` 22+21+10 (0x8E each, 8 `UnitSetup`) via `mission_defs` | card_data_missions.inc; `mission_setup_enemy` :1401 | `mission_counts[story]` | b |
| T12 | debug duels | `BattleSetup[2][10]` `debug_duels` | card_data.h:33; `debug_duel_setup` :1333 | 7 / 10 | a |
| T13 | special id ranges | `0xA1..0xA3`, `0xB4..0xB6` | battle.c:3753,3756,4247,4343,6562-6566,6655-6656; card_data.c:27 | n/a | a |

### 3.2 Files on the disc (verified by measurement) and the port's mirrors

| Row | File | Layout | Key | Limit | Class |
|---|---|---|---|---|---|
| T14 | `Model/MONSTER.MRG` | 187 records x 0x80000 (98,041,856 bytes); each starts with its size word (min 174,931, max 518,035); HSD archive with public symbol `scene_data` | `index << 19`, `index = monster_from_card_number(card)` | `index >= 0xBB` releases the slot (model.c:419); buffer stride 0x80000, 20 monster slots (model.c:411) | b |
| T15 | `Texture/PICTURE.MRG` | 0xBC members x 0x1240 (878,336 bytes), 96x96 CMPR TPL, member 0xBB = blank | `index * 0x1240`; the preload callback registers subs `0..0xB0` from members `0..0xB0` and sub 0xB1 from member 0xBB (asset_path.c:516-527) | `index > 0xBB` returns 0 (asset_path.c:364) | b |
| T16 | message table `text_msg_index` + blob `text_bank` | `u32[4791]` (0x4ADC) + `u16` blob (0x57940); a message is a run of glyph codes; references carry a 14-bit index (text.h) | message index `int`; HUD rows store `u16` (hud.h:41); 0x8000 marks an unused row | none: `text_get_message` (text.c:176) trusts the index | a |
| T17 | `sd_intr/SECTL.MRG` | 0xF800 = 248 slots x 0x100 (64 cues of 4 bytes); `0..0xBA` monsters, `0xBB..0xF7` items | slot = id (`snd_get_cues`, sound_if.c:166) | `index < SND_SLOT_MONSTER_COUNT` (0xBB, sound_if.c:176,210); memory is `cues[256][64]` (sound_if.h:54), monsters + 0x3D items + 8 etc = 256 exactly | b |
| T18 | `sd_intr/grp.pac` | header `u32[192]` read as 0x300 bytes (`sd_grp_header[0xC0]`, sd_init.cpp:166, sd_loader.cpp:82), entries 0..188 used; 60,596,544 bytes | bank = id + 1 (battle.c:3977, event.c:333); common bank 0xBC (sound_if.c:308, unit_8009C110.c:555) | `sd_group_load_bank` reads `sd_grp_header[bank]` unbounded (sd_group.cpp:530): bank `>= 0xC0` is an out-of-bounds read, id 0xBB maps onto the common bank | c |
| T19 | `effect/B_MODULE.MRG` | 183 slots x 0x8000 (5,996,544 bytes), all valid REL | slot = monster id (kind 0); ids `0xB7..0xBA` have none | offset `id << 15` (effect_module.c:414-421); the PC host stubs every module (effect_module_host.c:56-60) | a |
| T20 | `effect/Z_MODULE.MRG` | 311 slots, 50 valid | slot = `fx_module` (12 bits) of `MonsterDef` / `SkillDef` | `0xFFF` = none | a |
| T21 | asset registry | `AssetEntry` list keyed (kind, sub: `u8`); pictures: sub = monster id | | `sub >= 0xFF` is rejected (asset_path.c:159,251,636,658); `ASSET_ANY` = 0xFF | a |
| T22 | model slot pool | 40 `ModelSlot`; monster slots 0..19; map unit models in slots `i*8+j` | slot index, not id | independent of the monster count | a |
| T23 | port mirrors | asset_host.c:207-210 (picture preload, members `0..0xB0` + 0xB1 at `0xD54C0`), port_selftest_model.c:184-192, port_selftest_tpl.c:277-294, port_debug_models.c:87 | | `index < 0xBB`, `0xB1` | b |

### 3.3 Text blocks keyed by monster id (formulas in code)

| Row | Text | Formula | Range for ids `0..0xBA` | Call sites (function, line) | Class |
|---|---|---|---|---|---|
| T24 | monster name | `id + 0xB7` | `0xB7..0x171` (marshal names `0x172 + marshal` follow) | `battle_draw_mon_result` battle.c:7258; `map_draw_monster_status` map.c:7438; `map_draw_event_popup` :6301 (popup value); `map_draw_base_menu` :9476; `hud_draw_unit_monster` hud.c:1717; `cmenu_draw_monster_grid` card_menu.c:2428; `fn_800C4BF4` :2511 (7) | b |
| T25 | trait name (3 per monster) | `id * 3 + i + 0x321` | `0x321..0x551` | `map_draw_monster_status` :7449; `map_draw_info_box` :8215; `hud_draw_unit_monster` hud.c:1755; `cmenu_monster_msgs` card_menu.c:3411 (4) | b |
| T26 | trait description | `kind + 0x7FE` (by trait kind) | `0x7FE..` | map.c:8217; card_menu.c:3410 | a |
| T27 | special 1 / passive: name, description | `id + 0x1AB`, `id + 0x690` | `0x1AB..0x265`, `0x690..0x74A` | battle.c:7886; map.c:7478,8238,8240; hud.c:1779; card_menu.c:3418,3419 (7) | b |
| T28 | special 2: name, description | `id + 0x266`, `id + 0x747` | `0x266..0x320`, `0x747..0x801` | battle.c:7912; map.c:7485,8255,8257; hud.c:1786; card_menu.c:3423,3424 (7) | b |

The description blocks are laid out for ids `0..0xB6`: `0x690 + 0xB7 = 0x747` and `0x747 + 0xB7 = 0x7FE`, so ids
`0xB7..0xBA` would already read the next block (consistent with `B_MODULE.MRG` stopping at 183). There is **no per-monster
flavour text**: the card menu shows the name, three trait names and the special names.

## 4. Baked-in counts, id ranges, widths (items 2 and 3)

Every grep hit for `0xBB`, `0xB1`, `0xB4`..`0xB6`, `0xBC`, `187`, `177` and the macros (`MONSTER_COUNT` 0xBB, `ROSTER_COUNT`
0xB1, `MONSTER_NONE` 0xBB) in `src/game`, `src/sound`, `include/game` was classified. Hits that are colours, HUD offsets,
`0xBB8`, string bytes and similar are not listed.

| Row | Meaning | Sites | Class |
|---|---|---|---|
| L01 | "slot holds a roster monster": `id < 0xB1` (13) | map.c:677,679,681 (`map_enter`), 4622,4624,4626 (`map_spawn_units`), 4735,4739,4743,4762,4766,4770,4784 (`map_units_upkeep`) | b |
| L02 | "slot is not empty": `id != 0xBB` (7) and `id < 0xBB` (5 + 7) | map.c:1467,1496,2049 (`map_script_step` opcodes 20, 21, 42), 2992,3001,3010 (`map_input`), 5775 (`map_cannon_update`), 5822, 5846, 8208, 8229, 8757; battle.c:2343,2517,2770,2780,2794,2810,8002 | b |
| L03 | writes of the sentinel `0xBB` | map.c:1853,1856,1859 (opcode 36), 1970,1986,2002 (opcode 41 turns the script byte `0xFF` into `0xBB`); unit_8009C110.c:484,518 (`formation_set(0, i, 0x39, 0xBB, 0xBB, 0xBB)`) | b |
| L04 | `MONSTER_NONE` by name (no edit if its value changes) | map.c:7001,7153,7436-7541 (14); hud.c:1553,1558,1563,1586,1597,1716 (6); hub.c:683,686,689,780,781; battle.c:7779; card_menu.c:520,2883; card_data.c (13) | a |
| L05 | `ROSTER_COUNT` as a bound (value change only) | card_menu.c:132,311,1145,1286,1367,1421,2126,2215,2449,2510,3288,3298; unit_8009C110.c:1234,1363; card_data.c (8 accessors, :741, 8 loops) | a |
| L06 | blank picture sub (`ROSTER_COUNT` in loose mode, literal `0xB1` in archive mode) and the none-picture skip | card_menu.c:314 (`asset_load(1, i, 0x378)` after the loop), :3040 (`id = ROSTER_COUNT`); asset_path.c:518,526; hud.c:1962 | b |
| L07 | `MONSTER_COUNT` bounds | card_data.c:183,201,227,266,280; sound_if.c:176,210; model.c:419; asset_path.c:364 | b |
| L08 | common sound bank `0xBC` | sound_if.c:308; unit_8009C110.c:555 | a |
| L09 | card-grid scroll limits | card_menu.c:562,606,2457 | b |
| L10 | loops over all monsters | card_data.c:1357,1431,1531,1543,1546,1577,1631,1675; card_menu.c:132,311,1367; unit_8009C110.c scene preload (:1234,1363); port asset_host.c:207 | b |
| L11 | bit arrays sized for the monster count | **none found.** The only bit array is `CardMenu.skill_seen[8]` (skills). "Seen" and "owned" are two bits of each `MonsterRoster` (flag6, flag7). | - |
| L12 | menus that page through monsters | one: the card-menu grid (`cmenu_draw_monster_grid`), 3 columns x 4 rows, `list[]` sorted by `qsort` with 9 comparators `cmenu_comparators` (`cmenu_cmp_affinity`..`cmenu_cmp_keys`; keys unkA, unkB, class, level, hp, atk, def, energy, affinity; unowned sort last at `0x7FFFFFFF`) | b |
| L13 | the "none" card number 9999 / `MODEL_ID_NONE` 0x270F | scene_def.h:26; card_data.c:183,196; asset_path.c:326 | a |

### 4.1 Id widths and sentinels

| Place | Width | Empty / invalid | Evidence |
|---|---|---|---|
| `Formation.monster[3]` | `u8` | `MONSTER_NONE` 0xBB | marshal.h:52, card_data.c:798-811 |
| `ArmySlotMonster.id` | `u8` (one pad byte follows at 0x23) | 0xBB | marshal.h:86 |
| `UnitSetupMonster.id` | `u8` | entries of a unit with `marshal >= MARSHAL_COUNT` are unused | marshal.h:125 |
| `RankEntry.monster[].id` | `u8` | `0xFF` | save.h:32, card_data.c:73-83 |
| `CardMenu.list[]` | `u8` | none | card_menu.h:59 |
| asset registry `sub` | `u8` | `0xFF` = none / wildcard | asset_path.c:159,251,636,658 |
| `ModelSlot.model_id`, `.model_index` | `s16` | `0x270F` / table result `0xBB` | model.h:151-152 |
| card number | `u16` | 9999 | card_data.c:179-191 |
| `MapPopup.value` | `u16` | - | map.c:1833 |
| `EffectModule.id`, `SndIfState.group_bank[]` | `u16` | `0xFFFF` | effect_module.h:61, sound_if.h:55 |
| script operands (port/src/script_layout.c) | op 35 `w2` give monster (u16, :66); op 43 `w2` load model (u16, :84); op 36 `b3` remove monster (u8, :68); op 41 `b7`,`b12`,`b17` enemy squad monsters (u8, `0xFF` = none, :78) | | script_layout.c |
| function parameters | `int` | `-1` = "unchanged" in `formation_set`; `-1` = bad in `roster_get_formation` / `monster_slot_mask_bit` / `monster_get_radius` | card_data.h |

Sentinels in use: `0xBB` (formations, army slots), `0xFF` (ranking, script data; opcode 41 converts it, map.c:1970),
`-1`, `9999`. **`0` is a valid id**: monster 0 has card number 0 (first entry of T02) and is a member of the combo
`{0x00, 0xAC, 0xAD}` (battle.c:99-103).

### 4.2 Hazards that appear when the count grows (not bugs today)

* `challenge_roster_init` (card_data.c:1546-1548): `if (monster_slot_mask_bit(i, 2)) monster_set_owned(0, i, 1);` treats the getter's `-1` ("bad id") as
  true. The loop stops at `ROSTER_COUNT`, so it never sees one; over a larger bound it would own undefined ids. It also
  owns every id whose `slot_mask` bit 2 is set, so a loop that reaches `0xB1..0xBA` could unlock model-only entries.
* `CardMenu.stats[id]` and `CardMenu.list` are unbounded (T05): widening `ROSTER_COUNT` alone corrupts the menu state.
* Battle start waits for every monster's sound group (battle.c:385: `snd_group_loaded(i * 3 + j + 1) == 0` returns each frame).
  A new id whose bank never loads would hang the battle intro.
* `monster_growth[... + def->growth_class * 20]` (card_data.c:607-615) has 12 rows but `growth_class` has 4 bits.
* The picture preload hard-codes sub 0xB1 for the blank member (asset_path.c:518-526) while the loose-mode loop uses
  `ROSTER_COUNT` (card_menu.c:314). They agree today only because `ROSTER_COUNT` is 0xB1.

## 5. What a monster needs (item 4)

| Need | Lookup | Row | Notes |
|---|---|---|---|
| stats, growth class, affinity, size, traits, special attack | `MonsterDef[id]` | T01 | bit-field widths: growth_class 4, slot_mask 4, energy 4, move_kind 4, speed 4, fx_module 12 |
| model | card number -> `MONSTER.MRG` record `index << 19` | T02, T14 | `scene_data` archive; 9 animation sets (`anim_length[9]`), 16 attach points, 256 pobj mask bits; sets 3/4 fall back to 1/0 when `slot_mask` bits 1/0 are clear (model.c:1949-1955); at most 0x80000 bytes |
| card art | card number -> `PICTURE.MRG` member | T02, T15 | 96x96 CMPR; archive mode preloads members `0..0xB0` only; loose mode loads per id (card_menu.c:312) |
| name and trait/special texts | message ids | T24-T28 | glyph codes of the font pages; ASCII goes through `text_format_codes` (text.h) |
| sound cues | `cues[id]` slot | T17 | 64 cues of `{type, mode, anim, sound}`; `anim` is the model's animation id |
| sound bank | bank `id + 1` into group `1 + side*3 + mon` | T18 | the whole battle waits for the load |
| basic-attack effect | B module slot = id | T19 | REL code; the PC stub finishes at once and the hit applies immediately |
| special-attack / skill effect | Z module slot = `fx_module` | T20 | any existing id can be reused |
| marshal compatibility | `MonsterDef.aff[3]` against `MarshalDef.aff[3]` | - | no pair table: difference bucketed by `affinity_thresholds`, bonus tables `affinity_bonus` (`stats_compute`, card_data.c:524-560); pure data |
| shop | none for monsters | - | skill cards only |
| rewards | gold + three skill ids per mission; monsters only by script opcode 35 | - | map.c:1822-1841 (map), hub.c:662 (hub) |
| enemy armies | `MissionDef.enemy[8]` and script opcode 41 | T11 | |
| initial ownership | `slot_mask` bit 2, start units, fusion, script | T08, T10 | |
| battle visuals | attach points and timing set by the REL module; `MonsterDef.anim_win[2][2]` frame windows | - | module-facing wrappers battle.c:8867-8879; most bytes of `MonsterDef` `+0x1A..+0x2D` are still unnamed |

### 5.1 Save data per monster (item 5)

| Field | Size | Saved | Evidence |
|---|---|---|---|
| `player.roster[0xB1]` | 0xB1 x 0x14 = 0xDD4 | yes (inside the 0x114C payload) | save.h:46, save.h GAMEDATA_SAVE_SIZE |
| `player.formation[10].monster[3]` | 10 x 3 bytes (4-byte records) | yes | marshal.h:52 |
| `ranking[5].monster[3].id` (+ level) | 5 x 3 x 2 bytes | yes | save.h:32 |
| `opponent.roster[0xB1]` | 0xDD4 | no (rebuilt per battle, card_data.c:1333,1401) | `game_get_save_payload` size = offset of `player.slot` |
| `MonsterRoster` flags | `flag7` owned, `flag6` seen, `formation` 6 bits | in the roster record | card.h |
| skills carried | `GameData.skill_cards[0x200]`, `MonsterRoster.skill[3]` | yes | not per-monster-count dependent |

The payload size is `(u8*)g->player.slot - (u8*)g` rounded to 32 (card_data.c:96-104); the save code takes the size from
there (save.c:2013), and the checksum covers whatever `data_size` is (save.c:207-230). So the roster can grow without
touching the save routines; each new roster slot costs 0x14 bytes. The GameCube card file has 0xA00 bytes of slack in its three
blocks (0x6000 - 0x5600), which is about 128 monsters; the PC build is not bound by that.

## 6. Site inventory and counts

### 6.1 Content a new monster needs (class d) and what cannot be done by the game today

| Row | Work | Class |
|---|---|---|
| C01 | model: HSD archive with `scene_data`, the animation-set contract, joints, attach points, at most 0x80000 bytes (or a raised cap) | d |
| C02 | card art: 96x96 CMPR TPL (or PNG converted at load) | d |
| C03 | sound bank (voice and effect samples) and the cue file | d |
| C04 | texts: name, three trait names, up to two special names and descriptions, in the font's glyph set | d |
| C05 | visual effects for attacks (a new B module / Z module, or borrowed ids) | d |
| C06 | 16-bit ids (phase 2, section 7.4) | c |
| C07 | audio backend that owns bank numbering for mod banks (replaces the 192-entry `grp.pac` header) | c |
| C08 | real effect modules: decompile the 183 B modules; mod effect API | c |
| C09 | field-wise save serializer (instead of `memcpy` of `GameData`) if old saves must survive layout changes | c |
| C10 | raising the 0x80000 model cap: model buffer stride (model.c:411) and the arena map (docs/game-structs.md 4.10) | c |

### 6.2 Counts by class

Counts of the classified rows above (T01-T28, L01-L13 excluding L11, C01-C10):

| Class | Table rows T01-T28 | Literal rows L01-L13 | Content rows C01-C10 | Total |
|---|---|---|---|---|
| (a) data, no decomp edit once the groundwork exists | 9 | 4 | 0 | 13 |
| (b) small edit (macro or `TARGET_PC`) | 18 (T04 counted here; its phase-2 widening is C06) | 8 | 0 | 26 |
| (c) larger work or matched code | 1 (T18) | 0 | 5 (C06-C10) | 6 |
| (d) asset or content | 0 | 0 | 5 (C01-C05) | 5 |
| not applicable | 0 | 1 (L11, no bit arrays) | 0 | 1 |

(The counts come from `docs/new-monsters.md` rows by a script over the last column; rows group several source lines. Section 8 counts
source lines.)

## 7. Recommended PC design

### 7.1 Id scheme

* Keep ids 0 to 0xBA exactly as they are (saves, scripts and data of the original game stay valid).
* New ids are `0xBB..0xFE`, allocated at load. On the PC build `MONSTER_NONE` becomes `0xFF` (it is already the empty byte in
  ranking and script data); `ROSTER_COUNT` becomes the array capacity 0xFF; a validity macro `MON_ROSTER_VALID(id)` is true for
  `id < 0xB1` and for defined new ids and false for `0xB1..0xBA`. On the GameCube build every macro keeps today's value, so
  the matched code is unchanged byte for byte.
* Why not keep `0xBB` as the sentinel: every `id < ROSTER_COUNT` test would then accept it once the bound grows. Moving it costs
  nothing extra: all sites that spell the sentinel as a literal need the macro anyway (L02, L03).
* The 10 model-only ids stay unreachable from formations because `formation_set` (card_data.c:798-811) clamps with the predicate.

### 7.2 Tables

`card_data.c` is the only reader of `MonsterDef` and of the card-number table (grep, T01 and T02). Under `TARGET_PC` its five
getters read a host table filled at startup: `MonsterDef g_monster_def[0xFF]`, `u8 g_monster_defined[0xFF]`, `u16 g_card_no[0xFF]`
(originals copied from `card_tables.c`, mods added by the loader). `monster_def_get` returns NULL for undefined ids, so the loops
over the roster keep working (`roster_init_from_def` and friends already return 0 for a NULL definition).

### 7.3 Mod format (a folder per mod)

```
mods/<mod_id>/mod.toml                 id, name, version, dependencies
mods/<mod_id>/monsters/<key>/monster.toml
    key           "mymod:fire_drake"           stable key, stored in saves
    card_number   9001                         unique, 1..9998 (9999 = none); duplicate of an original = borrow
    name, trait_names[3], special[2] {name, desc}
    stats         MonsterDef fields by name: growth_class, slot_mask (bit 2 = starts owned in challenge mode),
                  energy, move_kind, speed, size_class, aff[3], base_hp/atk/def, size_x/y/z, unkA/unkB (list number),
                  fx_module + fx_arg, trait[3] {req_level, kind, value}, special data
    art_from      optional: donor monster key or original id; model / picture / bank / cues / b_module can each be
                  overridden or borrowed separately
    model.dat     GameCube-format HSD archive (what model_host.c converts today); host format later if wanted
    picture.png   or picture.tpl (96x96 CMPR)
    cues.toml     or SECTL-format slot
    bank/         later, with the audio backend
mods/<mod_id>/scripts/*.lsc            override of mission/hub scripts through the file hook (opcode 35 grants, 41 spawns)
```

The port builds virtual files in `dvd_host.c` (the read hook already exists, port/src/dvd_host.c:50-80): `Model/MONSTER.MRG`
(original plus appended 0x80000-byte records), `Texture/PICTURE.MRG` (original plus 0x1240 members), `SECTL` slots and message
arrays with headroom. A mod monster's record index is its id, so the original bounds (`index >= 0xBB`, `index > 0xBB`) become
`index >= g_model_records` and similar (S-rows B7, B8).

### 7.4 Widening the ids (phase 2, only if 68 is not enough)

16-bit ids need: `Formation` (4 to 8 bytes, with the raw byte indexing `pm[1]` in `fn_800C798C`, card_menu.c:1318),
`ArmySlotMonster.id` (the pad byte at 0x23 makes it a `u16`), `RankEntry`, `UnitSetupMonster`, `CardMenu.list`, the asset registry
key, script opcodes 36 and 41 (operands are bytes in the file; `file_convert.c` already converts per opcode), the `u8` temporaries in
`battle_mon_load_sounds` (`u8 id = as->id`, battle.c:3970) and in the card menu (`u8 id = m->list[...]`, card_menu.c:3305). Dozens of
sites; not counted. Recommendation: build phase 1 first and widen only when a mod set needs more than 68 monsters.

### 7.5 Save format

PC-native v2: header `{magic, format version, layout hash, key table [(key, id)], payload size}`, then the `GameData` head (same
fields as today, roster dimension 0xFF: 0x13EC bytes instead of 0xDD4, +0x618 bytes in total) and the existing checksum or a CRC.
Ids are allocated per session but pinned through the key table: on load, a key present in the save keeps its id when
free, otherwise the roster record, formation entries and ranking ids are remapped; a missing mod's monsters are removed from
formations and the owned flag is cleared. Layout hash because the payload contains clang-cl bit-fields (PC-native by design).

### 7.6 Loading order

1. Extract DOL data (text arrays with headroom, event scripts).
2. Build base tables (originals).
3. Read mods in `mods/load_order.toml` order (default alphabetical); validate (bit-field ranges, unique card numbers
   `<= 9998`, key unique); allocate ids and message indices; register virtual files and cue slots.
4. `game_init`.
5. Save load with the key remap.

All of it must complete before the first asset request.

## 8. Edit count by unit (phase 1, 8-bit ids)

Estimates from the grep sites above; "macro/literal" lines compile to the same code on the GameCube build, "ifdef" are real
`#ifdef TARGET_PC` blocks.

| Unit | macro/literal lines | `#ifdef TARGET_PC` blocks | What |
|---|---|---|---|
| `include/game/card.h`, `card_data.h`, `save.h` | 4 | 3 | macro block (NONE, COUNT, CAP, validity), table declarations, roster dimension, guarded asserts |
| `src/game/card_data.c` | 4 | 5 | five getters; three clamps in `formation_set`; the bit-2 loop in `challenge_roster_init` |
| `src/game/map.c` | 42 | 0 | 31 literal sites (L01-L03) + 11 text ids |
| `src/game/card_menu.c` (+ header) | 15 | 2 | `CardMenu` struct and raw offsets, list build, scroll limits, blank sub, 7 text ids |
| `src/game/battle.c` | 17 | 0 | 7 literal sites, 3 text ids, art-id hooks (sound 3, B module 4) |
| `src/game/hud.c` | 5 | 0 | 4 text ids, none-picture skip |
| `src/game/unit_8009C110.c` | 2 | 0 | sentinel arguments |
| `src/game/asset_path.c` | 2 | 2 | picture bound, preload loop |
| `src/game/model.c` | 0 | 1 | model bound |
| `src/game/sound_if.c` (+ header) | 0 | 3 | cue slot layout for ids >= 0xBB (`snd_get_cues`, `snd_load_cues`, `snd_reset_state`) |
| `src/game/event.c` | 2 | 0 | bank and cue hooks in the event script |
| `port/src` | - | - | picture preload copy and selftests (4 lines); virtual files; mod loader; message arrays |
| **Total** | **93** | **16** | about 110 lines in decomp files plus the port work |

Optional overlays (not needed for step 1): battle combos and fusion rules as data (T07, T08), start units and mission armies
(T10, T11), growth rows 12..15, id-based skill gating (T09): about 14 lines more.

## 9. Ordered plan: smallest first step, then the rest

**Step 1, macro layer (decomp, byte-identical on GameCube).** Add `MON_NONE`/`MONSTER_NONE`, `ROSTER_CAP`, `MON_ROSTER_VALID`
and an `art_id`/text-id helper set to `card.h`; replace the literal sites L01-L03 and L06 with them. Check: `ninja` prints
`main.dol: OK`, `tools/equiv_check.py` has no new WARN.

**Step 2, PC table layer.** `#ifdef TARGET_PC` in the five getters of `card_data.c`; roster arrays at `ROSTER_CAP`; `CardMenu`
arrays at `ROSTER_CAP` with the `stats`/`list` raw offsets replaced by indexed access; scroll limits from the list length;
the list is built from defined ids only. Port: the host tables, one test monster at `0xBB` (a clone of an existing
definition, `slot_mask` bit 2 set, the *same card number* as its donor), appended to the table at startup.

**Step 3, text.** The 25 call sites use a helper (`MON_MSG_NAME(id)`, `MON_MSG_TRAIT(id, i)`, `MON_MSG_SPECIAL(n, id)`, `..._DESC`), identical
formulas on the GameCube build. Port: message arrays with headroom and the test monster's texts appended.

**Step 4, art indirection.** `MON_ART_ID(id)` (identity on GameCube) at the sound and effect sites (battle.c:3977-3978,4001;
event.c:333,1002; battle.c:848,867,2771,2781) so the test monster uses its donor's bank, cue slot and B module. The
picture and model are already borrowed through the duplicate card number (no bounds edit needed: the inverse lookup returns the
donor's id).

**Step 5, test run.** `yugioh_fk.exe` in challenge mode (`cmenu_enter` with the ranking flag calls `challenge_roster_init`, which owns the monster
through `slot_mask` bit 2): the monster appears in the card-menu grid with the donor's picture, can be assigned to a formation, shows in
the 3D preview and with its own stats; then a port debug hook places it in formation 0 and starts a battle (the battle demo or story
battle 1). Checks: no hang at the battle intro (bank loaded), stats from the new `MonsterDef`, name text correct.

**Step 6, own model and picture.** Give the test monster a unique card number and virtual `MONSTER.MRG` / `PICTURE.MRG` records
(dvd_host VFS, bounds edits S-rows B7, B8).

**Step 7, mod format, key table and save v2** (sections 7.3 to 7.6); grant by script (opcode 35 in an overridden `.lsc`).

**Step 8, sound and effects** with the audio backend and with effect-module decompilation (class c).

## 10. Open questions

1. **Id scheme decision (user):** decided 2026-10-16: `MONSTER_NONE = 0xFF` on PC and a 68-id ceiling (no 16-bit ids).
2. What exactly are ids `0xB1..0xBA` and are all of `0..0xB0` playable? Known: `0xB4..0xB6` second forms, `0xB8..0xBA` title models.
   Monster 0 has card number 0 (`monster_from_card_number(0)` returns 0, not `MONSTER_NONE`).
3. The meaning of `MonsterDef` bytes `+0x1A..+0x2D` (`anim_win`, passive/special unions) and of `unkA`/`unkB` (shown as numbers in the card
   menu and used as the first two sort keys). `slot_mask` bits are used for three things: unit slots (card.h comment), bit 2 =
   starts owned (`challenge_roster_init`), and bits 1/0 gate animation sets 3/4 (model.c:1949-1955). Modders need the definitive list.
4. **Model contract.** Which animation sets (0..8) do the map and battle code select and what do they mean (calls with sets 0..4 appear
   in battle.c and map.c)? Which attach joints does a B module expect? This needs a dump of the existing 187 models.
   Mod models are GameCube-format archives unless a host-format path is added to `model_host.c`.
5. Which text characters does the font cover (ASCII yes; accented or other Latin?), and how do multi-line descriptions wrap?
6. **Sound:** bank numbering for mod banks, the cue file format, and where the loop that waits for the bank lives once the
   audio backend replaces the decompiled driver. Until then a new monster must borrow a donor bank or the battle hangs.
7. What does the game do for monsters without a B module (ids `0xB7..0xBA`)? Irrelevant while all modules are stubbed, relevant once
   real effects run: a new monster with no module needs a defined fallback.
8. Mission data in `card_data_missions.inc` and the `.lsc` files were not scanned for ids above `0xB0` (not verified; the game cannot
   field them because `ROSTER_COUNT` clamps).
9. Mod conflicts: two mods with the same key or card number; version of the key table; what happens when a mod is removed
   from a save that used it (proposal in 7.5 removes the monster silently).
10. Event scripts (`evt_offsets`/`evt_commands`, extracted from the DOL) name monsters (kind 7/8 load a module and bank for a
    cutscene model, event.c:333); mods cannot extend them unless the extracted data can be patched.
11. Is the choice of the `slot_mask`-bit-2 route for the test monster acceptable (it also puts the monster into new-game and
    challenge-mode teams)? The alternative is a port debug hook only. (Done that way: a new monster copies its donor's `slot_mask`,
    which a mod can change; bit 2 owns it in challenge mode only. In a story it is owned once a script gives it.)

### Oddities noticed while reading (no change made)

* `docs/game-structs.md` 4.4 lists the card-number table as `0xBB x u16`; the table and `monster_from_card_number` use 0xBC entries
  (card_data.h:61 is right).
* `port/docs/tpl-textures.md:20` says the caller of `asset_load_picture_archive` has no C; `cmenu_enter` (card_menu.c:309) has it.
* `skill_card_set` (card_data.c:980) accepts `id == SKILL_COUNT` (`id > SKILL_COUNT` instead of `>=`); other skill getters use `>=`.
  Possibly the original's behaviour.
* `sd_group_load_bank` indexes `sd_grp_header[bank]` unbounded (sd_group.cpp:530); only reachable with ids above 0xBE today.

## 11. What was implemented (2026-10-16, phase 1)

**Macro layer** (`include/game/card.h`). On the GameCube build every macro is the original constant or expression; the build stays
byte-identical (`ninja`: `main.dol: OK`, `233 files OK`; all 31 game objects, linked and unlinked, compared byte for byte with the
objects before the change; `equiv_check` 109 WARNs as before). Under `TARGET_PC`:

| Macro | GameCube | PC |
|---|---|---|
| `MONSTER_NONE` | `0xBB` | `0xFF` |
| `MONSTER_CAP` (definitions; card numbers `+ 1`) / `ROSTER_CAP` | `MONSTER_COUNT` / `ROSTER_COUNT` | `0xFF` / `0xFF` |
| `MON_IS_ROSTER(id)` / `MON_NOT_ROSTER(id)` | `(id) < ROSTER_COUNT` / `(id) >= ROSTER_COUNT` | a table of defined ids: 0..0xB0 and the defined new ids (a negative id is not "not roster", as the comparison) |
| `MON_NOT_DEF(id)` | `(id) >= MONSTER_COUNT` | not 0..0xBA and not a defined new id |
| `MON_MSG(id, msg)` | `(msg)` | the message of the new monster that the formula value stands for (the six formulas give disjoint ranges for ids 0xBB..0xFE, section 3.3) |
| `MON_ART(id)` | `(id)` | the donor whose sound bank and cue slot a new monster uses |
| `MON_FX_B(id)` | `(id)` | the basic-attack module (B_MODULE.MRG slot): a PC table, the id itself for retail monsters and the art donor's for new ones unless a mod chooses another (`basic_effect`, stage 3b, 2026-10-16) |
| `MON_FOR_ROSTER(i)` | `for ((i) = 0; (i) < ROSTER_COUNT; (i)++)` | every id up to `ROSTER_CAP` that is a roster monster (skips 0xB1..0xBA, whose aliases 0xB4..0xB6 would reach the records of 0xA1..0xA3, hazard 4.2) |

**Sites** (line numbers of the implementing commit; L-rows of section 4):

| File | Lines | Change | Why |
|---|---|---|---|
| `include/game/card.h` | 26-89 | macro block, PC block with the hook declarations | the layer itself |
| `include/game/card_data.h` | 52-58, 67-71 | `TARGET_PC`: the monster and card-number tables declared without a size | the PC tables have room for new ids (`MONSTER_CAP`, `MONSTER_CAP + 1`; the blank card 0x378 at `MONSTER_NONE`) |
| `include/game/save.h` | 48, 51-55, 61, 108-116, 146-150 | roster `[ROSTER_CAP]`; `TARGET_PC`: key table `mon_key[0x44][8]` before `slot`, `GAMEDATA_SAVE_SIZE` by offset, `SAVEFILE_VERSION` 2 | PC save version 2 (T03, 7.5) |
| `include/game/card_menu.h` | 54-58, 63-67, 103-105, 124-144 | `TARGET_PC`: `stats[0x100]`, `list[0x100]`, `list_count`; `CARD_LIST_COUNT`, `CARD_GRID_LAST`, `CARD_GRID_LAST_F` | T05, T06, L09, L12 |
| `src/game/card_data.c` | 183, 201 | `MONSTER_CAP`, `MONSTER_CAP + 1` | card-number getter and the inverse scan (T02) |
| | 227, 266, 280 | `MON_NOT_DEF` | the three definition getters (T01, L07) |
| | 752, 809-815, 864, 1180, 1204, 1224, 1245, 1309, 1333 | `MON_NOT_ROSTER` | army slot build, the formation clamp of `formation_set`, the seven roster accessors (T03, T04) |
| | 1368, 1442, 1542, 1554, 1557, 1588, 1641, 1685 | `MON_FOR_ROSTER` | every loop over the roster (L10, hazard 4.2) |
| `src/game/map.c` | 678-682, 4623-4627, 4736-4744, 4763-4771, 4785 | `MON_IS_ROSTER` | L01 |
| | 1468, 1497, 2050, 2993, 3002, 3011, 5776, 5823, 5847, 8239, 8260, 8788 | `MONSTER_NONE` for the literal 0xBB | L02 |
| | 1854-1860, 1971, 1987, 2003 | `MONSTER_NONE` | L03 (opcodes 36 and 41) |
| | 6332, 7469, 7480, 7509, 7516, 8246, 8269, 8271, 8286, 8288, 9507 | `MON_MSG` | T24, T25, T27, T28 |
| `src/game/battle.c` | 374, 548, 801, 811, 825, 841, 8028 | `MONSTER_NONE` | L02 |
| | 802, 812, 1692, 1711 | `MON_FX_B` (was `MON_ART` until stage 3b) | the B module (T19) |
| | 4000, 4001, 4024 | `MON_ART` | sound bank, cue slot (T17, T18) |
| | 7285, 7912, 7938 | `MON_MSG` | T24, T27, T28 |
| `src/game/card_menu.c` | 132-145 | `TARGET_PC`: the list of the roster ids that exist and its count | T05, L12 |
| | 570, 614 | `CARD_GRID_LAST` | L09 |
| | 1152, 1293, 2122, 2210, 2516 | `MON_IS_ROSTER` | L05 |
| | 1372 | `ROSTER_CAP` | stats loop |
| | 1426, 2447 | `CARD_LIST_COUNT` | the grid's sort and drawing |
| | 2459 | `CARD_GRID_LAST_F` | the scroll bar |
| | 3283, 3293 | `MON_NOT_ROSTER` | L05 |
| | 2427, 2517, 3406, 3413, 3414, 3418, 3419 | `MON_MSG` | T24, T25, T27, T28 |
| `src/game/hud.c` | 1814, 1850, 1871, 1878 | `MON_MSG` | T24, T25, T27, T28 |
| | 2066 | `MONSTER_NONE` | L06 (the none-picture skip) |
| `src/game/unit_8009C110.c` | 486, 520 | `MONSTER_NONE` | L03 |
| | 1236, 1365 | `MON_IS_ROSTER` | L05 |
| `src/game/model.c` | 423 | `MON_NOT_DEF` | the model bound (T14) |
| `src/game/asset_path.c` | 10-12, 367-378 | `TARGET_PC`: the picture record from the PC table (blank picture for `MONSTER_NONE`, a new monster's own record after it) | T15 (S-row B8) |
| `src/game/save.c` | 34-39, 344-346, 765-769 | `TARGET_PC`: two hooks around the checksum (the key table into the image; at a load the key remap and the conversion of version 1 files) | 7.5 |

Totals: 117 changed lines in 13 decomp files (9 sources, 4 headers) and 16 `#ifdef TARGET_PC` blocks (card.h's macro block included); the
changed lines of the sources outside those blocks are literal-to-macro substitutions.
Not changed: `asset_path.c`'s archive-mode picture preload (`asset_on_picture_archive_loaded`, L06) and the loose-mode loop of `card_menu.c:319`
(the PC build replaces the first and does not use the second), `sound_if.c` (the art donor is chosen at the call sites), the common
bank `0xBC` (L08), and `event.c` (event scripts load a module and bank by id for a cut-scene model; not redirected, see below).

**Remaining hazards and notes (verified while implementing):**

* Opcode 41 writes `MONSTER_NONE` back into the loaded script where the script had `0xFF` (L03, and handbook 7.1). On the PC build that
  value is `0xFF`, so a second run of the same command (not seen in retail) takes the empty-slot path again instead of the console's
  path, which would write the skill slots through a NULL roster pointer.
* `CardMenu.list` is filled with `MONSTER_NONE` past its count on PC; a cell past the count is never drawn, and the A row of the grid
  is disabled for it by the game's own "not owned" test (`monster_is_owned` returns 0).
* The card-number table's entry for the blank card (`0x378`) is only reached by `monster_from_card_number(0x378)` in the loose-file load mode;
  `monster_card_number` never returns it (its bound is 0xBB). On PC it sits at `MONSTER_NONE`, so the lookup of `0x378` and of unknown cards
  still gives `MONSTER_NONE`, which `asset_path.c` reads as the blank picture.

**Steps done**: 1 (macros), 2 (PC tables, roster and card-menu arrays at `ROSTER_CAP`, lists of the defined ids), 3 (texts), 4 (art
donor), 5 (test run: challenge mode grid, formation, 3D preview, info, battle), 6 (own model and picture as records `id` and `id + 1`),
7 (save version 2 with the key table; giving a monster by opcode 35 of an overridden mission script).

**Step 8 (not done) plan.** Own sounds: a bank of the monster's own needs a bank number past the 192-entry header of `sd_intr/grp.pac`
(`sd_grp_header[0xC0]`, read unbounded by `sd_group_load_bank`) and the battle-intro wait (`battle.c:1227`) to see it loaded: either widen the
driver's header array under `TARGET_PC` and let the mod loader append bank records to a virtual `grp.pac`, or keep the donor's bank and
only allow new cue tables (`SECTL.MRG` slot after the items; `sound_if.c` maps kind 0 indices `>= 0xBB` onto items today, so a PC branch
in `snd_get_cues`/`snd_load_cues` would be needed). Own effects: a B module is code; a new monster's basic attack can only be another
decompiled module, never mod data. **Done in stage 3b (2026-10-16):** the separate effect table (`MON_FX_B`, `basic_effect` for retail
and new monsters) and effect skins (textures and colour tint of a monster's attack effects; the port's mods documentation, "Mods, stage 3b"). Event scripts: redirect
`event.c:333` (kind 7) and `:1002` through `MON_ART` if event mods should show new monsters.

## 12. Phase 2: wider ids (research and implementation of 2026-10-31)

Base commit `49001835`; line numbers are of that tree. This section lists what the **game code** does with a monster id once the id
no longer fits a byte: every place an id is stored, passed, compared or used as an index in a type narrower than 16 bits, and every
sentinel or bound that assumes 8-bit ids. The PC design built on it (cap, save format, mod format, steps) is kept with the port's own
documentation. On the GameCube build every change below must stay a type name or macro that is the original type or constant.

### 12.1 How the list was made

1. **Compiler taint pass.** A copy of `src/game` and `include/game` was compiled with clang (syntax only, `-Wimplicit-int-conversion`)
   twice: unchanged, and with the id fields `Formation.monster`, `ArmySlotMonster.id`, `UnitSetupMonster.id`, `RankMonster.id` and
   `CardMenu.list` widened to 16 bits. Every new warning is a place where a wide id lands in narrower storage. Each such sink (a `u8`
   local, a `u8` parameter, a unit-local prototype) was widened in turn and the copy recompiled until no new `u16 -> u8` warning
   appeared (three rounds). The reverse difference (warnings that disappeared) lists the `int`-typed ids that reach the widened sinks.
2. **Greps** for what the compiler cannot see: explicit `(u8)` casts, raw byte addressing of id fields, `qsort` element sizes,
   comparisons with `0xFF`, `MONSTER_NONE` ordering tests, script operand reads, offset arithmetic on ids.
3. **Measurements** on the disc: the monster ids the mission and hub scripts use and the bytes their commands leave unread (12.5).

### 12.2 Storage that holds an id (types)

| Place | Today | Evidence | Note |
|---|---|---|---|
| `Formation.monster[3]` | `u8` | marshal.h:52 | saved (`GameData.player.formation`) |
| `ArmySlotMonster.id` | `u8`, pad byte at 0x23 | marshal.h:86-87 | runtime; battles, map units, summons (`BattleSide.summon`) |
| `UnitSetupMonster.id` | `u8` | marshal.h:125 | static tables: start units, mission enemy armies, debug duels (`UnitSetup` is 0x11 bytes, `MissionDef` 0x8E, `BattleSetup` 0x13) |
| `RankMonster.id` | `u8`, `0xFF` = empty | save.h:31, written card_data.c:79-81 | saved; every reader tests "is a roster monster" (card_menu.c:2213), so `0xFF` keeps working as "empty" as long as no monster has id `0xFF` |
| `CardMenu.list[]` | `u8` | card_menu.h:59-67 | sorted with `qsort` element size 1 and nine comparators that read `*(const u8*)` (12.4) |
| `CardMenu.grid_top` | `u8`, first visible grid row | card_menu.h:81; stores card_menu.c:576, 580, 619-625 | a grid of more than 255 + 4 rows (777 monsters) overflows it |
| `CardMenu.stats[]` | indexed by id, unbounded, also by raw offset `id * 0x1A + 8 / 0xA / 0xC` | card_menu.c:1117, 1552-1632, 2960-2968 | needs an entry for every id the list can hold, including the empty-cell value |
| `AssetEntry.sub` (the registry key; pictures use sub = monster id) | `u8`; `0xFF` = none and the release wildcard `ASSET_ANY` | asset_path.h:30, 106; bounds `sub >= 0xFF` asset_path.c:162, 254, 648, 670; init :610-611 | the nine `asset_release(kind, 0xFF)` calls (card_menu.c, unit_8009C110.c) mean "every sub" |
| `ModelSlot.model_id` / `model_index` | `s16` (card number / id of the first table entry with it) | model.h:151-152, model.c:218, 403-405 | holds ids up to 32,767 and card numbers up to 9,998 (`model_id >= 0x270F` releases the slot, model.c:409) |
| card number | `u16`, 9999 = none | card_data.c:179-205 | the model key: `model_load` takes a card number and finds the record through `monster_from_card_number`, so a monster with a model of its own needs a card number nobody else has (4.1, 12.6) |
| `MapPopup.value` | `u16` | map.c:1833 | holds the given monster's id (opcode 35) |
| `EvtScreen.sub`, event model ids | `u8` | event.h:73, event.c:272-282, 689 | event scripts (game content) name retail ids only |
| sound bank, cue slot, B module | `u16` / `int` | sound_if.h:55, effect_module.h:61 | reached through the art donor (section 11), never a wide id |

### 12.3 Narrow sinks found by the taint pass (`u16` id into 8 bits)

| Unit | Line | What narrows the id |
|---|---|---|
| card_data.c | 722 (`u8 id;`), use :750 | `army_slot_build`: `id = f->monster[i]` |
| battle.c | 4079 (`u8 id;`), use :4086 | `battle_mon_load_sounds`: `id = as->id` before the art lookup (sound bank and cue slot) |
| card_menu.c | 3302 | `u8 id = m->list[...]` (the grid cell under the cursor) |
| asset_path.c / .h | definitions :155, 175, 245, 284, 624, 639, 662; prototypes asset_path.h:167-230 | `u8 sub` of `asset_get_image`, `asset_release`, `asset_load_file`, `asset_load`, `asset_find_loaded`, `asset_find`, `asset_register` |
| battle.c / battle.h | :7748, 7754, 7819, 7825; battle.h:91-94 | `u8 sub` / `u8 id` of `battle_draw_image_u8`, `_ex_u8`, `battle_draw_image`, `_ex` (monster icons, battle.c:7577, 7596, 8373-8375) |
| card_menu.c / .h | :3057, 3062; card_menu.h:160-161 | `u8 sub` of `cmenu_draw_image`, `cmenu_draw_image_uv` (`cmenu_draw_picture_tile` passes an `int`) |
| hud.c / hud.h | :2048; hud.h:205 | `u8 index` of `hud_draw_picture_framed` (map.c:7917) |
| unit-local prototypes | event.c:29-30, hub.c:52-54, hud.c:39, sys_init.c:35, text.c:7-8 | `u8 sub` (or `u8 index`) redeclarations of the asset functions. They are the declarations those units' calls see: if only the header and the definitions widen, a caller in these units still truncates the id to a byte (for example hud.c:1614-1624, the map's three unit pictures) |
| hub.c | 715, 717 | explicit `(u8)c->arg.w[0]` of hub opcode 43 (load the picture of marshal / monster `w[0]`) |

Calls whose id is already an `int` and reaches one of the sinks above (found by the reverse difference): card_menu.c:332-334 (loose-file
picture loop), :3010, :3053; map.c:2092-2094 (opcode 43); unit_8009C110.c:1230-1233. They need no edit once the parameter is wide.

### 12.4 What the compiler does not see

| Kind | Sites | Note |
|---|---|---|
| raw byte addressing of `Formation.monster` | card_menu.c:1320-1321, 1343 (`pm = (u8*) f + slot; id = pm[1]; ... pm[1] = id;`) | the fusion step (`fn_800C798C`); a wide field needs `&f->monster[slot]` |
| `qsort` element size and element reads of `CardMenu.list` | card_menu.c:1426 (`qsort(list, n, 1, ...)`); comparator reads :1458-1459, 1483-1484, 1517-1518, 1551/1553, 1577/1579, 1603/1605, 1629/1631, 1655/1657, 1681/1683 (18 reads in 9 comparators) | `*(const u8*) pa` |
| "slot is not empty" as `id < MONSTER_NONE` | battle.c:366, 545, 808, 818, 832, 848, 8269; map.c:5749, 5773, 8025, 8046, 8574 (12) | the empty value must be larger than every id |
| script operands that are bytes | opcode 36 (remove monster `b3`): map.c:1876, 1879, 1882, 1887, 1888; hub.c:680, 683, 686, 690, 691. Opcode 41 (enemy squad monsters `b7`, `b12`, `b17`): map.c:1980 (the three operands of `formation_set`), the "empty" tests :1992, 2008, 2024 and the write-backs of the empty value into the loaded script :1993, 2009, 2025 | the file stores one byte; opcodes 35 (give) and 43 (load picture) already carry a halfword (map.c:1822-1841, 2090-2094; hub.c:657-667, 713-718) |
| the model record offset | model.c:427 `offset = index << 19` (an `s32`) | overflows for an index of 4,096 or more |
| the picture archive read whole | asset_path.c:545-549 (`dvd_request_queue(..., dest = arena + 0xB68000, size -1)` from card_menu.c:328) | the scenery region (0x1D0000 bytes) holds 406 records of 0x1240 |
| text formulas | the 25 message formulas of 3.3 (name `id + 0xB7`, traits `id * 3 + i + 0x321`, specials `id + 0x1AB` / `0x266`, descriptions `id + 0x690` / `0x747`) | a lookup that gets only `(id, formula value)` cannot tell a trait name from a description for three ids: `0x321 + 2 * id + i` equals `0x690` for id `0x1B7` (i = 1) and `0x747` for ids `0x212` (i = 2) and `0x213` (i = 0) |
| save file size | save.c:691 (`free_bytes >= 0x6000`), save image placement (hud.c:730 `save_get_ctx`, the image follows the context), save.c:725 (the read size is the build's own `data_size`) | 12.6 |

No bit array is sized by the monster count (4.2 L11 still holds), and no `u8`/`s8` local or parameter outside the lists above receives a
monster id (the remaining `int -> u8` narrowings of the baseline that name an id-like variable were read: colours, levels, counters,
fades, formation and marshal indices, skill ids).

### 12.5 The scripts on the disc (measured)

`fk_script dump` of the 56 mission and hub scripts, read by `script_ids.py` (the worker tools of this research):

| Opcode | Commands | Monster values used | Bytes the game does not read |
|---|---|---|---|
| 35 give (`w2`) | 84 of a monster (80 distinct), 26 of a start unit | at most 176 (0xB0) | - |
| 36 remove (`b3`) | 100 of a monster (76 distinct), 15 of a marshal | at most 176 | offsets 4..15 hold leftover bytes (`d2 07 00 00 ...` in all 115, 16 different runs), not zeros |
| 41 enemy squad (`b7`, `b12`, `b17`) | 101 (58 distinct values) | at most 0xB0, and `0xFF` (none) 171 times; never a value of `0xB1..0xFE` | offsets 21..31 of the command pair hold leftover text (32 different runs, fragments such as `_:(10comman`) |
| 43 load picture | 22, all of a marshal | - | - |

So a byte operand cannot be widened in place, and the unread bytes are not free either; any extension must be announced by an operand
value the retail scripts never use. The model-only ids `0xB1..0xBA` qualify: no script uses them, and the code clamps them away
(`formation_set`, card_data.c:798-815; opcode 36 on such an id changes nothing a player sees).

### 12.6 Limits that are not the id width

| Limit | Value | Evidence |
|---|---|---|
| card numbers | 0..9,998 (9,999 is none); the 188 retail entries are distinct (maximum 892), so 9,811 are free | card_tables.c:4429 (counted), model.c:409 |
| model record offset | `index << 19` in an `s32`: records 0..4,095 | model.c:427 |
| model ids in a slot | `s16` | model.h:151-152 |
| text index | message ids are `int` on every path a monster text takes (the 25 sites end in `text_get_message`, `hud_draw_msg_fit(int msg)`, `cmenu_draw_info_window(int, int)`); the 14-bit reference index of the text format (2.6) is only used inside the blob | text.h:18-24, hud.h:239 |
| picture archive buffer | 0x1D0000 bytes at arena + 0xB68000: 406 records | asset_path.c:545-549, card_menu.c:328 |
| save image | the context sits at arena + 0x156860 (0xA148 bytes), the image follows at + 0x1609C0, model buffer 0 starts at + 0x168000: 0x7640 bytes, so the image (written rounded up to the 0x2000 sector) can be at most 0x6000 bytes and its data part at most 0x1C00 | hud.c:730, save.c:223, 2024-2028 |
| save space check | `free_bytes >= 0x6000` (three blocks) | save.c:691 |
| save read | `data_size_aligned + 0x200` bytes, the build's own layout | save.c:725 |
| card-menu grid | 3 columns, 4 visible rows; L/R move 4 rows per repeat (`rep & 0x30000`), up/down one row | card_menu.c:569-625 |
| grid number | `MonsterDef.book_order` / `alpha_order` are `u8`, printed with `"%d"` in the cell | card.h (MonsterDef +0x0A, +0x0B), card_menu.c:2941, 2947 |

### 12.7 Site count by unit

Sites a 16-bit id needs in the decomp sources (each is a type name, a macro, a cast spelled through a type name, or a `TARGET_PC`
block); the GameCube build compiles each to the original:

| Unit | Sites | What |
|---|---|---|
| include/game/marshal.h | 3 | the three id fields |
| include/game/save.h | 1 | `RankMonster.id` (plus the PC save version) |
| include/game/card_menu.h | 5 | `list` type, `stats` size, `grid_top`, two prototypes |
| include/game/asset_path.h | 8 | `AssetEntry.sub`, seven prototypes |
| include/game/battle.h, hud.h, event.h | 4 + 1 + 1 | prototypes (event.h for consistency only) |
| src/game/asset_path.c | 11 | seven definitions, four `sub >= 0xFF` bounds |
| src/game/battle.c | 5 | four definitions, one local |
| src/game/card_data.c | 1 (+1) | one local; optionally a card-number index for `monster_from_card_number` |
| src/game/card_menu.c | 25 | two definitions, one local, the fusion block, the `qsort` size, 18 comparator reads |
| src/game/hub.c | 10 | three unit-local prototypes, two casts, five opcode-36 reads |
| src/game/hud.c | 3 | one unit-local prototype, one definition, the save context placement |
| src/game/map.c | 14 | opcode 36 (5), opcode 41 (3 operands, 3 tests, 3 writes) |
| src/game/model.c | 1 | the own-model record (a block) |
| src/game/save.c | 1 | the space check |
| src/game/event.c, sys_init.c, text.c | 3 + 1 + 2 | unit-local prototypes (and `evt_draw_image`) |
| **Total** | **about 100** | in 18 files |

Not needed: the 25 text formula sites (3.3; unchanged if the three ambiguous ids above are never used), the 12 `id < MONSTER_NONE`
tests (only the value of the empty id changes), the roster accessors and loops (already through the macros of section 11), the
`int` parameters of `formation_set`, `roster_get`, `monster_*`, `stats_compute` and the effect and sound loaders.

### 12.8 What was implemented (2026-10-31)

Every site of 12.3 and 12.4 goes through a name of `include/game/card.h` that is the original type or expression on the GameCube build;
all 486 compiled objects stayed byte-identical (`main.dol: OK`, `233 files OK`; equiv, behav and defuse checks unchanged). On the PC build:

| Name | PC |
|---|---|
| `MonId`, `AssetSub` | `u16` (every field, local, parameter and unit-local prototype of 12.3; `ArmySlotMonster.id` takes the pad byte) |
| `MONSTER_NONE`, `MONSTER_CAP`, `ROSTER_CAP` | `0xFFFF`, 10,000, 10,000 |
| `MON_SCRIPT_ID(cmd, off, byte)` | `byte`, or for `0xBA` the big-endian halfword at bytes 4..5 (opcode 36) or 22..23 / 24..25 / 26..27 (opcode 41's operands at 7 / 12 / 17) |
| `MON_SCRIPT_NONE` | `0xFF` (the three write-backs of opcode 41) |
| `ASSET_SUB_BAD(sub)` | `sub == 0xFF \|\| sub >= MONSTER_CAP` |
| `CARD_LIST_ELEM(p)` | `*(const MonId*) p`; `qsort(..., sizeof(MonId), ...)` |

`TARGET_PC` blocks: the fusion step reads and writes `&f->monster[slot]` (card_menu.c), `CardMenu.stats[0x10000]`, `list` of `ROSTER_CAP + 16`
and `grid_top` `u16` (card_menu.h), `MonsterDef.book_order` / `alpha_order` `u16` (card.h), the own-model file (model.c), `save_get_ctx`
(hud.c), the space check and the checksum counter (save.c: the counter is the one site the research missed, found when a 37-block image
looped for ever, handbook 3.10), and the console size asserts of `MonsterDef`, `UnitSetup`, `MissionDef`, `BattleSetup` and `RankEntry`.

