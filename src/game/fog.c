#include <dolphin/mtx.h>
#include <game/fog.h>
#include <game/card.h> /* GAME_OFFSETOF */
#include <sysdolphin/baselib/fog.h>

/* From game/camera.c and game/asset_path.c; move to their headers when those units are matched. */
void cam_get_projection_mtx44(Mtx44 mtx);             /* reads the current GX projection into mtx */
void game_obj_destroy(void* obj);             /* class release + destroy of an HSD object */
int game_obj_ref_dec(void* obj);              /* drops one reference, returns 1 when it was the last */
void fn_80090918(void* p, u8 v, u32 n);  /* memset */

GameFogState game_fog;

int fog_disable(void)
{
    HSD_FogSet(NULL);
    return 1;
}

int fog_apply(void)
{
    if (game_fog.fog == NULL) {
        return 0;
    }
    if (game_fog.fog->fog_adj != NULL) {
        cam_get_projection_mtx44(game_fog.fog->fog_adj->mtx);
    }
    HSD_FogSet(game_fog.fog);
    return 1;
}

int fog_set(int type, GXColor* color, int center, int width, f32 start, f32 end)
{
    GameFogState* f = &game_fog;
    HSD_FogAdjDesc* adj = NULL;

    if (type < 0 || type >= 6) {
        return 0;
    }
    if (color == NULL) {
        return 0;
    }
    if (f->fog != NULL) {
        fog_release(f->fog);
    }
    f->stage_type = type;
    switch (type) {
    case 0:
        type = 0;
        break;
    case 1:
        type = 2;
        break;
    case 2:
        type = 4;
        break;
    case 3:
        type = 5;
        break;
    case 4:
        type = 6;
        break;
    case 5:
        type = 7;
        break;
    }
    if (center >= 0 || width >= 0) {
        f->adj.center = center;
        f->adj.width = width;
        cam_get_projection_mtx44(f->adj.mtx);
        adj = &f->adj;
    }
    {
        HSD_FogDesc desc = { 0 };
        desc.start = start;
        desc.end = end;
        desc.type = type;
        desc.fogadjdesc = adj;
        desc.color = *color;
        f->desc = desc;
    }
    if (type == 0) {
        f->fog = NULL;
    } else {
        f->fog = HSD_FogLoadDesc(&f->desc);
    }
    return 1;
}

void fog_release(HSD_Fog* fog)
{
    if (fog != NULL && game_obj_ref_dec(fog)) {
        game_obj_destroy(fog);
    }
}

int fog_set_simple(int type, GXColor* color, f32 start, f32 end)
{
    return fog_set(type, color, -1, -1, start, end);
}

int fog_init(void)
{
    /* everything up to and including the fog pointer (0x64 bytes on the GameCube; pointers make it larger on x64) */
    fn_80090918(&game_fog, 0, GAME_OFFSETOF(GameFogState, fog) + sizeof(game_fog.fog));
    return 1;
}
