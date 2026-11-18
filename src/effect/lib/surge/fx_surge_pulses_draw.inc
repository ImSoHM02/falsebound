/*
 * Draws the four pulses of the surge effects (advanced by fx_pulses4_step) while they travel: pulse i at progress head
 * (limit = plap + 0x4000) is a two-piece strip along its segment from the point at head / limit back to the points
 * plap / 8 and plap behind it: the head piece widens from 0 to pw0 and fades from (0x20, 0x40, 0xFF) to (0, 0x20,
 * 0xFF), the tail piece narrows from pw0 to pw1 and fades out to blue. Both are sorted by the head's depth.
 */
static void fx_surge_pulses_draw(FxWaveHost230* host, FxSurgeWork* w, FxSurgeScratch* s)
{
    GfxOT* ot;
    FxQuadCP quad;
    Vec out[4];
    Vec pt[3];
    FxPrim1 dead;
    f32 z[4];
    Vec path;
    s32 head;
    s32 mid;
    s32 tail;
    s32 limit;
    s32 i;

    ot = gfx_get_ot();
    limit = w->plap + 0x4000;
    quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 4; i++) {
        head = w->pprog[i];
        if (head <= 0) {
            head = 0;
        } else if (limit <= head) {
            head = limit;
        }
        mid = head - w->plap / 8;
        if (mid < 0) {
            mid = 0;
        }
        tail = head - w->plap;
        if (tail < 0) {
            tail = 0;
        }
        if (head > 0 && head < limit) {
            PSVECSubtract(&w->pend[i], &w->pstart[i], &path);
            pt[0].x = (path.x * (f32)head) / (f32)limit;
            pt[0].y = (path.y * (f32)head) / (f32)limit;
            pt[0].z = (path.z * (f32)head) / (f32)limit;
            pt[1].x = (path.x * (f32)mid) / (f32)limit;
            pt[1].y = (path.y * (f32)mid) / (f32)limit;
            pt[1].z = (path.z * (f32)mid) / (f32)limit;
            pt[2].x = (path.x * (f32)tail) / (f32)limit;
            pt[2].y = (path.y * (f32)tail) / (f32)limit;
            pt[2].z = (path.z * (f32)tail) / (f32)limit;
            PSVECAdd(&w->pstart[i], &pt[0], &pt[0]);
            PSVECAdd(&w->pstart[i], &pt[1], &pt[1]);
            PSVECAdd(&w->pstart[i], &pt[2], &pt[2]);
            math_world_to_view(&pt[0], host->view, &dead.pos, &z[0]);
            pt[0] = dead.pos;
            math_world_to_view(&pt[1], host->view, &dead.pos, &z[1]);
            pt[1] = dead.pos;
            math_world_to_view(&pt[2], host->view, &dead.pos, &z[2]);
            pt[2] = dead.pos;
            fx_strip_quad(out, pt[0], pt[1], &z[0], 0.0f, w->pw0);
            quad.v[0].pos = out[0];
            quad.v[1].pos = out[1];
            quad.v[2].pos = out[2];
            quad.v[3].pos = out[3];
            quad.v[0].color.r = 0;
            quad.v[0].color.g = 0x20;
            quad.v[0].color.b = 0xFF;
            quad.v[0].color.a = 0x80;
            quad.v[1].color.r = 0;
            quad.v[1].color.g = 0x20;
            quad.v[1].color.b = 0xFF;
            quad.v[1].color.a = 0x80;
            quad.v[2].color.r = 0x20;
            quad.v[2].color.g = 0x40;
            quad.v[2].color.b = 0xFF;
            quad.v[2].color.a = 0x80;
            quad.v[3].color.r = 0x20;
            quad.v[3].color.g = 0x40;
            quad.v[3].color.b = 0xFF;
            quad.v[3].color.a = 0x80;
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * z[0]));
            fx_strip_quad(out, pt[1], pt[2], &z[1], w->pw0, w->pw1);
            quad.v[0].pos = out[0];
            quad.v[1].pos = out[1];
            quad.v[2].pos = out[2];
            quad.v[3].pos = out[3];
            quad.v[0].color.r = 0x20;
            quad.v[0].color.g = 0x40;
            quad.v[0].color.b = 0xFF;
            quad.v[0].color.a = 0x80;
            quad.v[1].color.r = 0x20;
            quad.v[1].color.g = 0x40;
            quad.v[1].color.b = 0xFF;
            quad.v[1].color.a = 0x80;
            quad.v[2].color.r = 0;
            quad.v[2].color.g = 0;
            quad.v[2].color.b = 0xFF;
            quad.v[2].color.a = 0;
            quad.v[3].color.r = 0;
            quad.v[3].color.g = 0;
            quad.v[3].color.b = 0xFF;
            quad.v[3].color.a = 0;
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * z[0]));
        }
    }
}
