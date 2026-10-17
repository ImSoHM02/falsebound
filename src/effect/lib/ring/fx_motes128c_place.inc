/*
 * Places the 128 motes of the b025 family's ribbon: mote i is a point of a vertical spiral (radius k78 * sin(seed),
 * height k68 * i / 128) plus a wobble that always faces the camera (radius k7C * sin(own seed), turned by the
 * camera angle), with two glow sizes k80 + |k84 * sin| and k88 + |k8C * sin| and the same alpha for all motes.
 */
typedef struct FxMotes128cWork {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 frame;
    /* 0x24 */ u8 pad24[0x68 - 0x24];
    /* 0x68 */ f32 k68;
    /* 0x6C */ s32 seed;
    /* 0x70 */ s32 k70;
    /* 0x74 */ u8 pad74[4];
    /* 0x78 */ f32 k78;
    /* 0x7C */ f32 k7C;
    /* 0x80 */ f32 k80;
    /* 0x84 */ f32 k84;
    /* 0x88 */ f32 k88;
    /* 0x8C */ f32 k8C;
    /* 0x90 */ u8 pad90[3];
    /* 0x93 */ u8 amax;
} FxMotes128cWork;

typedef struct FxMotes128cScratch {
    /* 0x000 */ u8 pad0[0x34];
    /* 0x034 */ Vec pts[128];
    /* 0x634 */ f32 size1[128];
    /* 0x834 */ f32 size2[128];
    /* 0xA34 */ u8 alpha[128];
} FxMotes128cScratch;

static void fx_motes128c_place(void* unused, FxMotes128cWork* w, FxMotes128cScratch* s)
{
    s32 c3 = 0x5863;
    s32 c4 = w->seed * w->frame;
    s32 c1 = 0x5423;
    s32 c2 = 0x2356;
    s32 i;
    s32 ang;
    f32 f;
    f32 g;
    Vec v;
    Vec u;
    Vec cam;

    cam_get_eye_angles(&cam);
    ang = -(s32)((32768.0f * cam.y) / 3.1415927f);
    for (i = 0; i < 128; i++) {
        f = w->k78;
        fn_800A99F4(c3 + 0x4000);
        f = f * fn_800A99F4(c3);
        v.x = f * fn_800A99F4(c2);
        v.y = w->k68 * (f32)i * 0.0078125f;
        v.z = f * fn_800A99F4(c2 + 0x4000);
        g = w->k7C * fn_800A99F4(c4);
        u.x = g * fn_800A99F4(ang + 0x4000);
        u.y = g * fn_800A99F4(ang);
        u.z = 0.0f;
        PSVECAdd(&v, &u, &s->pts[i]);
        s->size1[i] = w->k80 + (f32)__fabs(w->k84 * fn_800A99F4(c3));
        c1 += 0x5853;
        g = w->k8C * fn_800A99F4(c2);
        c4 -= c1;
        c3 += 0x2358;
        c2 += 0x5358;
        s->size2[i] = w->k88 + (f32)__fabs(g);
        s->alpha[i] = (w->amax * w->k70) / 16384;
    }
}
