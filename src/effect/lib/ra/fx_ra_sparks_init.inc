/*
 * The 256 sparks of the Ra effects (z164, z182; FxRaSparkWork): the start state, one frame, the placing and the
 * drawing. Each spark starts at one of five attachment points of the first target (spark i at point i % 5) and
 * spirals outwards (fx_dpath_swarm_place's spiral); the draw is fx_orbs_draw_a's rotated textured squares. When the
 * effect closes (stage 0xFFFF) sparks that have not started yet jump to the end; when all 256 are at the end the
 * part is over (stage 0x10000).
 */

/* Start state: two effect textures (5 when the first is missing), the controller's scale, the progress table
 * (spark i at -i * 0x4000 / 256), colour 20 40 B0 30, rate 0x400, spin 0x10 and the spiral sizes. */
static s32 fx_ra_sparks_init(FxWaveCtl* ctl, s32 cmd, FxRaSparkWork* w)
{
    s32 ret;
    int i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    if (NULL != w->tex[0]) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->stage = 0;
    w->frame = 0;
    for (i = 0; i < 256; i++) {
        w->prog[i] = (i * -0x4000) / 256;
        w->laps[i] = 0;
    }
    w->col[0] = 0x20;
    w->col[1] = 0x40;
    w->col[2] = 0xB0;
    w->col[3] = 0x30;
    w->rate = 0x400;
    w->n1324 = 0x152;
    w->spin = 0x10;
    w->c0 = 12.0f;
    w->c1 = 10.0f;
    w->c2 = 32.0f;
    w->c3 = 8.0f;
    return ret;
}
