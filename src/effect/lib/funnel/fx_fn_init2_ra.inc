/*
 * Start state of the second part of the Ra effects (z164, z182; fx_fn_update2_ra): loads five effect textures (5 when
 * one is missing), clears the stage, fills the progress tables of the 64 streams, the 8 shells, the 40 sparks and the
 * 128 orbs (element i at -i * 0x4000 / n; the shells 0x800 apart) and the two rings of 25 points of the shell grid
 * (radius RA_FI_R0 + RA_FI_RD * ring, the outer grid 1.3 / 0.7 times that). Parameters (z164's are the defaults):
 * RA_FI_K78, RA_FI_R0, RA_FI_RD.
 */
#ifndef RA_FI_K78
#define RA_FI_K78 180.0f
#define RA_FI_R0 64.0f
#define RA_FI_RD 20.0f
#endif

#ifndef FX_FN_INIT2_RA_WORK_DEFINED
#define FX_FN_INIT2_RA_WORK_DEFINED
typedef struct FxFnInit2Work_ra {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ u8 pad14[0x44 - 0x14];
    /* 0x0044 */ s32 k44;
    /* 0x0048 */ s32 frame;
    /* 0x004C */ s32 stage;
    /* 0x0050 */ u8 pad50[0x68 - 0x50];
    /* 0x0068 */ s32 fade_prog;
    /* 0x006C */ s32 grow_prog;
    /* 0x0070 */ s16 grown;
    /* 0x0072 */ u8 pad72[2];
    /* 0x0074 */ s32 close_prog;
    /* 0x0078 */ f32 k78;
    /* 0x007C */ u8 c7c[8];
    /* 0x0084 */ s32 prog64[64];
    /* 0x0184 */ s32 lap64[64];
    /* 0x0284 */ u8 pad284[0x468 - 0x284];
    /* 0x0468 */ Vec screen_inner[2][25];
    /* 0x06C0 */ Vec screen_outer[2][25];
    /* 0x0918 */ s32 prog8[8];
    /* 0x0938 */ u8 pad938[0xB18 - 0x938];
    /* 0x0B18 */ s32 prog40[40];
    /* 0x0BB8 */ f32 flicker;
    /* 0x0BBC */ u8 padbbc[0x11BC - 0xBBC];
    /* 0x11BC */ s32 prog128[128];
    /* 0x13BC */ u8 pad13bc[0x14BC - 0x13BC];
    /* 0x14BC */ s32 k14bc;
    /* 0x14C0 */ s32 k14c0;
    /* 0x14C4 */ s32 light_slot;
    /* 0x14C8 */ s32 light_flags;
    /* 0x14CC */ u8 light_color[3];
} FxFnInit2Work_ra;
#endif

static s32 fx_fn_init2_ra(void* unused0, s32 unused1, FxFnInit2Work_ra* w)
{
    u32 stream;
    s32 ring;
    s32 j;
    s32 ang;
    f32 radius;
    f32 zero;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k44 = 0;
    w->frame = 0;
    w->stage = 0;
    w->fade_prog = 0;
    w->grow_prog = 0;
    w->grown = 0;
    w->close_prog = 0;
    w->k78 = RA_FI_K78;
    w->c7c[0] = 0x80;
    w->c7c[1] = 0x70;
    w->c7c[2] = 0x50;
    w->c7c[3] = 0xFF;
    w->c7c[4] = 0x60;
    w->c7c[5] = 0x10;
    w->c7c[7] = 0x60;
    w->c7c[6] = w->c7c[7];
    for (stream = 0; stream < 64; stream++) {
        w->prog64[stream] = ((s32)(stream * -0x4000)) / 64;
        w->lap64[stream] = 0;
    }
    zero = 0.0f;
    for (ring = 0; ring < 2; ring++) {
        radius = RA_FI_R0 + RA_FI_RD * (f32)ring;
        for (j = 0; j <= 24; j++) {
            ang = (j << 16) / 24;
            w->screen_inner[ring][j].x = radius * math_sin(ang);
            w->screen_inner[ring][j].y = zero;
            w->screen_inner[ring][j].z = radius * math_sin(ang + 0x4000);
            if (ring == 0) {
                w->screen_outer[ring][j].x = 1.3f * (radius * math_sin(ang));
                w->screen_outer[ring][j].y = 0.0f;
                w->screen_outer[ring][j].z = 1.3f * (radius * math_sin(ang + 0x4000));
            } else {
                w->screen_outer[ring][j].x = 0.7f * (radius * math_sin(ang));
                w->screen_outer[ring][j].y = 0.0f;
                w->screen_outer[ring][j].z = 0.7f * (radius * math_sin(ang + 0x4000));
            }
        }
    }
    w->prog8[0] = 0;
    w->prog8[1] = -0x800;
    w->prog8[2] = -0x1000;
    w->prog8[3] = -0x1800;
    w->prog8[4] = -0x2000;
    w->prog8[5] = -0x2800;
    w->prog8[6] = -0x3000;
    w->prog8[7] = -0x3800;
    for (stream = 0; stream < 40; stream++) {
        w->prog40[stream] = ((s32)(stream * -0x4000)) / 40;
    }
    w->flicker = 0.0f;
    for (stream = 0; stream < 128; stream++) {
        w->prog128[stream] = ((s32)(stream * -0x4000)) / 128;
    }
    w->k14bc = 0;
    w->k14c0 = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->light_color[0] = 0xFF;
    w->light_color[1] = 0xD0;
    w->light_color[2] = 0;
    return ret;
}
