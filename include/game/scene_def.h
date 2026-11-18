/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The static stage and arena tables (read-only, src/game/card_tables.c). They say
 * which models make up the scenery of a stage or a battle arena, and give the
 * light and fog presets of its three stories, and for arenas the battle camera
 * paths.
 *
 * These records are pointer-free, read-only data that is linked into the game
 * (not a file or memory card image): the typed definitions in card_tables.c
 * give them the host's byte order. The readers are model_load_scene / battle_build_arena
 * (placements), light_set_spot_attn..light_remove and map_env_unpack (lights, fog) and
 * the battle camera of battle.c (ArenaDef camera paths).
 */
#ifndef GAME_SCENE_DEF_H
#define GAME_SCENE_DEF_H

#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <game/card.h>

#define MODEL_ID_NONE 0x270F /* "no model" id (also the invalid card number) */

/*
 * Console builds see the flag bytes of ModelPlacement and SceneLight also as bit-fields (unions over the same bytes),
 * because battle_build_arena reads them as bit-fields. Big-endian MSB-first bit order only: everything else (the PC
 * build, other compilers, tools) sees the plain byte members, and code that must build both ways uses the accessor
 * macros.
 */
#if defined(__MWERKS__) && !defined(TARGET_PC)
#define SCENE_DEF_BITFIELD_VIEW 1
#endif

/*
 * Static scenery object of a stage or arena, 0x1C bytes. StageDef and ArenaDef
 * both start with 20 of these (0x230 bytes); entry i is loaded into model slot
 * 0x14 + i (map_stage_setup for stages, model_load_scene / battle_build_arena for arenas).
 */
typedef struct ModelPlacement {
    /* 0x00 */ u16 model_id;       /* model id (loaded with model_load into the slot), MODEL_ID_NONE = unused */
    /* 0x02 */ s16 pos[3];         /* converted to f32 and stored with model_set_pos */
    /* 0x08 */ s16 rot_deg[3];     /* degrees, radians = deg * PI / 180 (model_set_rot) */
#ifdef SCENE_DEF_BITFIELD_VIEW
    /*
     * Console-only view of the two flag bytes as one big-endian u16 with bit-fields (MSB first). battle_build_arena
     * reads the fog bits with one halfword load across both bytes, which only a u16 bit-field gives. Same bytes as
     * flags_e/flags_f: the card_tables.c initialisers give the u16 through PLACE_FLAGS. The PC build keeps the two
     * byte members. Bit-field order differs on x64; the port and its data readers use the byte names.
     */
    union {
        /* 0x0E */ u16 flags_ef; /* both bytes, flags_e high (initialisers) */
        struct {
            /* 0x0E */ u8 flags_e;
            /* 0x0F */ u8 flags_f;
        };
        struct {
            u16 vis : 7;    /* two bits per story: visible, visible one time in ten (battle_build_arena) */
            u16 fog : 3;    /* one bit per story: model_set_fog */
            u16 shadow : 3; /* one bit per story: model_set_shadow_pass */
            u16 : 3;
        };
    };
#else
    /* 0x0E */ u8 flags_e;         /* bits 1..7: two visibility bits per story; bit 0: fog bit of story 2 */
    /* 0x0F */ u8 flags_f;         /* bits 6..7: fog bits of stories 0..1 (model_set_fog); bits 3..5: shadow bits
                                      (model_set_shadow_pass) */
#endif
    /* 0x10 */ u32 joint_mask[3];  /* one per story of the environment: bit per joint, handed to model_set_pobj_mask */
} ModelPlacement;                  /* size 0x1C */
GAME_STATIC_ASSERT(assert_sizeof_ModelPlacement, sizeof(ModelPlacement) == 0x1C);
#define MODEL_PLACEMENTS 20

/* The two flag bytes of a ModelPlacement initialiser, and its three fog bits (one per story). */
#ifdef SCENE_DEF_BITFIELD_VIEW
#define PLACE_FLAGS(e, f) (((e) << 8) | (f))
#define PLACE_FOG_BITS(p) ((p)->fog)
#else
#define PLACE_FLAGS(e, f) e, f
#define PLACE_FOG_BITS(p) (((((p)->flags_e << 8) | (p)->flags_f) >> 6) & 7)
#endif

