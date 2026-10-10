/*
 * One frame of the 256-mote whirl of the b015 family (b015, b036, b136, z039): points the effect's transform
 * along the line between two points (the source and the destination, or the host's two later points once the
 * `flag` is set), builds the matrix the draws use, places and draws the motes on a scratch area on the stack and
 * advances every mote's progress by rate + tick * step. A mote that passes the end (0x4000) restarts at the
 * source and counts a lap while the effect runs (mode below 0xFFFF) and otherwise stops there and counts as
 * done; with all 256 done the effect is over (mode 0x10000).
 */
struct FxWaveHost230_fxpartdrawr1;
struct FxPartWork_fxpartdrawr1;
static void fx_part_draw_r1(struct FxWaveHost230_fxpartdrawr1* host, struct FxPartWork_fxpartdrawr1* w, FxPartScratch* s);

static inline void fx_motes256_aim(FxWaveCtl* ctl, Vec* a, Vec* b)
{
    Vec d;
    f32 len;

    PSVECSubtract(b, a, &d);
    len = fx_sqrtf(d.x * d.x + d.z * d.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
    ctl->rz = 0;
}

static void fx_motes256_step(FxWaveCtl* ctl, s32 unused, FxMotes256bWork* w)
{
    FxMotes256bScratch sc;
    Vec b;
    Vec a;
    Vec b2;
    Vec a2;
    Vec rot;
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Mtx m4;
    s32 i;
    s32 fin;

    fin = 0;
    w->center = ctl->src;
    if (w->flag == 0) {
        ctl->pos = ctl->src;
        a = ctl->pos;
        b = ctl->dst;
        fx_motes256_aim(ctl, &a, &b);
    } else {
        ctl->pos = ctl->src;
        a2 = ctl->v8c;
        b2 = ctl->v14c;
        fx_motes256_aim(ctl, &a2, &b2);
    }
    if (ctl->flags & 1) {
        PSMTXCopy(ctl->base, m1);
        if (ctl->flags & 2) {
            fn_800A2A30(m1, &ctl->scale);
        }
        fn_800A2894(m1, &ctl->pos);
        PSMTXConcat(ctl->view, m1, ctl->full);
        if (ctl->flags & 4) {
            MTXRotRad(m2, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
            PSMTXConcat(ctl->full, m2, ctl->full);
        }
    } else {
        PSMTXCopy(ctl->view, m3);
        rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
        rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
        rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
        fn_800A27F8(m4, &ctl->scale, &rot, &ctl->pos);
        PSMTXConcat(m3, m4, ctl->full);
    }
    ctl->flags = 0;
    fx_motes256b_place((FxMotes256bHost*)ctl, w, &sc);
    fx_part_draw_r1((struct FxWaveHost230_fxpartdrawr1*)ctl, (struct FxPartWork_fxpartdrawr1*)w, (FxPartScratch*)&sc);
    for (i = 0; i < 256; i++) {
        if (w->mode >= 0xFFFF && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] = w->k1220 + (w->k1218 * w->k1224 + w->prog[i]);
        }
        if (w->prog[i] > 0x4000) {
            w->start[i] = ctl->src;
            if (w->mode < 0xFFFF) {
                w->prog[i] -= 0x4000;
                w->lap[i] += 1;
            } else {
                fin++;
                w->prog[i] = 0x4000;
            }
        }
    }
    if (fin == 256) {
        w->mode = 0x10000;
    }
    w->k1218++;
}
