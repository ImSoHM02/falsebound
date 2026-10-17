/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Boot-time initialisation (src/game/sys_init.c): the init sequence that main
 * runs once (fn_8008F5FC), the interrupt-guarded allocator wrappers and the
 * arena reservation that fixes game_arena_base.
 */
#ifndef GAME_SYS_INIT_H
#define GAME_SYS_INIT_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>

/*
 * Base of the memory the game carves out of the top of the arena before HSD
 * starts (fn_8008F88C, 0xD38000 bytes). Read by 45 functions; gfx_begin_frame
 * puts a command buffer of 0xC0000 bytes at the start of it.
 */
extern u8* game_arena_base;

/*
 * Bump region used as a command buffer: game_cmdbuf_init sets base/end and rewinds
 * the cursor, game_cmdbuf_get_cursor reads the cursor and game_cmdbuf_set_cursor stores the cursor
 * the writer returned. All three disable interrupts around the access where
 * they write. One instance at 0x801B746C (.bss, 0xC bytes).
 */
typedef struct GameCmdBuf {
    /* 0x0 */ u8* base;
    /* 0x4 */ u8* end; /* base + 0xC0000 in the only caller */
    /* 0x8 */ u8* cursor;
} GameCmdBuf;          /* size 0xC */

extern GameCmdBuf game_cmdbuf;

void game_shutdown(void);              /* quiesce audio/video: stream volume 0, GXDrawDone, VISetBlack(1), wait a retrace */
void game_init(void);                /* fn_8008F5FC: one-time game and HSD init, builds the first scene */
void game_set_clear_color(GXColor* color);    /* set HSD_VIData.current.vi.clear_clr */
void game_cmdbuf_set_cursor(u8* cursor);        /* game_cmdbuf.cursor = cursor (interrupts off) */
u8* game_cmdbuf_get_cursor(void);               /* return game_cmdbuf.cursor */
void game_cmdbuf_init(u8* base, u8* end); /* game_cmdbuf = { base, end, base } (interrupts off) */
void game_free(void* ptr);           /* HSD_Free with interrupts off */
void* game_alloc(s32 size);          /* HSD_MemAlloc with interrupts off */
void game_arena_reserve(void);       /* fn_8008F88C: align the arena base, set game_arena_base, shrink the arena */

#endif /* GAME_SYS_INIT_H */