/*
 * One light of a story, 0x38 bytes. The high nibble of flags is the light type of light_remove..light_set_spot_attn:
 * 0 none, 1 ambient, 2 infinite, 3 point, 4 point with attenuation, 5 spot, 6 spot with attenuation (light.h).
 * The low bits map to the creator's flags: bit 0 -> 4, bit 1 -> 8, bit 2 -> 0x10, bit 3 -> 0x8000.
 */
typedef struct SceneLight {
#ifdef SCENE_DEF_BITFIELD_VIEW
    /* Console-only bit-field view of the flag byte (see SCENE_DEF_BITFIELD_VIEW): battle_build_arena reads the type
       through it. */
    union {
        /* 0x00 */ u8 flags;
        struct {
            u8 type : 4; /* light type (high nibble) */
            u8 opts : 4; /* bits 0..3 -> creator flags 4, 8, 0x10, 0x8000 */
        };
    };
#else
    /* 0x00 */ u8 flags;
#endif
    /* 0x01 */ GXColor color;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec interest;
    /* 0x20 */ u32 desc[6];  /* by type: 3 HSD_LightPointDesc, 4 and 6 HSD_LightAttn (six f32), 5 HSD_LightSpotDesc; the
                                readers cast the address. f32 members are written as their bit patterns in
                                card_tables.c */
} SceneLight;                /* size 0x38 */
GAME_STATIC_ASSERT(assert_sizeof_SceneLight, sizeof(SceneLight) == 0x38);
GAME_STATIC_ASSERT(assert_SceneLight_desc, GAME_OFFSETOF(SceneLight, desc) == 0x20);

/* The light type of a SceneLight (high nibble of flags). */
#ifdef SCENE_DEF_BITFIELD_VIEW
#define SCENE_LIGHT_TYPE(l) ((l)->type)
#else
#define SCENE_LIGHT_TYPE(l) (((l)->flags >> 4) & 0xF)
#endif

/* The environment of one story (time of day or phase), 0x1D0 bytes: a fog and eight lights. Three of them in a stage or
   arena. */
typedef struct SceneEnv {
    /* 0x00 */ u8 fog_type;           /* GXFogType (fog_set_simple / fog_set), 0 = none */
    /* 0x01 */ GXColor fog_color;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ f32 fog_start;
    /* 0x0C */ f32 fog_end;
    /* 0x10 */ SceneLight light[8];
} SceneEnv;                           /* size 0x1D0 */
GAME_STATIC_ASSERT(assert_sizeof_SceneEnv, sizeof(SceneEnv) == 0x1D0);
GAME_STATIC_ASSERT(assert_SceneEnv_light, GAME_OFFSETOF(SceneEnv, light) == 0x10);
#define SCENE_STORIES 3
#define SCENE_LIGHTS 8

/* Static table of stages, 27 entries at 0x80167170 (read-only, 0x7A0 bytes each); stage_def_get(stage). */
typedef struct StageDef {
    /* 0x000 */ ModelPlacement place[MODEL_PLACEMENTS]; /* the stage index also selects Model/LOCAL%02d.MRG
                                                           (model_load_scene) */
    /* 0x230 */ SceneEnv env[SCENE_STORIES];            /* time-of-day presets (day, evening, night) read by
                                                           map_env_unpack */
} StageDef;                                             /* size 0x7A0 */
GAME_STATIC_ASSERT(assert_sizeof_StageDef, sizeof(StageDef) == 0x7A0);
#define STAGE_DEF_COUNT 27

/*
 * Behind the 27 stage records the table holds three more records of 0x750 bytes (0x15F0 bytes, up to the monster table
 * at 0x80175540). They have the same shape but 24 byte placements. Every placement is the unused default
 * (MODEL_ID_NONE, flags 7, -1, -1) and every environment is empty. stage_def_get accepts ids up to 29. So ids 27 to 29
 * land inside this block with the StageDef stride (27 at the start of blank[0], 28 at blank[1] + 0x50, 29 at blank[2]
 * + 0xA0), and are read with the StageDef layout. Nothing reads the block by its own layout (handbook 4.6, "The empty
 * ids").
 */
