/*
 * Effect module z310 (slot 310 of Z_MODULE.MRG, REL header id 7): a black
 * full-screen fade. The effect starts clear, fades in by 8 alpha steps per
 * frame up to 0x80 (half black), then holds. It never finishes by itself.
 * Protocol and naming: effect/effect.h.
 */
#include <effect/effect.h>
#include <game/gxstate.h>

/* The start of the slot's work area. */
typedef struct Z310Work {
    /* 0x0 */ u8 phase; /* 0 fading in, 1 holding */
    /* 0x1 */ u8 alpha; /* alpha of the black rectangle */
} Z310Work;

void _prolog(void)
{
}

void _epilog(void)
{
}

int _unresolved(Z310Work* work, int cmd)
{
    GfxOT* ot = gfx_get_ot();
    int result = 0;

    if (cmd >= 0) {
        work->phase = 0;
        work->alpha = 0;
        return 0;
    }
    switch (work->phase) {
    case 0:
        if (work->alpha < 0x80) {
            work->alpha += 8;
        } else {
            work->phase++;
            result = 1;
        }
        break;
    case 1:
        break;
    }
    {
        GfxRectPrim q;

        q.hdr.flags = GFX_PRIM_RECT;
        q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
        q.hdr.count_m1 = 1;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X2;
        q.hdr.next = NULL;
        q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_blend_mode(&q.hdr, 0);
        prim_set_mtx(&q.hdr, 2);
        {
            GXColor color = {0, 0, 0, 0};

            color.a = work->alpha;
            q.color = color;
        }
        q.p0.x = -320.0f;
        q.p0.y = -240.0f;
        q.p0.z = 633.0f;
        q.p1.x = 320.0f;
        q.p1.y = 240.0f;
        q.p1.z = 633.0f;
        gfx_submit(&q.hdr, ot, 0);
    }
    return result;
}
