/*
 * Draws the flares of the z257 family (FxFlareWorkC: the count and the blend mode are work fields, eight more bytes
 * before the phase rate) as fx_flare_draw does the ten of FxFlareWork: textured screen-space quads round the projected
 * position of `s->pos` (the screen copy of the first target's model is the texture). Quad i is the rectangle of half
 * size (grow_x, grow_y) * progress / 0x4000 round the point, shifted against the point's offset from the screen centre
 * and wobbled by two sines of the phase (which advances by 0x3583 and 0x5583 per quad), then clamped to the screen. Two
 * more prims are set up and never drawn.
 */
static void fx_flare_draw_n1(FxWaveHost230* host, FxFlareWorkC* w, FxFlareScratch* s)
{
    GfxPrim dead;
    Vec cen_view;
    Vec screen_c;
    f32 depth;
    f32 screen_x;
    Vec pts[4];
    f32 half_x;
    f32 screen_y;
    s32 i;
    FxQuadT quad;
    s32 wob_phase;
    f32 persp;
    f32 half_y;
    FxQuadCP quad_cp;
    s32 progress;
    f32 wob_dx;
    FxProjSlot24 proj;
    Vec corner_off[4];
    Vec grow;
    f32 wob_dy;
    GfxOT* ot;
    Vec wob;
    f32 shrink;

    wob_phase = w->phase;
    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    quad_cp.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad_cp.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    quad_cp.hdr.count_m1 = 3;
    quad_cp.hdr.tex_layers = 0;
    quad_cp.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    quad_cp.hdr.next = NULL;
    prim_set_mtx(&quad_cp.hdr, 1);
    prim_set_blend_mode(&quad_cp.hdr, 1);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    prim_set_flag_bits(&quad_cp.hdr, 0x40000);
    battle_side_is_cpu(w->side);
    battle_mask_pop(&w->mask, &w->side, &w->mon);
    w->slot = battle_mon_model_slot(w->side, w->mon);
    w->tex = (GameTexBuf*)model_capture_simple(w->slot, 0);
    model_capture_end();
    fx_quad_texture(&quad.q, w->tex, 4, 0, w->blend, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    quad_cp.v[0].color.r = w->col[0];
    quad_cp.v[0].color.g = w->col[1];
    quad_cp.v[0].color.b = w->col[2];
    quad_cp.v[0].color.a = 0x20;
    quad_cp.v[1].color.r = w->col[0];
    quad_cp.v[1].color.g = w->col[1];
    quad_cp.v[1].color.b = w->col[2];
    quad_cp.v[1].color.a = 0x20;
    quad_cp.v[2].color.r = w->col[0];
    quad_cp.v[2].color.g = w->col[1];
    quad_cp.v[2].color.b = w->col[2];
    quad_cp.v[2].color.a = 0x20;
    quad_cp.v[3].color.r = w->col[0];
    quad_cp.v[3].color.g = w->col[1];
    quad_cp.v[3].color.b = w->col[2];
    quad_cp.v[3].color.a = 0x20;
    math_world_to_view(&s->pos, host->view, &proj.pos, &depth);
    cen_view = proj.pos;
    persp = 633.0f / -cen_view.z;
    wob_dx = w->wob_x * persp;
    wob_dy = w->wob_y * persp;
    half_x = w->half_w * persp;
    half_y = w->half_h * persp;
    screen_x = cen_view.x * persp;
    screen_y = cen_view.y * persp;
    screen_c.x = screen_x;
    screen_c.y = screen_y;
    screen_c.z = -633.0f;
    pts[0] = screen_c;
    pts[1] = screen_c;
    pts[2] = screen_c;
    pts[3] = screen_c;
    pts[0].x -= half_x;
    pts[0].y += half_y;
    pts[1].x += half_x;
    pts[1].y += half_y;
    pts[2].x += half_x;
    pts[2].y -= half_y;
    pts[3].x -= half_x;
    pts[3].y -= half_y;
    for (i = 0; i < w->count; i++) {
        quad.q.v[0].color.r = w->col[0];
        quad.q.v[0].color.g = w->col[1];
        quad.q.v[0].color.b = w->col[2];
        quad.q.v[0].color.a = s->alpha[i];
        quad.q.v[1].color.r = w->col[0];
        quad.q.v[1].color.g = w->col[1];
        quad.q.v[1].color.b = w->col[2];
        quad.q.v[1].color.a = s->alpha[i];
        quad.q.v[2].color.r = w->col[0];
        quad.q.v[2].color.g = w->col[1];
        quad.q.v[2].color.b = w->col[2];
        quad.q.v[2].color.a = s->alpha[i];
        quad.q.v[3].color.r = w->col[0];
        quad.q.v[3].color.g = w->col[1];
        quad.q.v[3].color.b = w->col[2];
        quad.q.v[3].color.a = s->alpha[i];
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        grow.x = ((f32)progress * (w->grow_x * persp)) / 16384.0f;
        grow.y = ((f32)progress * (w->grow_y * persp)) / 16384.0f;
        grow.z = 0.0f;
        corner_off[0].x = -grow.x;
        corner_off[0].y = grow.y;
        corner_off[0].z = 0.0f;
        corner_off[1].x = grow.x;
        corner_off[1].y = grow.y;
        corner_off[1].z = 0.0f;
        corner_off[2].x = grow.x;
        corner_off[2].y = -grow.y;
        corner_off[2].z = 0.0f;
        corner_off[3].x = -grow.x;
        corner_off[3].y = -grow.y;
        corner_off[3].z = 0.0f;
        progress = w->prog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        shrink = -(w->grow_x * (f32)progress / 16384.0f);
        grow.x = (shrink * screen_x) / 320.0f;
        shrink = -(w->grow_y * (f32)progress / 16384.0f);
        grow.y = (shrink * screen_y) / 240.0f;
        grow.z = 0.0f;
        PSVECAdd(&grow, &corner_off[0], &corner_off[0]);
        PSVECAdd(&grow, &corner_off[1], &corner_off[1]);
        PSVECAdd(&grow, &corner_off[2], &corner_off[2]);
        PSVECAdd(&grow, &corner_off[3], &corner_off[3]);
        wob.x = wob_dx * math_sin(wob_phase + i * 0x3583);
        wob.y = wob_dy * math_sin(wob_phase + i * 0x5583);
        wob.z = 0.0f;
        PSVECAdd(&wob, &corner_off[0], &corner_off[0]);
        PSVECAdd(&wob, &corner_off[1], &corner_off[1]);
        PSVECAdd(&wob, &corner_off[2], &corner_off[2]);
        PSVECAdd(&wob, &corner_off[3], &corner_off[3]);
        fx_quad_screen_uv(&quad.q, pts, 1.0f);
        if (quad.q.v[0].pos.x < -320.0f) { quad.q.v[0].pos.x = -320.0f; }
        if (quad.q.v[1].pos.x < -320.0f) { quad.q.v[1].pos.x = -320.0f; }
        if (quad.q.v[2].pos.x < -320.0f) { quad.q.v[2].pos.x = -320.0f; }
        if (quad.q.v[3].pos.x < -320.0f) { quad.q.v[3].pos.x = -320.0f; }
        if (320.0f < quad.q.v[0].pos.x) { quad.q.v[0].pos.x = 320.0f; }
        if (320.0f < quad.q.v[1].pos.x) { quad.q.v[1].pos.x = 320.0f; }
        if (320.0f < quad.q.v[2].pos.x) { quad.q.v[2].pos.x = 320.0f; }
        if (320.0f < quad.q.v[3].pos.x) { quad.q.v[3].pos.x = 320.0f; }
        if (quad.q.v[0].pos.y < -240.0f) { quad.q.v[0].pos.y = -240.0f; }
        if (quad.q.v[1].pos.y < -240.0f) { quad.q.v[1].pos.y = -240.0f; }
        if (quad.q.v[2].pos.y < -240.0f) { quad.q.v[2].pos.y = -240.0f; }
        if (quad.q.v[3].pos.y < -240.0f) { quad.q.v[3].pos.y = -240.0f; }
        if (240.0f < quad.q.v[0].pos.y) { quad.q.v[0].pos.y = 240.0f; }
        if (240.0f < quad.q.v[1].pos.y) { quad.q.v[1].pos.y = 240.0f; }
        if (240.0f < quad.q.v[2].pos.y) { quad.q.v[2].pos.y = 240.0f; }
        if (240.0f < quad.q.v[3].pos.y) { quad.q.v[3].pos.y = 240.0f; }
        quad.q.v[0].pos.x += corner_off[0].x;
        quad.q.v[0].pos.y += corner_off[0].y;
        quad.q.v[1].pos.x += corner_off[1].x;
        quad.q.v[1].pos.y += corner_off[1].y;
        quad.q.v[2].pos.x += corner_off[2].x;
        quad.q.v[2].pos.y += corner_off[2].y;
        quad.q.v[3].pos.x += corner_off[3].x;
        quad.q.v[3].pos.y += corner_off[3].y;
        gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * (depth + w->bias[i])));
    }
}
