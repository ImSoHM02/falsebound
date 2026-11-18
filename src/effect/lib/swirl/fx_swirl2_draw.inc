/*
 * Draws the 64 squares of the second part of effect b118: a camera-facing textured square (turned by an angle
 * that advances per square) for every square whose progress is in (0, 0x4000), cut out of the texture strip
 * (cell i % 3 of a row of tw / tex_w wide cells) and tinted with the state's colour and the placed alpha.
 */
static void fx_swirl2_draw(FxWaveCtl* ctl, FxSwirl2Work* w, FxSwirl2Scratch* s)
{
    FxQuad1C q;
    FxProjSlot proj;
    GfxPrim dead;
    Vec tmp;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 size;
    f32 cell_v;
    f32 v_bot;
    f32 cell_u;
    f32 v_top;
    f32 u_right;
    f32 u_left;
    s32 spin_base;
    s32 spin;
    s32 i;
    GfxOT* ot;
    u8 cr;
    u8 cg;
    u8 ca;
    u8 cb;

    cell_u = (f32)w->tw / w->tex_w;
    cell_v = (f32)w->th / w->tex_h;
    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex0, 0);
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
    v_top = 0.0f;
    v_bot = v_top + cell_v;
    for (i = 0; i < 64; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            u_left = cell_u + (f32)(i % 3) * cell_u;
            u_right = u_left + cell_u;
            q.v[0].uv.u = u_left;
            q.v[3].uv.u = u_left;
            q.v[1].uv.u = u_right;
            q.v[2].uv.u = u_right;
            q.v[0].uv.v = v_top;
            q.v[1].uv.v = v_top;
            q.v[2].uv.v = v_bot;
            q.v[3].uv.v = v_bot;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            spin_base = i * 0x9580;
            spin = spin_base + (i % 5) * 0x1383;
            math_world_to_view(&s->pos[i], ctl->view, &proj.pos, &depth);
            tmp = proj.pos;
            size = s->scale[i];
            dx = size * math_sin(spin - 0x2000);
            dy = size * math_sin(spin + 0x2000);
            q.v[0].pos = tmp;
            q.v[1].pos = tmp;
            q.v[2].pos = tmp;
            q.v[3].pos = tmp;
            q.v[0].pos.x += dx;
            q.v[0].pos.y += dy;
            q.v[1].pos.x -= dy;
            q.v[1].pos.y += dx;
            q.v[2].pos.x -= dx;
            q.v[2].pos.y -= dy;
            q.v[3].pos.x += dy;
            q.v[3].pos.y -= dx;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}
