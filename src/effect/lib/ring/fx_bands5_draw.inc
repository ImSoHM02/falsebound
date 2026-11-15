/*
 * Draws the 5 bands of the z064 family's rings while they live (live[g] > 0): each band is 24 untextured quads
 * between an inner and an outer ring of 25 points (screen offsets added to the band's view-space centre), colour B
 * (alpha 0) on the first two corners and colour A (the band's own alpha) on the other two. The quads are sorted
 * by the centre's depth minus one.
 */
typedef struct FxBands5Work {
    /* 0x000 */ u8 pad0[0x1CC];
    /* 0x1CC */ u8 ca[3][5];
    /* 0x1DB */ u8 cb[3][5];
    /* 0x1EA */ u8 pad1ea[0x1F4 - 0x1EA];
    /* 0x1F4 */ s32 live[5];
} FxBands5Work;

typedef struct FxBands5Scratch {
    /* 0x0000 */ u8 pad0[0xCAC];
    /* 0x0CAC */ Vec centre[5];
    /* 0x0CE8 */ f32 x[5][50];
    /* 0x10D0 */ f32 y[5][50];
    /* 0x14B8 */ u8 alpha[5];
} FxBands5Scratch;

static void fx_bands5_draw(FxWaveHost230* host, FxBands5Work* w, FxBands5Scratch* s)
{
    FxQuadCP quad;
    FxProjSlot cen_proj;
    GfxPrim dead;
    f32 depth[2];
    s32 band;
    s32 k;
    s32 m;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    quad.hdr.flags = 0x86;
    quad.hdr.tag = 0x58;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = 0x9B9B9B9Bull;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (band = 0; band < 5; band++) {
        if (w->live[band] > 0) {
            math_world_to_view(&s->centre[band], host->view, &cen_proj.pos, &depth[0]);
            for (m = 0; m < 1; m++) {
            if (m == 0) {
                quad.v[0].color.r = w->cb[0][band];
                quad.v[0].color.g = w->cb[1][band];
                quad.v[0].color.b = w->cb[2][band];
                quad.v[0].color.a = 0;
                quad.v[1].color.r = w->cb[0][band];
                quad.v[1].color.g = w->cb[1][band];
                quad.v[1].color.b = w->cb[2][band];
                quad.v[1].color.a = 0;
                quad.v[2].color.r = w->ca[0][band];
                quad.v[2].color.g = w->ca[1][band];
                quad.v[2].color.b = w->ca[2][band];
                quad.v[2].color.a = s->alpha[band];
                quad.v[3].color.r = w->ca[0][band];
                quad.v[3].color.g = w->ca[1][band];
                quad.v[3].color.b = w->ca[2][band];
                quad.v[3].color.a = s->alpha[band];
            } else {
                quad.v[0].color.r = w->ca[0][band];
                quad.v[0].color.g = w->ca[1][band];
                quad.v[0].color.b = w->ca[2][band];
                quad.v[0].color.a = s->alpha[band];
                quad.v[1].color.r = w->ca[0][band];
                quad.v[1].color.g = w->ca[1][band];
                quad.v[1].color.b = w->ca[2][band];
                quad.v[1].color.a = s->alpha[band];
                quad.v[2].color.r = w->cb[0][band];
                quad.v[2].color.g = w->cb[1][band];
                quad.v[2].color.b = w->cb[2][band];
                quad.v[2].color.a = 0;
                quad.v[3].color.r = w->cb[0][band];
                quad.v[3].color.g = w->cb[1][band];
                quad.v[3].color.b = w->cb[2][band];
                quad.v[3].color.a = 0;
            }
            for (k = 0; k < 24; k++) {
                quad.v[0].pos = cen_proj.pos;
                quad.v[1].pos = cen_proj.pos;
                quad.v[2].pos = cen_proj.pos;
                quad.v[3].pos = cen_proj.pos;
                quad.v[0].pos.x += s->x[band][k];
                quad.v[0].pos.y += s->y[band][k];
                quad.v[1].pos.x += s->x[band][k + 1];
                quad.v[1].pos.y += s->y[band][k + 1];
                quad.v[2].pos.x += s->x[band][k + 26];
                quad.v[2].pos.y += s->y[band][k + 26];
                quad.v[3].pos.x += s->x[band][k + 25];
                quad.v[3].pos.y += s->y[band][k + 25];
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]) - 1);
            }
            }
        }
    }
}
