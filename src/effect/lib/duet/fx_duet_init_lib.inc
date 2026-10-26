/*
 * The duet family's library start state, uncalled in b115, b124 and b126 (the linker strips it). Each module calls
 * its own copy, compiled after _unresolved; this one sits at its pool position in front of fx_strip_quad and creates
 * the block 8, 24, 2, 15, 2.5, 0.2, 12, 3, 1.5, 10, 6, 1.15, 4, 48, 128, 64, 32, 20 that all three modules share
 * (12.0 and 3.0, the strip width and length factor, are read by no surviving function). The values that leave no
 * literal of their own (glow width, first size, colours, rates) are b124's; nothing in the binaries shows them.
 */
#define DUET_INIT fx_duet_init_lib
#define DUET_I_COUNT 2
#define DUET_I_RATE_FLY 0x650
#define DUET_I_ARC_H 8.0f
#define DUET_I_STRIP_W 12.0f
#define DUET_I_LEN_K 3.0f
#define DUET_I_GLOW_W 8.0f
#define DUET_I_COL_S0 0x80
#define DUET_I_COL_S1 0x40
#define DUET_I_SIZE0 2.0f
#define DUET_I_SIZE1 10.0f
#define DUET_I_GROW 6.0f
#define DUET_I_COL_MID0 0x30
#define DUET_I_COL_MID1 0x10
#define DUET_I_COL_OUT0 0x20
#define DUET_I_COL_P0 0x60
#define DUET_I_COL_P1 0x80
#define DUET_I_COL_O10 0x60
#define DUET_I_COL_O11 0x20
#define DUET_I_COL_O20 0x14
#define DUET_I_COL_O21 0x10
#define DUET_I_LCOL0 0x40
#define DUET_I_LCOL1 0
#include "effect/lib/duet/duet_init.inc"
