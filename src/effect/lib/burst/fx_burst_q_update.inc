/*
 * One frame of part Q of the burst effects (b091 family; the b004 family's part B at other sizes): takes the target as
 * the centre, places and draws the 12 rings and the 192 spark pairs (with their strips) on a scratch area on the
 * stack, lights the scene (the light fades in until stage 0xFFFF, then out) and advances the progress of the 32
 * sprite groups (which nothing draws), the rings and the sparks; a member that runs past 0x4000 starts its next lap,
 * or stays at 0x4000 once the stage is 0xFFFF. With all 236 members at the end the stage is 0x10000.
 */
struct FxRings12Work;
struct FxRings12Scratch;
struct FxPairs192Work;
struct FxPairs192Scratch;
static void fx_rings12_place(void* unused, struct FxRings12Work* w, struct FxRings12Scratch* s);
static void fx_pairs192_place(void* unused, struct FxPairs192Work* w, struct FxPairs192Scratch* s);
static void fx_burst_q_rings_draw(FxWaveCtl* ctl, FxBurstQ* w, FxBurstQScratch* s);
static void fx_burst_q_pairs_draw(FxWaveHost230* host, FxBurstQ* w, FxBurstQScratch* s);

static void fx_burst_q_update(FxWaveCtl* ctl, s32 unused, FxBurstQ* w)
{
    FxBurstQScratch sc;
    s32 i;
    s32 fin;

    fin = 0;
    w->center = ctl->dst;
    fx_rings12_place(ctl, (struct FxRings12Work*)w, (struct FxRings12Scratch*)&sc);
    fx_pairs192_place(ctl, (struct FxPairs192Work*)w, (struct FxPairs192Scratch*)&sc);
    fx_burst_q_rings_draw(ctl, w, &sc);
    fx_burst_q_pairs_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < FX_STAGE_DONE) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        w->light_pos = w->center;
        if (w->stage < FX_STAGE_END) {
            if (w->light_lv < 0x4000) {
                w->light_lv += 0x800;
                if (w->light_lv > 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else {
            if (w->light_lv > 0) {
                w->light_lv -= 0x200;
                if (w->light_lv < 0) {
                    w->light_lv = 0;
                }
            }
        }
        col.r = (w->lcol[0] * w->light_lv) / 16384;
        col.g = (w->lcol[1] * w->light_lv) / 16384;
        col.b = (w->lcol[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    for (i = 0; i < 32; i++) {
        w->prog32[i] += w->rate32;
        if (w->prog32[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog32[i] -= 0x4000;
                w->lap32[i]++;
            } else {
                w->prog32[i] = 0x4000;
                fin++;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        w->prog12[i] += w->rate12;
        if (w->prog12[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog12[i] -= 0x4000;
                w->lap12[i]++;
            } else {
                w->prog12[i] = 0x4000;
                fin++;
            }
        }
    }
    for (i = 0; i < 192; i++) {
        w->prog192[i] += w->rate192;
        if (w->prog192[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog192[i] -= 0x4000;
                w->lap192[i]++;
            } else {
                w->prog192[i] = 0x4000;
                fin++;
            }
        }
    }
    if (fin == 0xEC) {
        w->stage = FX_STAGE_DONE;
    }
    w->frame++;
}
