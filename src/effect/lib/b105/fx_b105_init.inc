/*
 * The start of b105's main part: three textures (bank 4: 0x29, 8, 8), the 64 streams spread over the first half
 * turn of progress (i * -0x8000 / 64), grey streams (0x70 0x70 0x70, alpha 0x80), coil radius 12, and the sparks:
 * each row of 16 starts at its own offset (row * -0x280) on top of (column * -0x4000) / 16.
 * Original quirk: the spark table has 16 rows of 32 (12 x 16 used), but the start fills 64 rows, so it writes 48 rows
 * past the table, over its own spark parameters (stored afterwards) and the swarm's work (started afterwards) up to
 * +0x2478 of the work area, still inside the effect slot. The PC build fills the 16 rows of the table only.
 */
#ifndef TARGET_PC
#define B105_SPROG_INIT_ROWS 0x40
#else
#define B105_SPROG_INIT_ROWS 16
#endif

static s32 fx_b105_init(FxWaveCtl* ctl, s32 cmd, B105Work* w)
{
    s32 ret;
    int i;
    int j;
    int k;
    int base;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 8);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 8);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = 5;
    }
    w->flags |= 0x10;
    w->stage = 0;
    w->frame = 0;
    for (i = 0; i < 64; i++) {
        w->prog[i] = (i * -0x8000) / 64;
    }
    w->col[0] = 0x70;
    w->col[1] = 0x70;
    w->col[2] = 0x70;
    w->col[3] = 0x80;
    w->coil = 12.0f;
    w->k12c = 12.0f;
    w->lag = 0x400;
    w->rate = 0x400;
    for (j = 0, base = 0; j < B105_SPROG_INIT_ROWS; j++, base -= 0x280) {
        for (k = 0; k < 16; k++) {
            w->sprog[j][k] = base + (k * -0x4000) / 16;
        }
    }
    w->scol[0] = 0x70;
    w->scol[1] = 0x70;
    w->scol[2] = 0x80;
    w->scol[3] = 0x10;
    w->ssize = 4.0f;
    w->sgrow = 4.0f;
    w->srad = 6.0f;
    w->swob = 4.0f;
    w->shgt = 40.0f;
    w->srate = 0x180;
    w->sspin = 0x20;
    return ret;
}
