/*
 * Draws the 64 motes of every shot of the duet family while their progress is inside (0, 0x4000): a square of the
 * stored size turned by an angle that runs with the frame (spin_m) and the mote, in the kind-0 colour with the mote's
 * alpha (texture 1), sorted by depth minus the size.
 */
static void fx_duet_motes_draw(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc)
{
    FxQuad1C q;
    FxPrim1 dead;
    Vec c;
    f32 depth;
    GfxOT* ot;
    s32 n;
    s32 i;
    s32 j;
    s32 ang;
    s32 spin;
    f32 sn;
    f32 sz;
    f32 cs;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    n = w->count;
    spin = w->spin_m * w->frame;
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < n; i++) {
        for (j = 0; j < 64; j++) {
            if (w->prog_m[i][j] > 0 && w->prog_m[i][j] < 0x4000) {
                ang = j * 0x1850 + (j % 3) * 0x850 + spin;
                cr = w->col_m[0];
                cg = w->col_m[1];
                cb = w->col_m[2];
                ca = sc->alpha_m[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&sc->pos_m[i][j], ctl->view, &dead.pos, &depth);
                c = dead.pos;
                sz = sc->size_m[i][j];
                sn = sz * fn_800A99F4(ang - 0x2000);
                cs = sz * fn_800A99F4(ang + 0x2000);
                q.v[0].pos = c;
                q.v[1].pos = c;
                q.v[2].pos = c;
                q.v[3].pos = c;
                q.v[0].pos.x += sn;
                q.v[0].pos.y += cs;
                q.v[1].pos.x -= cs;
                q.v[1].pos.y += sn;
                q.v[2].pos.x -= sn;
                q.v[2].pos.y -= cs;
                q.v[3].pos.x += cs;
                q.v[3].pos.y -= sn;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - sc->size_m[i][j])));
            }
        }
    }
}
