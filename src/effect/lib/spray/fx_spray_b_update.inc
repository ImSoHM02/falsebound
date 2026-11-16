/*
 * One frame of part B of the spray effects (b004 family): takes the target as the centre, places and draws the ten
 * sprite groups, the six rings and the 96 sparks (with their strips) on a scratch area on the stack, lights the
 * scene (the light fades in until stage 0xFFFF, then out) and advances the progress of all three groups; a group
 * member that runs past 0x4000 starts its next lap, or stays at 0x4000 once the stage is 0xFFFF. With all 112
 * members at the end the stage is 0x10000.
 */
struct FxRings6Work;
struct FxRings6Scratch;
struct FxSwarm96Work;
struct FxSwarm96Scratch;
struct FxStrips96Work;
struct FxStrips96Scratch;
static void fx_rings6_place(void* unused, struct FxRings6Work* w, struct FxRings6Scratch* s);
static void fx_swarm96_place(void* unused, struct FxSwarm96Work* w, struct FxSwarm96Scratch* s);
static void fx_strips96_draw(FxWaveHost230* host, struct FxStrips96Work* w, struct FxStrips96Scratch* s);
static void fx_spray_b_place10(void* unused, FxSprayB* w, FxSprayScratchB* s);
static void fx_spray_b_draw10(FxWaveHost230* host, FxSprayB* w, FxSprayScratchB* s);
static void fx_spray_b_draw6(FxWaveCtl* ctl, FxSprayB* w, FxSprayScratchB* s);

static void fx_spray_b_update(FxWaveCtl* ctl, s32 unused, FxSprayB* w)
{
    FxSprayScratchB sc;
    s32 i;
    s32 fin;

    fin = 0;
    w->center = ctl->dst;
    fx_spray_b_place10(ctl, w, &sc);
    fx_rings6_place(ctl, (struct FxRings6Work*)w, (struct FxRings6Scratch*)&sc);
    fx_swarm96_place(ctl, (struct FxSwarm96Work*)w, (struct FxSwarm96Scratch*)&sc);
    fx_spray_b_draw10((FxWaveHost230*)ctl, w, &sc);
    fx_spray_b_draw6(ctl, w, &sc);
    fx_strips96_draw((FxWaveHost230*)ctl, (struct FxStrips96Work*)w, (struct FxStrips96Scratch*)&sc);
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
    for (i = 0; i < 10; i++) {
        w->prog10[i] += w->rate10;
        if (w->prog10[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog10[i] -= 0x4000;
                w->lap10[i]++;
            } else {
                w->prog10[i] = 0x4000;
                fin++;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        w->prog6[i] += w->rate6;
        if (w->prog6[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog6[i] -= 0x4000;
                w->lap6[i]++;
            } else {
                w->prog6[i] = 0x4000;
                fin++;
            }
        }
    }
    for (i = 0; i < 96; i++) {
        w->prog96[i] += w->rate96;
        if (w->prog96[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog96[i] -= 0x4000;
                w->lap96[i]++;
            } else {
                w->prog96[i] = 0x4000;
                fin++;
            }
        }
    }
    if (fin == 0x70) {
        w->stage = FX_STAGE_DONE;
    }
    w->frame++;
}
