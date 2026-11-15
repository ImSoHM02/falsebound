# RD5 hand-off (map.c readability)

Done: MAP_PHASE_* and MAPMODE_UNIT_LIST/BASE_MENU, MAP_SIDE_*, MAPUNIT_REAIM/AT_BASE, SCRIPT_MODE_*,
SCRIPT_FETCH_MARKER/SKIP, ScriptHeader.day_cues, MissionScript.reward_cards, info window layout.
Every step checked against the object hashes of build/GYFEA4/src (identical).

Left:
- Script opcodes 12-65 in map_script_step and hub_script_step are still case numbers. The handbook's
  3.3 command reference describes each one but gives no code names; an enum (SCRIPT_OP_*) needs names
  agreed first.
- `(u32) (g->phase - 0x14) <= 1U` in map_draw_unit_info stays raw: 0x14 is no mode 0 phase (comment added).
- Fields still unk (only written, never read in our C): MapScene.unk1244[4], unk2A0[4] (zeroed as a u32
  next to the fade colour), unk780, unk786, unk787, unkA5C, unkA78, unkC38, unk10E8; MapPointer.unk344,
  unk37C, unk388; MapPointer.unk304/unk3C1 hold HudXforms at +0x308/+0x3C4 (a retype, not a rename);
  HudBillboards dust unk10/unk14.
- Port-referenced, skipped like the earlier rename lane: MissionScript.pad128 (the hub entry u16,
  port/src/file_convert.c) and ScriptNode.unkB[5] (node 7's gold reward / 10).
- MapNode.owner 2 (third party) and menu_kind 0-4 (TEAM COMMAND ... HEALING) still raw.
