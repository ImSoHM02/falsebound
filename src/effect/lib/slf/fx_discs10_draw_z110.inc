/* Retargeted from fx_discs10_draw_slf (same code at other offsets and constants). */
/*
 * fx_discs16_draw for the 10 discs of the Slifer effects (z163, z181): every disc is drawn once around every target
 * point (the disc offsets are relative), circles of 12 segments.
 */
typedef struct FxSlfDiscsWork_fxdiscs10drawz110 {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ Vec path[6];
    /* 0x084 */ u8 pad84[0x408];
    /* 0x48C */ Vec org[10];
    /* 0x504 */ u8 pad504[0x88];
    /* 0x58C */ u8 col_a[4];
    /* 0x590 */ u8 col_b[4];
} FxSlfDiscsWork_fxdiscs10drawz110;

typedef struct FxSlfDiscsScratch_fxdiscs10drawz110 {
    /* 0x000 */ u8 pad0[0x25FC];
    /* 0x25FC */ f32 zr[10];
    /* 0x2624 */ f32 sin_t[10][2][13];
    /* 0x2A34 */ f32 cos_t[10][2][13];
    /* 0x2E44 */ u8 alpha_a[10];
    /* 0x2E4E */ u8 alpha_b[10];
} FxSlfDiscsScratch_fxdiscs10drawz110;

static void fx_discs10_draw_z110(FxOrb64Ctl* host, FxSlfDiscsWork_fxdiscs10drawz110* w, FxSlfDiscsScratch_fxdiscs10drawz110* s)
{
    FxQuadCP q;
    FxPrim1 dead;
    f32 depth[2];
    f32 bias;
    s32 j;
    s32 m;
    s32 i;
    s32 t;
    Vec c;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (j = 0; j < 10; j++) {
        for (t = 0; t < host->nb; t++) {
        PSVECAdd(&w->path[t], &w->org[j], &c);
        math_world_to_view(&c, host->view, &dead.pos, depth);
        bias = 2.0f * s->zr[j];
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                q.v[0].color.r = w->col_a[0];
                q.v[0].color.g = w->col_a[1];
                q.v[0].color.b = w->col_a[2];
                q.v[0].color.a = s->alpha_a[j];
                q.v[1].color.r = w->col_b[0];
                q.v[1].color.g = w->col_b[1];
                q.v[1].color.b = w->col_b[2];
                q.v[1].color.a = s->alpha_b[j];
                q.v[2].color.r = w->col_b[0];
                q.v[2].color.g = w->col_b[1];
                q.v[2].color.b = w->col_b[2];
                q.v[2].color.a = s->alpha_b[j];
                q.v[3].color.r = w->col_b[0];
                q.v[3].color.g = w->col_b[1];
                q.v[3].color.b = w->col_b[2];
                q.v[3].color.a = s->alpha_b[j];
                for (i = 0; i < 12; i += 2) {
                    q.v[0].pos = dead.pos;
                    q.v[1].pos = dead.pos;
                    q.v[2].pos = dead.pos;
                    q.v[3].pos = dead.pos;
                    q.v[1].pos.x += s->sin_t[j][0][i];
                    q.v[1].pos.y += s->cos_t[j][0][i];
                    q.v[2].pos.x += s->sin_t[j][0][i + 1];
                    q.v[2].pos.y += s->cos_t[j][0][i + 1];
                    q.v[3].pos.x += s->sin_t[j][0][i + 2];
                    q.v[3].pos.y += s->cos_t[j][0][i + 2];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth[0] - bias)));
                }
            } else {
                q.v[0].color.r = w->col_b[0];
                q.v[0].color.g = w->col_b[1];
                q.v[0].color.b = w->col_b[2];
                q.v[0].color.a = s->alpha_b[j];
                q.v[1].color.r = w->col_b[0];
                q.v[1].color.g = w->col_b[1];
                q.v[1].color.b = w->col_b[2];
                q.v[1].color.a = s->alpha_b[j];
                q.v[2].color.r = w->col_b[0];
                q.v[2].color.g = w->col_b[1];
                q.v[2].color.b = w->col_b[2];
                q.v[2].color.a = 0;
                q.v[3].color.r = w->col_b[0];
                q.v[3].color.g = w->col_b[1];
                q.v[3].color.b = w->col_b[2];
                q.v[3].color.a = 0;
                for (i = 0; i < 12; i++) {
                    q.v[0].pos = dead.pos;
                    q.v[1].pos = dead.pos;
                    q.v[2].pos = dead.pos;
                    q.v[3].pos = dead.pos;
                    q.v[0].pos.x += s->sin_t[j][0][i];
                    q.v[0].pos.y += s->cos_t[j][0][i];
                    q.v[1].pos.x += s->sin_t[j][0][i + 1];
                    q.v[1].pos.y += s->cos_t[j][0][i + 1];
                    q.v[2].pos.x += s->sin_t[j][1][i + 1];
                    q.v[2].pos.y += s->cos_t[j][1][i + 1];
                    q.v[3].pos.x += s->sin_t[j][1][i];
                    q.v[3].pos.y += s->cos_t[j][1][i];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth[0] - bias)));
                }
            }
        }
    }
    }
}
