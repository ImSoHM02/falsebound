/*
 * Draws the 128 motes of part P of b110 (placed by fx_burst_p2_place) on both lines, as fx_burst_p_draw: while their progress is
 * inside (0, 0x4000): the point is moved to view space and the quad is a square of the stored glow size turned by an
 * angle that depends on the mote number (0x6580 per mote, 0x6983 per number modulo 5). The texture window of mote i
 * is a cell of an atlas that slides with the frame (cell width times the frame, wrapped at the atlas width, plus
 * the mote number times the cell width). The second quad prim (texture 2) is set up but never drawn.
 */
static void fx_burst_p2_draw(FxWaveHost230* host, FxBurstP2* w, FxBurstP2Scratch* s)
{
    s16 cw;
    s16 tw;
    u8 cr;
    f32 fu1;
    FxProjSlot tmpx;
    FxQuad1C q;
    FxQuad1C q2;
    s32 k;
    f32 fv0;
    f32 fv1;
    s32 i;
    s32 t;
    s16 ch;
    GfxOT* ot;
    f32 cs;
    s16 th;
    u8 cg;
    u8 cb;
    f32 sn;
    GfxPrim dead;
    f32 fu0;
    s16 cell;
    s16 v0;
    s32 seed;
    s32 l;
    f32 sz;
    s16 rem;
    Vec c;
    f32 zr;
    u8 ca;

    cw = w->atlas[4];
    tw = w->atlas[0];
    th = w->atlas[1];
    v0 = w->atlas[3];
    ch = w->atlas[5];
    rem = FX_MOD(cw * w->frame, tw);
    cell = w->atlas[2] + rem;
    ot = fn_800A1998();
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x70;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
    fu0 = (f32)cell / (f32)tw;
    fv0 = (f32)v0 / (f32)th;
    fu1 = (f32)(cell + cw) / (f32)tw;
    fv1 = (f32)(v0 + ch) / (f32)th;
    q.v[0].uv.u = fu0;
    q.v[0].uv.v = fv0;
    q.v[1].uv.v = fv0;
    q.v[3].uv.u = fu0;
    q.v[1].uv.u = fu1;
    q.v[2].uv.u = fu1;
    q.v[2].uv.v = fv1;
    q.v[3].uv.v = fv1;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[2], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    for (l = 0; l < 2; l++) {
        for (i = 0, k = 0; i < 128; i++, k += cw) {
            if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
                cell = w->atlas[2] + FX_MOD(rem + k, tw);
                fu0 = (f32)cell / (f32)tw;
                fu1 = (f32)(cell + cw) / (f32)tw;
                fv0 = (f32)v0 / (f32)th;
                fv1 = (f32)(v0 + ch) / (f32)th;
                q.v[0].uv.u = fu0;
                q.v[0].uv.v = fv0;
                q.v[1].uv.v = fv0;
                q.v[3].uv.u = fu0;
                q.v[1].uv.u = fu1;
                q.v[2].uv.u = fu1;
                q.v[2].uv.v = fv1;
                q.v[3].uv.v = fv1;
                seed = i * 0x6580;
                t = seed + (i % 5) * 0x6983;
                cr = w->col[0];
                cg = w->col[1];
                cb = w->col[2];
                ca = s->alpha1[i];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->pts[l][i], host->view, &tmpx.pos, &zr);
                c = tmpx.pos;
                sz = s->size[i];
                sn = sz * fn_800A99F4(t - 0x2000);
                cs = sz * fn_800A99F4(t + 0x2000);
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
                gfx_submit(&q.hdr, ot, (u32)(4.0f * zr));
            }
        }
    }
}