typedef struct BlankPlacement {
    /* 0x00 */ u16 model_id;
    /* 0x02 */ u8 unk2[10];
    /* 0x0C */ u32 flags;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} BlankPlacement;                  /* size 0x18 */
GAME_STATIC_ASSERT(assert_sizeof_BlankPlacement, sizeof(BlankPlacement) == 0x18);

typedef struct BlankStageDef {
    /* 0x000 */ BlankPlacement place[MODEL_PLACEMENTS];
    /* 0x1E0 */ SceneEnv env[SCENE_STORIES];
} BlankStageDef;                                        /* size 0x750 */
GAME_STATIC_ASSERT(assert_sizeof_BlankStageDef, sizeof(BlankStageDef) == 0x750);
#define BLANK_STAGE_DEF_COUNT 3

/* The whole stage table (one object, 0xE3D0 bytes): stage_def_get indexes it by 0x7A0 bytes up to id 29. */
typedef struct StageTable {
    StageDef stage[STAGE_DEF_COUNT];
    BlankStageDef blank[BLANK_STAGE_DEF_COUNT];
} StageTable;                                   /* size 0xE3D0 */
GAME_STATIC_ASSERT(assert_sizeof_StageTable, sizeof(StageTable) == 0xE3D0);

/* Static table of battle arenas, 20 entries at 0x8015B230 (read-only, 0x990 bytes each); arena_def_get(arena). */
typedef struct ArenaDef {
    /* 0x000 */ ModelPlacement place[MODEL_PLACEMENTS]; /* the arena index also selects Model/BATTLE%02d.MRG
                                                           (model_load_scene) */
    /* 0x230 */ SceneEnv env[SCENE_STORIES];            /* lights (light_set_spot_attn..light_remove) and fog (fog_set)
                                                           of the three stories */
    /* 0x7A0 */ Vec cam_pos_a[10][3];   /* battle camera eye positions per cursor 0 position (0..9) and row (0..2),
                                           battle_cam_place */
    /* 0x908 */ Vec cam_pos_b[5];       /* eye positions of cursor 1 */
    /* 0x944 */ Vec cam_pos_c[5];       /* eye positions of cursor 2 */
    /* 0x980 */ u16 cursor_mask[3];     /* battle camera: bit n set = position n (0..9) is allowed for the cursor row
                                           (battle_cam_cursor_step, row 0..2 of BattleState.cam_pos_idx[]) */
    /* 0x986 */ u16 cursor_mask_b;      /* allowed positions 0..4 of the second cursor */
    /* 0x988 */ u16 cursor_mask_c;      /* allowed positions 0..4 of the third cursor */
    /* 0x98A */ u16 pad98A;
    /* 0x98C */ f32 cam_max;            /* upper limit of the camera offsets of BattleState.cam (battle_cam_push_out) */
} ArenaDef;                             /* size 0x990 */
GAME_STATIC_ASSERT(assert_sizeof_ArenaDef, sizeof(ArenaDef) == 0x990);
GAME_STATIC_ASSERT(assert_ArenaDef_cam_pos_a, GAME_OFFSETOF(ArenaDef, cam_pos_a) == 0x7A0);
GAME_STATIC_ASSERT(assert_ArenaDef_cursor_mask, GAME_OFFSETOF(ArenaDef, cursor_mask) == 0x980);
GAME_STATIC_ASSERT(assert_ArenaDef_cam_max, GAME_OFFSETOF(ArenaDef, cam_max) == 0x98C);
#define ARENA_DEF_COUNT 20
#define ARENA_SEA_SHORE 2       /* battle_mon_cues picks its sound cues by it */
#define ARENA_GOD_ENEMY 0x0E    /* the God-summon arenas: the enemy summoned */
#define ARENA_GOD_PLAYER 0x11   /* the player summoned */
#define ARENA_GOD_BOTH 0x12     /* a summon while the other side has a God too */

#endif /* GAME_SCENE_DEF_H */
