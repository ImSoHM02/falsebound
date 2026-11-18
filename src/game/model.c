/*
 * game/model.c: Konami's model slot layer on top of HSD (animation, draw requests, loaders).
 *
 * The functions are written in REVERSE address order (the last function of the unit first), like game/light.c, and
 * the unit is built with -inline off,deferred:
 *  - `deferred` emits the functions in reverse source order, which gives the original forward .text layout. It also
 *    creates the read-only templates of local aggregate initialisers (`Vec zero = {...}`) in source order. They land in
 *    reverse address order at the start of .rodata, with the float and string literals after them in code order.
 *  - `off` keeps the three HSD accessors (HSD_JObjSetTranslate/Rotation/Scale) out of line, emitted after their first
 *    user.
 * Helpers must therefore be defined above their first user's definition and called functions further down need a
 * prototype (model.h).
 *
 * The functions marked "placeholder" are unreferenced: the original's code for them was dropped from the link, and they
 * only restore its .rodata (their templates and assert strings). The linker removes them.
 */
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include <game/gdiv.h>
#include <stdio.h>
#include <game/camera.h>
#include <game/dvd_file.h>
#include <game/fog.h>
#include <game/gxstate.h>
#include <game/hsd/jobj.h>
#include <game/light.h>
#include <game/math.h>
#include <game/model.h>
#include <game/sys_init.h>
#include <sysdolphin/baselib/aobj.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/dobj.h>
#include <sysdolphin/baselib/lobj.h>
#include <sysdolphin/baselib/mobj.h>
#include <sysdolphin/baselib/mtx.h>
#include <sysdolphin/baselib/pobj.h>
#include <sysdolphin/baselib/tobj.h>
#include <game/asset_path.h>
#include <game/card_data.h>
#include <game/sin.h>
#include <game/scene.h>

/* Methods of the game's MObj classes (model_mobj1_init / model_mobj0_init install them); the source is in reverse
   address order, see the top. */
HSD_TExp* model_mobj1_make_texp(HSD_MObj* mobj, HSD_TObj* tobj_top, HSD_TExp** list);
int model_mobj0_load(HSD_MObj* mobj, HSD_MObjDesc* desc);

extern ModelSlot* g_model_building;
/* offsets of the 20 scenery models inside Model/BATTLE%02d.MRG, per arena (21 words each) */
extern u32* g_arena_scene_offsets[20];
extern u32* g_stage_scene_offsets[30]; /* the same for Model/LOCAL%02d.MRG, per stage */
extern s32 g_model_pass_active;
extern Vec g_model_bounds_box[2];
extern GXColor g_model_gray;

/* One vertex of the blob shadow: colour first, then position (vtx_prog 0x9B9B9B). */
typedef struct ModelBlobVert {
    GXColor color;
    Vec pos;
} ModelBlobVert;

/* Plain clamp as the original expands it: the maximum is evaluated twice. */
#define MODEL_MAX(a, b) ((a) > (b) ? (a) : (b))
#define MODEL_MIN(a, b) ((a) < (b) ? (a) : (b))
#define MODEL_CLAMP(x, lo, hi) (MODEL_MAX(x, lo) < (hi) ? MODEL_MAX(x, lo) : (hi))

/* Table of pixel engine descriptors indexed by the rendermode bits (vertex colour, XLU, z always, no z update). */
extern HSD_PEDesc g_pe_default_table[16];

/*
 * The game's two HSD MObj subclasses ("custom_hsd_mobj0", "custom_hsd_mobj1", registered in the
 * "custom_class_library"): an HSD_MObj with the owning ModelSlot stored behind it. When the MObj is loaded, mobj0
 * records the slot that model_parse_archive is building (g_model_building). mobj1 also builds the colour/blend
 * effect of the slot (blend_b_cur, color_b_cur) into the MObj's TEV expression.
 */
typedef struct ModelMObj {
    /* 0x00 */ HSD_MObj parent;
    /* 0x20 */ ModelSlot* slot;
} ModelMObj; /* size 0x24 */

extern HSD_MObjInfo g_mobj0_info; /* "custom_hsd_mobj0" */
extern HSD_MObjInfo g_mobj1_info; /* "custom_hsd_mobj1" */

/* Table of the first slot index of each category (0: 0x00..0x13, 1: 0x14..0x27), see ModelSlot.category. */
extern u8 g_model_category_starts[4];

/* Clears the slot table and frees all afterimages. */
s32 model_init_all(void)
{
    u32 i;

    for (i = 0; i < MODEL_SLOT_COUNT; i++) {
        g_model_slots[i] = NULL;
    }
    for (i = 0; i < MODEL_AUX_COUNT; i++) {
        g_model_afterimages[i].slot = -1;
    }
    return 1;
}

/* Creates the model slot with the given index (0..0x27): allocates and clears it, picks its category, sets the
   defaults. 1 = created. */
s32 model_create(s32 slot)
{
    ModelSlot* m;
    s32 category;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    if (g_model_slots[slot] != NULL) {
        return 0;
    }
    m = game_alloc(sizeof(ModelSlot));
    if (m == NULL) {
        return 0;
    }
    g_model_slots[slot] = m;
    game_memset(m, 0, sizeof(ModelSlot));
    category = 0;
    while (slot >= g_model_category_starts[category]) {
        if (slot < g_model_category_starts[category + 1]) {
            break;
        }
        category++;
    }
    m->category = category;
    m->model_id = -1;
    m->model_index = -1;
    m->state = -1;
    m->xform.scale.x = 1.0f;
    m->xform.scale.y = 1.0f;
    m->xform.scale.z = 1.0f;
    {
        GXColor white = { 0x80, 0x80, 0x80, 0x80 };
        m->color_a = white;
    }
    {
        GXColor black = { 0, 0, 0, 0 };
        m->color_b = black;
    }
    m->blend_a = 0;
    m->blend_b = 4;
    m->released = 0;
    m->loading = 0;
    m->visible = 0;
    m->track_bounds = 1;
    m->cull = 1;
    m->blob_shadow = 0;
    m->user_flag = 0;
    m->shadow_pass = 0;
    m->fog = 1;
    m->paused = 0;
    m->has_mask = 0;
    model_reset_state(m);
    model_anim_init(&m->anim);
    return 1;
}

/* Resets the state of a slot for a freshly parsed archive (model_parse_archive / model_load_done call it first). */
void model_reset_state(ModelSlot* m)
{
    u32 i;

    for (i = 0; i < 9; i++) {
        m->anim_length[i] = 0;
    }
    m->joint_count = -1;
    m->pobj_count = -1;
    m->cur_set = -1;
    m->no_anim = 1;
    m->pose_overridden = 1;
    m->stepping = 0;
    m->bounds_dirty = 1;
    m->bounds_valid = 0;
    for (i = 0; i < 16; i++) {
        m->attach_joint[i] = 0x7FFF;
    }
    {
        GXColor zero = { 0, 0, 0, 0 };
        m->color_b_cur = zero;
    }
    m->blend_b_cur = 4;
}

/* Empties the slot (waits for a running load first) and records model_id as the model it is meant to hold. */
s32 model_empty(s32 slot, s32 model_id)
{
    ModelSlot* m;
    s32 irq;
    s32 paused;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->loading) {
        irq = OSEnableInterrupts();
        paused = dvd_loader_pause(1);
        do {
            dvd_loader_step();
        } while (m->loading);
        dvd_loader_pause(paused);
        OSRestoreInterrupts(irq);
    }
    model_release_resources(m);
    m->state = -1;
    m->released = 1;
    m->model_id = model_id;
    m->model_index = monster_from_card_number(model_id);
    return 1;
}

/*
 * Loads the scenery of a scene into slots 0x14..0x27: category 0 = battle arena (Model/BATTLE%02d.MRG), 1 = map
 * stage (Model/LOCAL%02d.MRG). The slots are only reloaded when their models differ from the scene's placements
 * (or force != 0); the old ones are released first. The archive goes into the arena at +0xB70000 - 0x8000 and
 * model_scene_load_done splits it. 1 = request queued.
 */
s32 model_load_scene(s32 category, s32 index, s32 force)
{
    char name[0x80];
    s32 i;
    s32 prev;
    const ArenaDef* adef;
    const ModelPlacement* ap;
    const StageDef* sdef;
    const ModelPlacement* sp;
    ModelSlot* m;
    s32 slot;

    switch (category) {
    case 0:
        adef = arena_def_get(index);
        if (adef != NULL) {
            ap = adef->place;
            if (force == 0) {
                for (i = 0; i < MODEL_PLACEMENTS; i++, ap++) {
                    if (ap->model_id != model_get_id(i + MODEL_SLOT_SCENERY)) {
                        force = 1;
                        break;
                    }
                }
            }
            if (force != 0) {
                ap = adef->place;
                for (i = 0; i < MODEL_PLACEMENTS; i++, ap++) {
                    model_empty(i + MODEL_SLOT_SCENERY, ap->model_id);
                }
                snprintf(name, sizeof(name), "Model/BATTLE%02d.MRG", index);
                prev = dvd_loader_pause(1);
                if (dvd_request_queue((category << 16) | index, 0, name, game_arena_base + 0xB70000 - 0x8000, -1, 0, model_scene_load_done,
                                (void*) (uintptr_t) ((category << 16) | index)) == NULL) {
                    dvd_loader_pause(prev);
                    break;
                }
                for (i = 0; i < MODEL_PLACEMENTS; i++) {
                    slot = i + MODEL_SLOT_SCENERY;
                    m = g_model_slots[slot];
                    if (m != NULL) {
                        m->released = 0;
                        m->owns_file = 0;
                        m->loading = 1;
                    }
                }
                dvd_loader_pause(prev);
                return 1;
            }
        }
        break;
    case 1:
        sdef = stage_def_get(index);
        if (sdef != NULL) {
            sp = sdef->place;
            if (force == 0) {
                for (i = 0; i < MODEL_PLACEMENTS; i++, sp++) {
                    if (sp->model_id != model_get_id(i + MODEL_SLOT_SCENERY)) {
                        force = 1;
                        break;
                    }
                }
            }
            if (force != 0) {
                sp = sdef->place;
                for (i = 0; i < MODEL_PLACEMENTS; i++, sp++) {
                    model_empty(i + MODEL_SLOT_SCENERY, sp->model_id);
                }
                snprintf(name, sizeof(name), "Model/LOCAL%02d.MRG", index);
                prev = dvd_loader_pause(1);
                if (dvd_request_queue((category << 16) | index, 0, name, game_arena_base + 0xB70000 - 0x8000, -1, 0, model_scene_load_done,
                                (void*) (uintptr_t) ((category << 16) | index)) == NULL) {
                    dvd_loader_pause(prev);
                    break;
                }
                for (i = 0; i < MODEL_PLACEMENTS; i++) {
                    slot = i + MODEL_SLOT_SCENERY;
                    m = g_model_slots[slot];
                    if (m != NULL) {
                        m->released = 0;
                        m->owns_file = 0;
                        m->loading = 1;
                    }
                }
                dvd_loader_pause(prev);
                return 1;
            }
        }
        break;
    }
    return 0;
}

/*
 * Completion callback of the scene archive read (req->user = category << 16 | scene index). Cuts the archive into the
 * 20 scenery models (offsets from the table of the scene) and parses each into slots 0x14..0x27. After a failed read
 * the slots are just marked as not loading.
 */
void model_scene_load_done(DvdRequest* req, int ok)
{
    s32 user = (s32) (uintptr_t) req->user;
    s32 category = user >> 16;
    s32 index = user & 0xFFFF;
    u32* p;
    u32 size;
    u32* offsets;
    s32 i;
    ModelSlot* m;
    u32 start;
    s32 slot;
    u32* buf;

    if (ok != 0 && (u32) req->size < 0x20) {
        ok = 0;
    }
    if (ok != 0) {
        if (category >= 2 || category < 0) {
            return;
        }
        offsets = g_arena_scene_offsets[index];
        if (category == 1) {
            offsets = g_stage_scene_offsets[index];
        }
        p = offsets;
        for (i = 0; i < MODEL_PLACEMENTS; i++, p++) {
            slot = i + MODEL_SLOT_SCENERY;
            m = g_model_slots[slot];
            if (m != NULL) {
                start = p[0];
                size = p[1] - start;
                buf = (u32*) ((u8*) req->dest + start);
                if ((p[1] - start) >= 0x20) {
                    model_reset_state(m);
                    if (model_parse_archive(m, buf, size) != 0) {
                        m->state = slot;
                    }
                }
                m->loading = 0;
            }
        }
    } else {
        if (category >= 2 || category < 0) {
            return;
        }
        for (i = 0; i < MODEL_PLACEMENTS; i++) {
            slot = i + MODEL_SLOT_SCENERY;
            m = g_model_slots[slot];
            if (m != NULL) {
                m->loading = 0;
            }
        }
    }
}

/*
 * Loads model `model_id` into the slot (< 0: reload the slot's current id). Category 0 slots read "m%03d.dat" (or
 * their 512 KB part of Model/MONSTER.MRG in the bundled load modes 1 and 2), category 1 slots "stage%04d.dat".
 * Ids from 0x270F on (and unusable combinations) just release the slot. 1 = load started.
 */
s32 model_load(s32 slot, s32 model_id)
{
    char name[0x80];
    ModelSlot* m;
    s32 size = -1;
    s32 offset = 0;
    void* dest = NULL;
    s32 index;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (model_id >= 0) {
        m->model_id = model_id;
        m->model_index = monster_from_card_number(model_id);
    } else {
        model_id = m->model_id;
    }
    if (model_id >= MODEL_ID_NONE) {
        model_empty(slot, model_id);
        return 0;
    }
    switch (m->category) {
    case 0:
        dest = (void*) ((uintptr_t) game_arena_base + 0x170000 + (uintptr_t) (slot << 19) - 0x8000);
        switch (asset_load_mode.mode) {
        case 0:
            snprintf(name, sizeof(name), "m%03d.dat", model_id);
            break;
        case 1:
        case 2:
            index = monster_from_card_number(model_id);
            if (MON_NOT_DEF(index)) {
                model_empty(slot, model_id);
                return 0;
            }
            offset = index << 19;
            size = 0x80000;
            snprintf(name, sizeof(name), "Model/MONSTER.MRG");
#ifdef TARGET_PC
            /* PC: a new monster with a model of its own reads a file of its own (no record past the archive's 187) */
            if (port_mon_model_file(index, name, sizeof(name))) {
                offset = 0;
            }
#endif
            break;
        }
        break;
    case 1:
        switch (asset_load_mode.mode) {
        case 1:
            model_empty(slot, MODEL_ID_NONE);
            return 0;
        case 2:
            model_empty(slot, MODEL_ID_NONE);
            return 0;
        case 0:
        default:
            snprintf(name, sizeof(name), "stage%04d.dat", model_id);
            break;
        }
        break;
    default:
        model_empty(slot, MODEL_ID_NONE);
        return 0;
    }
    return model_request_load(slot, name, dest, size, offset);
}

/*
 * Starts loading the archive `path` (offset/size select a part of it, dest == NULL lets the loader allocate the buffer)
 * for the slot. A load that is still running is waited for first (the loader is drained by hand). 1 = queued.
 */
s32 model_request_load(s32 slot, char* path, void* dest, s32 size, s32 offset)
{
    ModelSlot* m;
    s32 irq;
    s32 prev;
    s32 paused;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->loading) {
        irq = OSEnableInterrupts();
        paused = dvd_loader_pause(1);
        do {
            dvd_loader_step();
        } while (m->loading);
        dvd_loader_pause(paused);
        OSRestoreInterrupts(irq);
    }
    model_release_resources(m);
    m->state = -1;
    m->released = 0;
    prev = dvd_loader_pause(1);
    if (dvd_request_queue(slot, 0, path, dest, size, offset, model_load_done, (void*) (uintptr_t) slot) == NULL) {
        dvd_loader_pause(prev);
        return 0;
    }
    m->owns_file = !dest;
    m->loading = 1;
    dvd_loader_pause(prev);
    return 1;
}

/* Completion callback of the archive read (req->user is the slot index): parses the archive and marks the slot
   loaded. */
void model_load_done(DvdRequest* req, int ok)
{
    s32 slot = (s32) (uintptr_t) req->user;
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return;
    }
    if (ok != 0 && (u32) req->size < 0x20) {
        ok = 0;
    }
    if (ok != 0) {
        model_reset_state(m);
        if (model_parse_archive(m, (u32*) req->dest, req->size) != 0) {
            m->state = slot;
        }
    }
    m->loading = 0;
}

/*
 * Parses the archive that was loaded into file (size bytes, capped by the length word in front of it). Finds the
 * scene data, measures the animation sets (anim_length), builds the joint tree and numbers its joints and pobjs.
 * 0 = the archive is bad.
 */
s32 model_parse_archive(ModelSlot* m, u32* file, u32 size)
{
    ModelSetDesc* desc;
    f32 anim_len;
    f32 mat_len;
    f32 shape_len;
    s32 i;
    s32 j;
    u32 frames;

    m->file = file;
    if (size > *file) {
        size = *file;
    }
    if (HSD_ArchiveParse(&m->archive, (u8*) file, size) < 0) {
        return 0;
    }
    m->scene_data = HSD_ArchiveGetPublicAddress(&m->archive, "scene_data");
    if (m->scene_data->models != NULL) {
        for (i = 0; (desc = m->scene_data->models[i]) != NULL; i++) {
            model_joint_pe_defaults(desc->joint);
            if (desc->anim != NULL) {
                for (j = 0; desc->anim[j] != NULL; j++) {
                    anim_len = 0.0f;
                    model_anim_length(desc->anim[j], &anim_len);
                    frames = (u32) anim_len;
                    if (m->anim_length[j] < frames) {
                        m->anim_length[j] = frames;
                    }
                }
            }
            if (desc->matanim != NULL) {
                for (j = 0; desc->matanim[j] != NULL; j++) {
                    mat_len = 0.0f;
                    model_matanim_length(desc->matanim[j], &mat_len);
                    frames = (u32) mat_len;
                    if (m->anim_length[j] < frames) {
                        m->anim_length[j] = frames;
                    }
                }
            }
            if (desc->shapeanim != NULL) {
                for (j = 0; desc->shapeanim[j] != NULL; j++) {
                    shape_len = 0.0f;
                    model_shapeanim_length(desc->shapeanim[j], &shape_len);
                    frames = (u32) shape_len;
                    if (m->anim_length[j] < frames) {
                        m->anim_length[j] = frames;
                    }
                }
            }
        }
    }
    g_model_building = m;
    m->jobj = model_build_joints(m->scene_data);
    m->joint_count = 0;
    model_find_joint(m->jobj != NULL ? m->jobj->child : NULL, -1, &m->joint_count, NULL);
    m->pobj_count = 0;
    model_for_each_pobj(m->jobj != NULL ? m->jobj->child : NULL, NULL, &m->pobj_count, model_pobj_restore_cull);
    for (i = 0; i < 9; i++) {
        if (m->anim_length[i] != 0) {
            m->anim.set[0] = i;
            break;
        }
    }
    if (m->anim_length[m->anim.set[0]] != 0) {
        m->no_anim = 0;
    }
    return 1;
}

/*
 * Placeholder for dropped code: unreferenced, removed by the linker. The original had code here (probably the
 * loader of the archive's lights, ModelSlot.lobj) that used an lobj.h accessor. Its assert strings "lobj.h" and "lobj"
 * sit in the pool between the class names and "scene_data".
 * Matching shape: docs/hard-functions.md, model_dead_lobj.
 */
u8 model_dead_lobj(HSD_LObj* lobj)
{
    return HSD_LObjGetPriority(lobj);
}

/* Loads the archive's camera; NULL when it has none. */
HSD_CObj* model_load_camera(SceneData* scene_data)
{
    HSD_CObj* cobj = NULL;

    if (scene_data->camera != NULL) {
        cobj = HSD_CObjLoadDesc(scene_data->camera->cobj);
    }
    return cobj;
}

/* Builds the joint tree of the archive: one root with the joint tree of every model set as children. */
HSD_JObj* model_build_joints(SceneData* scene_data)
{
    HSD_JObj* root = NULL;
    HSD_ClassInfo* saved;
    s32 i;

    if (scene_data->models != NULL) {
        saved = NULL;
        if (g_model_building != NULL) {
            saved = HSD_MObjGetDefaultClass();
            HSD_MObjSetDefaultClass(&g_mobj1_info.parent);
        }
        root = HSD_JObjAlloc();
        if (root != NULL) {
            for (i = 0; scene_data->models[i] != NULL; i++) {
                HSD_JObjAddChild(root, HSD_JObjLoadJoint(scene_data->models[i]->joint));
            }
        }
        if (saved != NULL) {
            HSD_MObjSetDefaultClass(saved);
        }
    }
    return root;
}

/* Class init of "custom_hsd_mobj0" (child of hsdMObj): overrides load. */
void model_mobj0_init(void)
{
    hsdInitClassInfo(&g_mobj0_info.parent, &hsdMObj.parent, "custom_class_library", "custom_hsd_mobj0", sizeof(HSD_MObjInfo), sizeof(ModelMObj));
    g_mobj0_info.load = model_mobj0_load;
}

/* load of "custom_hsd_mobj0": the parent's load, then remember the slot that is being built. */
int model_mobj0_load(HSD_MObj* mobj, HSD_MObjDesc* desc)
{
    int result = hsdMObj.load(mobj, desc);

    if (result != 0) {
        return result;
    }
    ((ModelMObj*) mobj)->slot = g_model_building;
    return 0;
}

/* Class init of "custom_hsd_mobj1" (child of mobj0): overrides make_texp. */
void model_mobj1_init(void)
{
    hsdInitClassInfo(&g_mobj1_info.parent, &g_mobj0_info.parent, "custom_class_library", "custom_hsd_mobj1", sizeof(HSD_MObjInfo), sizeof(ModelMObj));
    g_mobj1_info.make_texp = model_mobj1_make_texp;
}

/* make_texp of "custom_hsd_mobj1": the parent's expression combined with the slot's colour (blend_b_cur: 0 modulate, 1
   add, 2 subtract, 3 reverse subtract, 4 none). */
HSD_TExp* model_mobj1_make_texp(HSD_MObj* mobj, HSD_TObj* tobj_top, HSD_TExp** list)
{
    HSD_TExp* orig;
    HSD_TExp* texp;
    ModelSlot* slot;
    s32 blend;
    HSD_TExp* cnst;

    texp = hsdMObj.make_texp(mobj, tobj_top, list);
    orig = texp;
    slot = ((ModelMObj*) mobj)->slot;
    if (slot != NULL) {
        blend = slot->blend_b_cur;
        if (blend != 4) {
            cnst = HSD_TExpCnst(&slot->color_b_cur, HSD_TE_RGB, HSD_TE_U8, list);
            texp = HSD_TExpTev(list);
            switch (blend) {
            case 0:
                HSD_TExpColorOp(texp, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpAlphaOp(texp, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpColorIn(texp, HSD_TE_0, NULL, HSD_TE_RGB, orig, HSD_TE_RGB, cnst, HSD_TE_0, NULL);
                HSD_TExpAlphaIn(texp, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_A, orig);
                break;
            case 1:
                HSD_TExpColorOp(texp, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpAlphaOp(texp, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpColorIn(texp, HSD_TE_RGB, orig, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_RGB, cnst);
                HSD_TExpAlphaIn(texp, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_A, orig);
                break;
            case 2:
                HSD_TExpColorOp(texp, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpAlphaOp(texp, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpColorIn(texp, HSD_TE_RGB, cnst, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_RGB, orig);
                HSD_TExpAlphaIn(texp, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_A, orig);
                break;
            case 3:
                HSD_TExpColorOp(texp, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpAlphaOp(texp, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpColorIn(texp, HSD_TE_RGB, orig, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_RGB, cnst);
                HSD_TExpAlphaIn(texp, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_A, orig);
                break;
            default:
                HSD_TExpColorOp(texp, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpAlphaOp(texp, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1);
                HSD_TExpColorIn(texp, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_RGB, orig);
                HSD_TExpAlphaIn(texp, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_0, NULL, HSD_TE_A, orig);
                break;
            }
        }
    }
    return texp;
}

/* Recompiles the TEV of every material of the tree and adds a TObj made from desc to it. */
void model_retev_tree(HSD_JObj* jobj, HSD_TObjDesc* desc)
{
    HSD_DObj* dobj;

    if (jobj != NULL) {
        if (union_type_dobj(jobj)) {
            for (dobj = jobj->u.dobj; dobj != NULL; dobj = dobj != NULL ? dobj->next : NULL) {
                HSD_MObjCompileTev(dobj->mobj);
                HSD_MObjAddTObj(dobj->mobj, HSD_TObjLoadDesc(desc));
            }
        }
        if (!(jobj->flags & JOBJ_INSTANCE)) {
            for (jobj = jobj != NULL ? jobj->child : NULL; jobj != NULL; jobj = jobj != NULL ? jobj->next : NULL) {
                model_retev_tree(jobj, desc);
            }
        }
    }
}

/* Gives every material of the joint description tree a pixel engine descriptor: the file's own one is made opaque-safe,
   a missing one is taken from g_pe_default_table. */
void model_joint_pe_defaults(HSD_Joint* joint)
{
    HSD_MObjDesc* mobj;
    HSD_DObjDesc* dobj;
    HSD_PEDesc* pe;
    u32 rendermode;
    s32 bits;
    s32 index;

    if (joint != NULL) {
        if (union_type_dobj(joint)) {
            for (dobj = joint->u.dobjdesc; dobj != NULL; dobj = dobj != NULL ? dobj->next : NULL) {
                mobj = dobj->mobjdesc;
                if (mobj != NULL) {
                    pe = mobj->pedesc;
                    rendermode = mobj->rendermode;
                    if (pe != NULL) {
                        bits = 0x46;
                        if (rendermode & RENDER_VERTEX) {
                            bits &= ~4;
                        }
                        pe->flags |= bits;
                        mobj->pedesc->dst_alpha = 0xFF;
                    } else {
                        index = 0;
                        if (rendermode & RENDER_VERTEX) {
                            index |= 1;
                        }
                        if (rendermode & RENDER_XLU) {
                            index |= 2;
                        }
                        if (rendermode & RENDER_ZMODE_ALWAYS) {
                            index |= 4;
                        }
                        if (rendermode & RENDER_NO_ZUPDATE) {
                            index |= 8;
                        }
                        mobj->pedesc = &g_pe_default_table[index];
                    }
                }
            }
        }
        if (!(joint->flags & JOBJ_INSTANCE)) {
            for (joint = joint != NULL ? joint->child : NULL; joint != NULL; joint = joint != NULL ? joint->next : NULL) {
                model_joint_pe_defaults(joint);
            }
        }
    }
}

/* Raises *max to the longest end frame of the joint animations under joint. */
void model_anim_length(HSD_AnimJoint* joint, f32* max)
{

    if (joint->aobjdesc != NULL) {
        if (*max < joint->aobjdesc->end_frame) {
            *max = joint->aobjdesc->end_frame;
        }
    }
    for (joint = joint != NULL ? joint->child : NULL; joint != NULL; joint = joint != NULL ? joint->next : NULL) {
        model_anim_length(joint, max);
    }
}

/* Raises *max to the longest end frame of the material animations under joint (only the first kind present per material
   is read). */
void model_matanim_length(HSD_MatAnimJoint* joint, f32* max)
{
    HSD_MatAnim* mat;
    HSD_TexAnim* tex;
    HSD_ChanAnim* chan;
    HSD_TevRegAnim* reg;

    for (mat = joint->matanim; mat != NULL; mat = mat != NULL ? mat->next : NULL) {
        if (mat->aobjdesc != NULL) {
            if (*max < mat->aobjdesc->end_frame) {
                *max = mat->aobjdesc->end_frame;
            }
        } else if (mat->texanim != NULL) {
            for (tex = mat->texanim; tex != NULL; tex = tex != NULL ? tex->next : NULL) {
                if (tex->aobjdesc != NULL) {
                    if (*max < tex->aobjdesc->end_frame) {
                        *max = tex->aobjdesc->end_frame;
                    }
                }
            }
        } else if (mat->renderanim != NULL) {
            if (mat->renderanim->chananim != NULL) {
                for (chan = mat->renderanim->chananim; chan != NULL; chan = chan != NULL ? chan->next : NULL) {
                    if (chan->aobjdesc != NULL) {
                        if (*max < chan->aobjdesc->end_frame) {
                            *max = chan->aobjdesc->end_frame;
                        }
                    }
                }
            } else if (mat->renderanim->reganim != NULL) {
                for (reg = mat->renderanim->reganim; reg != NULL; reg = reg != NULL ? reg->next : NULL) {
                    if (reg->aobjdesc != NULL) {
                        if (*max < reg->aobjdesc->end_frame) {
                            *max = reg->aobjdesc->end_frame;
                        }
                    }
                }
            }
        }
    }
    for (joint = joint != NULL ? joint->child : NULL; joint != NULL; joint = joint != NULL ? joint->next : NULL) {
        model_matanim_length(joint, max);
    }
}

/* Raises *max to the longest end frame of the shape animations under joint. */
void model_shapeanim_length(HSD_ShapeAnimJoint* joint, f32* max)
{
    HSD_ShapeAnimDObj* dobj;
    HSD_ShapeAnim* shape;

    for (dobj = joint->shapeanimdobj; dobj != NULL; dobj = dobj != NULL ? dobj->next : NULL) {
        for (shape = dobj->shapeanim; shape != NULL; shape = shape != NULL ? shape->next : NULL) {
            if (shape->aobjdesc != NULL) {
                if (*max < shape->aobjdesc->end_frame) {
                    *max = shape->aobjdesc->end_frame;
                }
            }
        }
    }
    for (joint = joint != NULL ? joint->child : NULL; joint != NULL; joint = joint != NULL ? joint->next : NULL) {
        model_shapeanim_length(joint, max);
    }
}

/*
 * Walks the joint tree in traversal order (the count is kept in *counter). index >= 0 returns the joint with that
 * number (calling cb(index, jobj) on it). index == -1 calls cb for every joint and returns NULL.
 */
HSD_JObj* model_find_joint(HSD_JObj* jobj, s32 index, s32* counter, void (*cb)(s32, HSD_JObj*))
{
    HSD_JObj* found;

    if (jobj == NULL) {
        return NULL;
    }
    if (index >= 0 && index == *counter) {
        if (cb != NULL) {
            cb(*counter, jobj);
        }
        return jobj;
    }
    if (index == -1 && cb != NULL) {
        cb(*counter, jobj);
    }
    (*counter)++;
    if (jobj->flags & JOBJ_INSTANCE) {
        return NULL;
    }
    for (jobj = jobj != NULL ? jobj->child : NULL; jobj != NULL; jobj = jobj != NULL ? jobj->next : NULL) {
        found = model_find_joint(jobj, index, counter, cb);
        if (found != NULL) {
            return found;
        }
    }
    return NULL;
}

/* Drops everything the slot holds (archive buffer, camera, lights, joint tree). 1 = it had been loaded. */
s32 model_release_resources(ModelSlot* m)
{
    if (m->owns_file && (uintptr_t) m->file >= (uintptr_t) (game_arena_base + 0xD38000)) {
        game_free(m->file);
    }
    m->file = NULL;
    if (m->state < 0) {
        return 0;
    }
    if (m->cobj != NULL) {
        game_obj_unref(m->cobj);
        m->cobj = NULL;
    }
    if (m->lobj != NULL) {
        HSD_LObjRemoveAll(m->lobj);
        m->lobj = NULL;
    }
    if (m->jobj != NULL) {
        HSD_JObjUnref(m->jobj);
        m->jobj = NULL;
    }
    return 1;
}

/* The slot's model id, -1 when there is no model. */
s32 model_get_id(int slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return -1;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return -1;
    }
    return m->model_id;
}

/* Index of the slot's model in the card-number table, -1 when there is no model. */
s32 model_get_index(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return -1;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return -1;
    }
    return m->model_index;
}

/*
 * Per frame update of a model that is not drawn through model_draw. Settles a pending pose change, steps the
 * animation and pushes the transform into the joint tree. Then refreshes the derived data (bounds centre and corners,
 * attachment point positions).
 */
s32 model_update(s32 slot)
{
    ModelSlot* m;
    ModelAnim* anim;
    ModelXform* xf;
    f32 scale;
    f32 least;
    f32 small;
    s32 counter;
    s32 i;
    u32 k;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->state < 0) {
        return 0;
    }
    if (m->loading) {
        return 0;
    }
    if (m->jobj != NULL) {
        anim = &m->anim;
        xf = &m->xform;
        if (m->pose_overridden) {
            model_select_anim(m, anim->set[0], anim->chan[0].frame, 0.0f);
            model_jobj_anim_all(m);
            m->pose_overridden = 0;
            m->bounds_dirty = 1;
        }
        if (!m->paused) {
            model_tick_anim(m, anim, m->stepping);
            if (anim->dir == 1) {
                m->stepping = 1;
            }
        }
        if (m->bounds_dirty) {
            m->bounds_valid = 0;
            for (k = 0; k < 16; k++) {
                m->attach_joint[k] &= 0x7FFF;
            }
            m->bounds_dirty = 0;
        }
        HSD_JObjSetScale(m->jobj, &xf->scale);
        HSD_JObjSetRotation(m->jobj, (Quaternion*) &xf->rot);
        HSD_JObjSetTranslate(m->jobj, &xf->pos);
        scale = xf->scale.x < xf->scale.y ? xf->scale.x : xf->scale.y;
        least = scale;
        if (scale > xf->scale.z) {
            least = xf->scale.z;
        }
        small = least >= 0.0f ? least : -least;
        if (small > 0.000001f) {
            if (model_get_joint_pos(slot, 1, &m->center) != 0) {
                if (m->track_bounds) {
                    counter = 0;
                    g_model_bounds_box[0] = m->center;
                    g_model_bounds_box[1] = m->center;
                    model_find_joint(m->jobj != NULL ? m->jobj->child : NULL, -1, &counter, model_bounds_joint_cb);
                    m->bounds[0] = g_model_bounds_box[0];
                    m->bounds[1] = g_model_bounds_box[1];
                }
                m->bounds_valid = 1;
            } else {
                m->bounds_valid = 0;
            }
            for (i = 0; i < 16; i++) {
                if ((m->attach_joint[i] & 0x7FFF) < 0x7FFF) {
                    if (model_get_joint_pos(slot, m->attach_joint[i] & 0x7FFF, &m->attach_pos[i]) != 0) {
                        m->attach_joint[i] |= 0x8000;
                    } else {
                        m->attach_joint[i] &= 0x7FFF;
                    }
                }
            }
        } else {
            m->bounds_valid = 0;
            for (k = 0; k < 16; k++) {
                m->attach_joint[k] &= 0x7FFF;
            }
        }
    }
    return 1;
}

/* Queues the model with default arguments (model_draw_request). */
s32 model_draw_request_default(s32 slot, s32 sorted)
{
    return model_draw_request(slot, NULL, NULL, -1, NULL, -1, NULL, NULL, NULL, NULL, sorted, NULL);
}

/*
 * Queues a draw of the model for the ordering table instead of drawing it now. Culls what is not visible, packs the
 * arguments that differ from the slot's own into a ModelDrawReq and hands it to model_draw_queue.
 */
s32 model_draw_request(s32 slot, ModelAnim* anim, ModelXform* xform, s32 blend_a, GXColor* color_a, s32 blend_b, GXColor* color_b,
                u8* mask, void (*cb)(void), void (*cb2)(void), s32 sorted, Vec* pos)
{
    ModelDrawReq req;
    ModelSlot* m;
    s32 skip = 0;
    f32 scale;
    f32 least;
    f32 small;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->state < 0) {
        return 0;
    }
    if (m->loading) {
        return 0;
    }
    if (!m->visible) {
        return 0;
    }
    if (xform == NULL) {
        xform = &m->xform;
    }
    scale = xform->scale.x < xform->scale.y ? xform->scale.x : xform->scale.y;
    least = scale;
    if (scale > xform->scale.z) {
        least = xform->scale.z;
    }
    small = least >= 0.0f ? least : -least;
    if (small <= 0.000001f) {
        skip = 1;
    }
    if (color_a != NULL) {
        if (color_a->a == 0) {
            skip = 1;
        }
    } else if (m->color_a.a == 0) {
        skip = 1;
    }
    if (model_is_in_view(slot, NULL, NULL, 0.0f) == 0) {
        skip = 1;
    }
    if (skip != 0) {
        if (anim == NULL) {
            model_draw_afterimages(slot);
        }
        return 1;
    }
    req.xform = *xform;
    if (anim != NULL) {
        req.anim = *anim;
        req.has_anim = 1;
    } else {
        req.has_anim = 0;
    }
    if (mask != NULL) {
        mem_copy_bytes(req.mask, mask, 0x20);
        req.has_mask = 1;
    } else if (m->has_mask) {
        mem_copy_bytes(req.mask, m->mask, 0x20);
        req.has_mask = 1;
    } else {
        req.has_mask = 0;
    }
    if (color_a != NULL || (blend_a >= 0 && m->blend_a != blend_a)) {
        if (color_a != NULL) {
            req.color_a = *color_a;
        } else {
            req.color_a = m->color_a;
        }
        if (blend_a >= 0) {
            req.blend_a = blend_a;
        } else {
            req.blend_a = m->blend_a;
        }
        req.has_color_a = 1;
    } else {
        req.has_color_a = 0;
    }
    if (color_b != NULL || (blend_b >= 0 && m->blend_b != blend_b)) {
        if (color_b != NULL) {
            req.color_b = *color_b;
        } else {
            req.color_b = m->color_b;
        }
        if (blend_b >= 0) {
            req.blend_b = blend_b;
        } else {
            req.blend_b = m->blend_b;
        }
        req.has_color_b = 1;
    } else {
        req.has_color_b = 0;
    }
    req.cb = cb;
    req.cb2 = cb2;
    req.slot = m;
    return model_draw_queue(&req, sorted, pos);
}

/*
 * Queues a copy of req as a deferred call of model_draw_queued_cb in the ordering table. With `sorted` the priority is
 * the depth of pos times 4 (pos NULL: the bounds centre moved along with the model). Otherwise the command is flagged
 * (0x20000) and goes to the last bucket.
 */
s32 model_draw_queue(ModelDrawReq* req, s32 sorted, Vec* pos)
{
    GfxCmd cmd;
    ModelDrawReq* copy;
    ModelSlot* m;
    u32 prio;
    Vec center;

    copy = game_alloc(sizeof(ModelDrawReq));
    m = req->slot;
    prio = -1;
    if (copy == NULL) {
        return 0;
    }
    *copy = *req;
    cmd.hdr.flags = 8;
    cmd.hdr.tag = 0x18;
    cmd.hdr.count_m1 = 0;
    cmd.hdr.tex_layers = 0;
    cmd.hdr.vtx_prog = 0;
#ifdef TARGET_PC
    cmd.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    cmd.hdr.next = NULL;
#endif
    cmd.fn = model_draw_queued_cb;
    cmd.arg = (uintptr_t) copy;
    if (sorted != 0) {
        if (pos == NULL) {
            if (m->bounds_valid) {
                center = m->center;
                pos = &center;
                center.x += copy->xform.pos.x - m->xform.pos.x;
                center.y += copy->xform.pos.y - m->xform.pos.y;
                center.z += copy->xform.pos.z - m->xform.pos.z;
            } else {
                pos = &copy->xform.pos;
            }
        }
        prio = 4.0f * math_view_depth(0, pos);
    } else {
        cmd.hdr.flags |= GFX_PRIM_OVERLAY;
    }
    gfx_submit(&cmd.hdr, gfx_get_ot(), prio);
    return 1;
}

/* Replays a queued draw request (model_draw_queue made it) and frees it. */
void model_draw_queued_cb(uintptr_t arg)
{
    ModelDrawReq* req = (ModelDrawReq*) arg;
    ModelSlot* m = req->slot;
    ModelAnim* anim = NULL;
    u8* mask = NULL;
    GXColor* color_a = NULL;
    GXColor* color_b = NULL;
    s32 blend_a = -1;
    s32 blend_b = -1;

    if (req->has_anim) {
        anim = &req->anim;
    } else {
        model_draw_afterimages(m->state);
    }
    if (req->has_mask) {
        mask = req->mask;
    }
    if (req->has_color_a) {
        color_a = &req->color_a;
        blend_a = req->blend_a;
    }
    if (req->has_color_b) {
        color_b = &req->color_b;
        blend_b = req->blend_b;
    }
    model_draw(m, anim, &req->xform, blend_a, color_a, blend_b, color_b, mask, req->cb, req->cb2, 1, 0);
    model_pass_end();
    game_free(req);
}

/*
 * Draws one model now. blend_a/color_a and blend_b/color_b (NULL/-1 = the slot's own) are the two colour effects. When
 * either is active the model is drawn into the capture pass (model_pass_begin) and composited back by
 * model_pass_composite. anim and xform (NULL = the slot's own) override the pose. mask masks the culling flags of the
 * pobjs. cb runs after the capture copy, cb2 before the composite. center != 0 sizes the composite quad to the model's
 * sphere. keep is passed on to model_pass_capture.
 */
s32 model_draw(ModelSlot* m, ModelAnim* anim, ModelXform* xform, s32 blend_a, GXColor* color_a, s32 blend_b, GXColor* color_b,
                u8* mask, void (*cb)(void), void (*cb2)(void), s32 center, s32 keep)
{
    s32 slot = m->state;
    s32 shadow = 0;
    s32 capture;
    f32 scale;
    f32 least;
    f32 small;
    Vec joint;
    Vec* at;

    if (m->shadow_pass && light_shadow_drawn() != 0) {
        shadow = 1;
    }
    shadow = shadow != 0;
    capture = 0;
    if (m->jobj == NULL) {
        return 0;
    }
    if (xform == NULL) {
        xform = &m->xform;
    }
    scale = xform->scale.x < xform->scale.y ? xform->scale.x : xform->scale.y;
    least = scale;
    if (scale > xform->scale.z) {
        least = xform->scale.z;
    }
    small = least >= 0.0f ? least : -least;
    if (small <= 0.000001f) {
        return 1;
    }
    if (color_a == NULL) {
        color_a = &m->color_a;
    }
    if (color_a->a == 0) {
        return 1;
    }
    if (blend_a < 0) {
        blend_a = m->blend_a;
    }
    if (color_b == NULL) {
        color_b = &m->color_b;
    }
    if (blend_b < 0) {
        blend_b = m->blend_b;
    }
    if (blend_a != 0 || color_a->r != 0x80 || color_a->g != 0x80 || color_a->b != 0x80 || color_a->a != 0x80 || cb != NULL ||
        cb2 != NULL) {
        if (model_pass_begin() != 0) {
            capture = 1;
        } else {
            return 0;
        }
    } else {
        model_pass_clear_quad(1);
        model_pass_end();
    }
    if (!m->no_anim) {
        if (anim != NULL) {
            model_select_anim(m, anim->set[0], anim->chan[0].frame, 0.0f);
            model_jobj_anim_all(m);
            model_tick_anim(m, anim, 0);
            m->pose_overridden = 1;
        } else if (m->pose_overridden) {
            model_select_anim(m, m->anim.set[0], m->anim.chan[0].frame, 0.0f);
            model_jobj_anim_all(m);
            model_tick_anim(m, &m->anim, 0);
            m->pose_overridden = 0;
            m->bounds_dirty = 1;
        }
    }
    if (capture != 0) {
        model_pass_capture(cb, keep);
    }
    if (mask == NULL && m->has_mask) {
        mask = m->mask;
    }
    if (m->fog) {
        fog_apply();
    }
    if (mask != NULL) {
        model_set_cull_flags(slot, mask, 1);
    }
    if (shadow != 0) {
        model_set_shadow_flag(m->jobj, 1);
    }
    if (m->blend_b_cur != blend_b || m->color_b_cur.r != color_b->r || m->color_b_cur.g != color_b->g ||
        m->color_b_cur.b != color_b->b || m->color_b_cur.a != color_b->a) {
        m->blend_b_cur = blend_b;
        m->color_b_cur = *color_b;
        model_retev_tree(m->jobj, 0);
    }
    HSD_JObjSetScale(m->jobj, &xform->scale);
    HSD_JObjSetRotation(m->jobj, (Quaternion*) &xform->rot);
    HSD_JObjSetTranslate(m->jobj, &xform->pos);
    HSD_JObjDispAll(m->jobj, NULL, 5, 0);
    HSD_JObjDispAll(m->jobj, NULL, 2, 0);
    if (shadow != 0) {
        model_set_shadow_flag(m->jobj, 0);
    }
    if (mask != NULL) {
        model_set_cull_flags(slot, NULL, 0);
    }
    if (m->fog) {
        fog_disable();
    }
    if (capture != 0) {
        at = NULL;
        if (center != 0 && blend_a < 4) {
            at = &xform->pos;
            if (model_get_joint_pos(slot, 1, &joint) != 0) {
                at = &joint;
            }
        }
        model_pass_composite(blend_a, color_a, blend_b, color_b, cb2, at);
    }
    return 1;
}

/* Sets or clears RENDER_SHADOW on every mobj under jobj. */
void model_set_shadow_flag(HSD_JObj* jobj, s32 on)
{
    HSD_MObj* mobj;
    HSD_DObj* dobj;

    if (jobj == NULL) {
        return;
    }
    if (union_type_dobj(jobj)) {
        for (dobj = jobj->u.dobj; dobj != NULL; dobj = dobj != NULL ? dobj->next : NULL) {
            mobj = dobj->mobj;
            if (mobj != NULL) {
                if (on != 0) {
                    mobj->rendermode |= RENDER_SHADOW;
                } else {
                    mobj->rendermode &= ~RENDER_SHADOW;
                }
            }
        }
    }
    if (jobj->flags & JOBJ_INSTANCE) {
        return;
    }
    for (jobj = jobj != NULL ? jobj->child : NULL; jobj != NULL; jobj = jobj != NULL ? jobj->next : NULL) {
        model_set_shadow_flag(jobj, on);
    }
}

/* Grows the bounds box g_model_bounds_box by the world position of a joint (depth >= 1, not a spline/particle joint,
   not hidden). */
void model_bounds_joint_cb(s32 depth, HSD_JObj* jobj)
{
    Vec pos;

    if (depth < 1 || jobj == NULL) {
        return;
    }
    if ((jobj->flags & (JOBJ_JOINT1 | JOBJ_JOINT2)) || (jobj->flags & JOBJ_HIDDEN)) {
        return;
    }
    HSD_JObjSetupMatrix(jobj);
    HSD_MtxGetTranslate(jobj->mtx, &pos);
    if (g_model_bounds_box[0].x > pos.x) {
        g_model_bounds_box[0].x = pos.x;
    }
    if (g_model_bounds_box[0].y > pos.y) {
        g_model_bounds_box[0].y = pos.y;
    }
    if (g_model_bounds_box[0].z > pos.z) {
        g_model_bounds_box[0].z = pos.z;
    }
    if (g_model_bounds_box[1].x < pos.x) {
        g_model_bounds_box[1].x = pos.x;
    }
    if (g_model_bounds_box[1].y < pos.y) {
        g_model_bounds_box[1].y = pos.y;
    }
    if (g_model_bounds_box[1].z < pos.z) {
        g_model_bounds_box[1].z = pos.z;
    }
}

/* Starts the colour and blend capture pass when EFB copy texture 1 exists. Returns 1 when the pass is active. */
s32 model_pass_begin(void)
{
    if (g_model_pass_active == 0 && tex_slot_get(1) != NULL) {
        g_model_pass_active = 1;
    }
    return g_model_pass_active;
}

/* Copies the frame into EFB copy texture 1 (and 2 unless `keep`) with the 2D state set up, then calls cb. */
void model_pass_capture(void (*cb)(void), s32 keep)
{
    if (g_model_pass_active != 0) {
        gfx_set_2d_state();
        gfx_cmd_color_update(1);
        gfx_cmd_alpha_update(1);
        gfx_set_z_mode(3);
        tex_slot_capture(1, 1, 1);
        if (keep == 0) {
            tex_slot_capture(2, 0, 1);
        }
        gfx_set_z_mode(-1);
        gfx_cmd_alpha_update(-1);
        gfx_cmd_color_update(-1);
        if (cb != NULL) {
            cb();
        }
        gfx_invalidate_hsd_state();
    }
}

/*
 * Placeholder for dropped code: unreferenced, removed by the linker. Its templates (a zero colour and a quad
 * texture/UV pair with colour 0x80808000) sit in .rodata between those of model_pass_composite and model_reset_state.
 * Matching shape: docs/hard-functions.md, model_dead_quad.
 */
void model_dead_quad(DrawQuad* q, GXColor* c)
{
    GXColor zero = { 0, 0, 0, 0 };
    DrawQuadTex tex = { { 0x80, 0x80, 0x80, 0x00 }, 0.0f, 0.0f };
    DrawQuadUV uv = { 1.0f, 1.0f };

    *c = zero;
    q->tex0 = tex;
    q->uv1 = uv;
}

/* Composites the captured pass over the frame: a full-screen quad (or one the size of the model's sphere when `center`
   is given). */
void model_pass_composite(s32 blend_a, GXColor* color_a, s32 blend_b, GXColor* color_b, void (*cb2)(void), Vec* center)
{
    DrawQuad q;
    f32 w = 8282.59f;
    f32 h = 6211.943f;
    f32 z = 16383.999f;

    if (g_model_pass_active != 0) {
        gfx_set_2d_state();
        if (cb2 != NULL) {
            cb2();
        }
        tex_slot_capture(3, 0, 1);
        q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
        q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
        q.layers = 1;
        q.extra = 0;
        q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
        q.vtx_prog_hi = 0;
        q.next = 0;
        q.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_slot_tex_keep_mode((GfxPrim*) &q, 1, 0);
        prim_set_mtx((GfxPrim*) &q, 2);
        {
            DrawQuadTex tex0 = { { 0x7F, 0x7F, 0x7F, 0x80 }, 0.0f, 0.0f };
            DrawQuadUV uv1 = { 1.0f, 1.0f };

            q.tex0 = tex0;
            q.x0 = -w;
            q.y0 = -h;
            q.z0 = z;
            q.uv1 = uv1;
            q.x1 = w;
            q.y1 = h;
            q.z1 = z;
        }
        gfx_set_dither(0);
        gfx_draw_prim((GfxPrim*) &q);
        gfx_set_dither(-1);
        if (blend_a < 4) {
            if (center != NULL) {
                f32 depth;
                f32 scale;
                f32 hw;
                f32 hh;

                model_pass_clear_quad(0);
                depth = math_view_depth(0, center);
                scale = depth / 633.0f;
                q.z0 = depth;
                q.z1 = depth;
                hw = 320.0f * scale;
                hh = 240.0f * scale;
                q.x1 = hw;
                q.y1 = hh;
                q.x0 = -hw;
                q.y0 = -hh;
            }
            prim_set_blend_mode((GfxPrim*) &q, blend_a);
            prim_set_slot_tex_keep_mode((GfxPrim*) &q, 3, 0);
            q.tex0.color = *color_a;
            gfx_draw_prim((GfxPrim*) &q);
        } else {
            model_pass_clear_quad(0);
        }
        gfx_invalidate_hsd_state();
    }
}

/* Quad that covers the screen (Z texture on, colour update off): the capture pass is cleared with it. */
void model_pass_clear_quad(s32 restore)
{
    DrawQuad q;
    f32 w = 8282.59f;
    f32 h = 6211.943f;
    f32 z = 16383.999f;

    if (g_model_pass_active != 0) {
        if (restore != 0) {
            gfx_set_2d_state();
        }
        q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
        q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
        q.layers = 1;
        q.extra = 0;
        q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
        q.vtx_prog_hi = 0;
        q.next = 0;
        q.flags |= GFX_PRIM_Z_ALWAYS | GFX_PRIM_Z_WRITE;
        prim_set_slot_tex_keep_mode((GfxPrim*) &q, 2, 0);
        prim_set_mtx((GfxPrim*) &q, 2);
        {
            DrawQuadTex tex0 = { { 0x80, 0x80, 0x80, 0x80 }, 0.0f, 0.0f };
            DrawQuadUV uv1 = { 1.0f, 1.0f };

            q.tex0 = tex0;
            q.x0 = -w;
            q.y0 = -h;
            q.z0 = z;
            q.uv1 = uv1;
            q.x1 = w;
            q.y1 = h;
            q.z1 = z;
        }
        gfx_cmd_color_update(0);
        GXSetZTexture(GX_ZT_REPLACE, GX_TF_Z24X8, 0);
        gfx_draw_prim((GfxPrim*) &q);
        GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z24X8, 0);
        gfx_cmd_color_update(-1);
        if (restore != 0) {
            gfx_invalidate_hsd_state();
        }
    }
}

/* Ends the capture pass. */
void model_pass_end(void)
{
    if (g_model_pass_active != 0) {
        g_model_pass_active = 0;
    }
}

/*
 * Advances the animation state of one model by one logic tick (advance != 0) and
 * re-poses its joint tree. Channel 0 drives the HSD animation. Channel 1 is the
 * animation being faded out; it is blended in through a temporary joint tree.
 * The step is scaled by the number of retraces per frame (sys_frame_retraces_get), so
 * animations run in 60 Hz time.
 */
void model_tick_anim(ModelSlot* m, ModelAnim* a, s32 advance)
{
    f32 dt;
    f32 step;
    f32 length;
    f32 frame;
    f32 length1;
    f32 step1;
    f32 zero = 0.0f;
    s32 wrapped;
    HSD_JObj* blend_jobj;

    dt = (f32) sys_frame_retraces_get();
    if (advance != 0) {
        if (m->anim_length[a->set[0]] != 0) {
            step = a->chan[0].speed * dt;
            length = (f32) m->anim_length[a->set[0]];
            if (a->dir != 0) {
                switch (a->set[0]) {
                case 7:
                    if (a->chan[0].frame >= 10.0f) {
                        if (a->hold_frames < 15) {
                            step = 0.0f;
                            a->hold_frames++;
                        }
                    }
                    break;
                case 8:
                    if (a->chan[0].frame >= length) {
                        a->dir = 0;
                    }
                    break;
                }
            }
            if (a->dir == 1) {
                frame = a->chan[0].frame + step;
                a->chan[0].frame = frame;
                if (frame >= length) {
                    a->chan[0].frame = zero + (a->chan[0].frame - length);
                    if (a->set[1] < 0 && a->set[0] != a->set[2]) {
                        a->set[0] = a->set[2];
                        a->hold_frames = 0;
                        model_select_anim(m, a->set[0], a->chan[0].frame, 0.0f);
                    } else {
                        model_set_anim_rate(m, step);
                    }
                } else {
                    model_set_anim_rate(m, step);
                }
                model_jobj_anim_all(m);
            } else if (a->dir == -1) {
                frame = a->chan[0].frame - step;
                a->chan[0].frame = frame;
                if (frame <= zero) {
                    a->chan[0].frame = length - (zero - a->chan[0].frame);
                    if (a->set[1] < 0 && a->set[0] != a->set[2]) {
                        a->set[0] = a->set[2];
                        a->chan[0].frame = (f32) m->anim_length[a->set[0]];
                        a->hold_frames = 0;
                        model_select_anim(m, a->set[0], a->chan[0].frame, 0.0f);
                    } else {
                        model_set_anim_frames(m, -1.0f, -1.0f, a->chan[0].frame, 0.0f);
                    }
                } else {
                    model_set_anim_frames(m, -1.0f, -1.0f, a->chan[0].frame, 0.0f);
                }
                model_jobj_anim_all(m);
            } else {
                a->chan[0].frame = MODEL_CLAMP(a->chan[0].frame, zero, length);
            }
        }
    }
    if (a->set[1] >= 0) {
        if (m->anim_length[a->set[1]] != 0) {
            if (advance != 0) {
                wrapped = 0;
                step1 = a->chan[1].speed * dt;
                length1 = (f32) m->anim_length[a->set[1]];
                if (a->dir == 1) {
                    frame = a->chan[1].frame + step1;
                    a->chan[1].frame = frame;
                    if (frame >= length1) {
                        wrapped = 1;
                        a->chan[1].frame = zero + (a->chan[1].frame - length1);
                    }
                } else if (a->dir == -1) {
                    frame = a->chan[1].frame - step1;
                    a->chan[1].frame = frame;
                    if (frame <= zero) {
                        wrapped = 1;
                        a->chan[1].frame = length1 - (zero - a->chan[1].frame);
                    }
                } else {
                    a->chan[1].frame = MODEL_CLAMP(a->chan[1].frame, zero, length1);
                }
                if (wrapped != 0) {
                    if (a->set[1] == 5 || a->set[1] == 6) {
                        a->set[1] = 4;
                    } else if (a->set[1] != 0 && a->set[1] != 4) {
                        a->set[1] = 0;
                    }
                }
                a->chan[0].weight = (f32) a->fade_pos / (f32) a->fade_len;
                if (++a->fade_pos >= a->fade_len) {
                    a->set[1] = -1;
                    a->chan[0].weight = 1.0f;
                    a->fade_pos = 0;
                }
                a->chan[1].weight = 1.0f - a->chan[0].weight;
            }
            if (a->set[1] >= 0) {
                g_model_building = NULL;
                blend_jobj = model_build_joints(m->scene_data);
                if (blend_jobj != NULL) {
                    model_attach_anim(blend_jobj, m->scene_data, a->set[1], a->chan[1].frame, 0.0f);
                    HSD_JObjAnimAll(blend_jobj);
                    model_jobj_blend_tree(m->jobj != NULL ? m->jobj->child : NULL, blend_jobj != NULL ? blend_jobj->child : NULL, a->chan[0].weight,
                                a->chan[1].weight);
                    HSD_JObjUnref(blend_jobj);
                }
            }
        }
    }
}

/* Switches the model to animation `set`, restarting it unless it is already the current one. */
s32 model_select_anim(ModelSlot* m, s32 set, f32 frame, f32 rate)
{
    if (set < 0 || set >= 9) {
        return 0;
    }
    if (m->anim_length[set] == 0) {
        return 0;
    }
    if (m->cur_set == set) {
        model_set_anim_frames(m, -1.0f, -1.0f, frame, rate);
    } else {
        model_attach_anim(m->jobj, m->scene_data, set, frame, rate);
        m->cur_set = set;
    }
    return 1;
}

/* Adds animation set `set` of the scene's camera to cobj and starts it. */
s32 model_attach_cam_anim(HSD_CObj* cobj, SceneData* scene_data, s32 set, f32 frame, f32 rate)
{
    HSD_CameraAnim** anim;
    s32 count;

    if (set < 0 || set >= 9) {
        return 0;
    }
    if (cobj != NULL && scene_data->camera != NULL) {
        anim = scene_data->camera->anim;
        count = 0;
        if (anim != NULL) {
            for (; count <= set && anim[count] != NULL; count++) {
            }
        }
        if (count > set) {
            HSD_CObjAddAnim(cobj, anim[set]);
            model_anim_set_frames(COBJ_TYPE, cobj, 0.0f, -1.0f, frame, rate);
            return 1;
        }
    }
    return 0;
}

/* Attaches animation set `set` of every model set of scene_data to the joint tree under jobj, then starts it. */
s32 model_attach_anim(HSD_JObj* jobj, SceneData* scene_data, s32 set, f32 frame, f32 rate)
{
    HSD_JObj* cur;
    ModelSetDesc* desc;
    s32 i;
    s32 found;
    s32 anim_count;
    s32 mat_count;
    s32 shape_count;

    if (set < 0 || set >= 9) {
        return 0;
    }
    if (jobj != NULL && scene_data->models != NULL) {
        cur = jobj != NULL ? jobj->child : NULL;
        found = 0;
        for (i = 0; scene_data->models[i] != NULL; i++) {
            desc = scene_data->models[i];
            anim_count = 0;
            mat_count = 0;
            shape_count = 0;
            if (desc->anim != NULL) {
                for (; anim_count <= set && desc->anim[anim_count] != NULL; anim_count++) {
                }
            }
            if (desc->matanim != NULL) {
                for (; mat_count <= set && desc->matanim[mat_count] != NULL; mat_count++) {
                }
            }
            if (desc->shapeanim != NULL) {
                for (; shape_count <= set && desc->shapeanim[shape_count] != NULL; shape_count++) {
                }
            }
            if (anim_count > set || mat_count > set || shape_count > set) {
                HSD_JObjAddAnimAll(cur, anim_count > set ? desc->anim[set] : NULL, mat_count > set ? desc->matanim[set] : NULL,
                                   shape_count > set ? desc->shapeanim[set] : NULL);
                found = 1;
            }
            cur = cur != NULL ? cur->child : NULL;
        }
        if (found) {
            model_anim_set_frames(JOBJ_TYPE, jobj, 0.0f, -1.0f, frame, rate);
            return 1;
        }
    }
    return 0;
}

/* Sets the animation rate of every AObj of the model's joint tree. */
void model_set_anim_rate(ModelSlot* m, f32 rate)
{
    model_anim_set_rate(JOBJ_TYPE, m->jobj, rate);
}

/* Sets the rate of every AObj under an HSD object. */
void model_anim_set_rate(HSD_Type type, void* obj, f32 rate)
{
    HSD_ForeachAnim(obj, type, ALL_TYPE_MASK, HSD_AObjSetRate, AOBJ_ARG_AF, rate);
}

/* Per-AObj callback of model_anim_set_frames: args holds rewind, end, current frame and rate; negative values are left
   alone. */
void model_aobj_set_frames_cb(HSD_AObj* aobj, f32* args)
{
    f32 value;

    if (aobj != NULL) {
        value = args[0];
        if (value >= 0.0f) {
            aobj->rewind_frame = value;
        }
        value = args[1];
        if (value >= 0.0f) {
            aobj->end_frame = value;
        }
        value = args[2];
        if (value >= 0.0f) {
            if (value > aobj->end_frame) {
                value = aobj->end_frame;
            }
            HSD_AObjReqAnim(aobj, value);
        }
        value = args[3];
        if (value >= 0.0f) {
            aobj->framerate = value;
        }
    }
}

/* Sets the rewind, end and current frame and the rate of every AObj of the joint tree. */
void model_set_anim_frames(ModelSlot* m, f32 rewind, f32 end, f32 frame, f32 rate)
{
    model_anim_set_frames(JOBJ_TYPE, m->jobj, rewind, end, frame, rate);
}

/* Calls model_aobj_set_frames_cb(aobj, args) for every animation object under obj; args[i] < 0 leaves a value alone. */
void model_anim_set_frames(HSD_Type type, void* obj, f32 rewind, f32 end, f32 frame, f32 rate)
{
    f32 args[4];

    args[0] = rewind;
    args[1] = end;
    args[2] = frame;
    args[3] = rate;
    HSD_ForeachAnim(obj, type, ALL_TYPE_MASK, model_aobj_set_frames_cb, AOBJ_ARG_AV, args);
}

/* Applies the current animation frame to the whole joint tree. Returns 1. */
s32 model_jobj_anim_all(ModelSlot* m)
{
    HSD_JObjAnimAll(m->jobj);
    return 1;
}

/* Weighted sum a * wa + b * wb. */
f32 model_lerp2(f32 a, f32 wa, f32 b, f32 wb)
{
    return a * wa + b * wb;
}

/* Weighted blend of two angles in radians, taking the short way round. */
f32 model_blend_angle(f32 a, f32 wa, f32 b, f32 wb)
{
    s32 ai;
    s32 bi;
    s32 diff;

    ai = (s32) (32768.0f * a / 3.1415927f) & 0xFFFF;
    bi = (s32) (32768.0f * b / 3.1415927f) & 0xFFFF;
    diff = bi - ai;
    if (diff > 0x8000) {
        bi -= 0x10000;
    } else if (diff < -0x8000) {
        bi += 0x10000;
    }
    return 3.1415927f * ((f32) ai * wa + (f32) bi * wb) / 32768.0f;
}

/* Blends the local transforms of two joint trees into the first one: a = a * wa + b * wb. */
void model_jobj_blend_tree(HSD_JObj* a, HSD_JObj* b, f32 wa, f32 wb)
{
    Vec trans;
    Vec rot;
    Vec scale;

    if (a == NULL || b == NULL) {
        return;
    }
    scale.x = model_lerp2(a->scale.x, wa, b->scale.x, wb);
    scale.y = model_lerp2(a->scale.y, wa, b->scale.y, wb);
    scale.z = model_lerp2(a->scale.z, wa, b->scale.z, wb);
    rot.x = model_blend_angle(a->rotate.x, wa, b->rotate.x, wb);
    rot.y = model_blend_angle(a->rotate.y, wa, b->rotate.y, wb);
    rot.z = model_blend_angle(a->rotate.z, wa, b->rotate.z, wb);
    trans.x = model_lerp2(a->translate.x, wa, b->translate.x, wb);
    trans.y = model_lerp2(a->translate.y, wa, b->translate.y, wb);
    trans.z = model_lerp2(a->translate.z, wa, b->translate.z, wb);
    HSD_JObjSetScale(a, &scale);
    HSD_JObjSetRotation(a, (Quaternion*) &rot);
    HSD_JObjSetTranslate(a, &trans);
    if ((a->flags & JOBJ_INSTANCE) || (b->flags & JOBJ_INSTANCE)) {
        return;
    }
    a = a != NULL ? a->child : NULL;
    b = b != NULL ? b->child : NULL;
    while (a != NULL && b != NULL) {
        model_jobj_blend_tree(a, b, wa, wb);
        a = a != NULL ? a->next : NULL;
        b = b != NULL ? b->next : NULL;
    }
}

/* Animation sets 3 and 4 fall back to 1 and 0 when the model lacks them. */
s32 model_resolve_set(ModelSlot* m, s32 set)
{
    if (set == 3 && monster_slot_mask_bit(m->model_index, 1) == 0) {
        set = 1;
    }
    if (set == 4 && monster_slot_mask_bit(m->model_index, 0) == 0) {
        set = 0;
    }
    return set;
}

/* Ground blob shadow: a 32 step triangle fan in the XZ plane under the model's bounds, black in the middle, transparent
   at the rim. */
s32 model_blob_shadow(s32 slot)
{
    struct {
        GfxPrim hdr;
        ModelBlobVert v[3];
        u8 tail[0x10];
    } p;
    Vec bounds[2];
    ModelSlot* m;
    GfxOT* ot;
    f32 rx;
    f32 rz;
    s32 angle;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (model_is_loaded(slot) == 0) {
        return 0;
    }
    if (!m->blob_shadow) {
        return 0;
    }
    if (model_get_bounds_recorded(slot, bounds) != 0) {
        ot = gfx_get_ot();
        rx = (bounds[1].x - bounds[0].x) / 2.0f;
        rz = (bounds[1].z - bounds[0].z) / 2.0f;
        p.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_TRIANGLES;
        p.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X3;
        p.hdr.count_m1 = 2;
        p.hdr.tex_layers = 0;
        p.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X3;
#ifdef TARGET_PC
        p.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
        p.hdr.next = NULL;
#endif
        p.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_blend_mode(&p.hdr, 0);
        {
            GXColor color = { 0, 0, 0, 0x80 };
            p.v[0].color = color;
        }
        p.v[0].pos.x = (bounds[0].x + bounds[1].x) / 2.0f;
        p.v[0].pos.y = 0.0f;
        p.v[0].pos.z = (bounds[0].z + bounds[1].z) / 2.0f;
        {
            GXColor color = { 0, 0, 0, 0 };
            p.v[1].color = color;
        }
        {
            GXColor color = { 0, 0, 0, 0 };
            p.v[2].color = color;
        }
        p.v[2].pos.x = p.v[0].pos.x + rx;
        p.v[2].pos.y = 0.0f;
        p.v[2].pos.z = p.v[0].pos.z;
        for (angle = 0x800; angle <= 0x10000; angle += 0x800) {
            p.v[1].pos = p.v[2].pos;
            p.v[2].pos.x = p.v[0].pos.x + rx * math_sin(angle + 0x4000);
            p.v[2].pos.z = p.v[0].pos.z + rz * math_sin(angle);
            gfx_submit(&p.hdr, ot, -1);
        }
    }
    return 1;
}

/* Draws a model now with its own pose and transform. */
void* model_capture_simple(s32 slot, s32 flag)
{
    return model_capture(slot, NULL, NULL, 4, 0, NULL, NULL, 0, flag);
}

void* model_capture(s32 slot, ModelAnim* anim, ModelXform* xform, s32 blend_b, GXColor* color_b, u8* mask, void (*cb)(void),
                  void (*cb2)(void), s32 flag)
{
    ModelSlot* m;
    s32 blend = -1;
    s32 drawn;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return NULL;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return NULL;
    }
    if (model_is_loaded(slot) == 0) {
        return NULL;
    }
    if (flag != 0) {
        blend = 4;
    }
    gfx_invalidate_hsd_state();
    drawn = model_draw(m, anim, xform, blend, &g_model_gray, blend_b, color_b, mask, cb, cb2, 1, 0);
    gfx_set_2d_state();
    if (drawn != 0) {
        return tex_slot_get(3);
    }
    return NULL;
}

/* The texture of texture slot `index`. */
void* fx_tex_slot_get(s32 index)
{
    return tex_slot_get(index);
}

/* Ends the capture pass (model_pass_end). */
void model_capture_end(void)
{
    model_pass_end();
}

/* Starts an afterimage of a model that fades from one colour to another over `life` frames. */
s32 model_spawn_afterimage(s32 slot, u16 life, s32 blend, GXColor* color_from, GXColor* color_to, u8* mask, s32 flag)
{
    ModelAux* aux;
    ModelSlot* m;
    ModelXform* xform;
    Vec* center;
    f32 scale;
    f32 least;
    f32 small;
    s32 i;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (model_is_visible(slot) == 0) {
        return 0;
    }
    if (m->category != 0) {
        return 0;
    }
    xform = &m->xform;
    scale = xform->scale.x < xform->scale.y ? xform->scale.x : xform->scale.y;
    least = scale;
    if (scale > xform->scale.z) {
        least = xform->scale.z;
    }
    small = least >= 0.0f ? least : -least;
    if (small <= 0.000001f) {
        return 0;
    }
    for (i = 0; i < MODEL_AUX_COUNT; i++) {
        aux = &g_model_afterimages[i];
        if (aux->slot >= 0) {
            continue;
        }
        center = (Vec*) xform;
        if (m->bounds_valid) {
            center = &m->center;
        }
        aux->center = *center;
        aux->xform = *xform;
        aux->anim = m->anim;
        if (mask != NULL) {
            mem_copy_bytes(aux->mask, mask, 0x20);
            aux->has_mask = 1;
        } else {
            aux->has_mask = 0;
        }
        if (color_from != NULL) {
            aux->color_from = *color_from;
        } else {
            aux->color_from.r = m->color_a.r;
            aux->color_from.g = m->color_a.g;
            aux->color_from.b = m->color_a.b;
            aux->color_from.a = 0x80;
        }
        if (color_to != NULL) {
            aux->color_to = *color_to;
        } else {
            aux->color_to.r = m->color_a.r;
            aux->color_to.g = m->color_a.g;
            aux->color_to.b = m->color_a.b;
            aux->color_to.a = 0;
        }
        aux->blend = blend >= 0 ? blend : m->blend_a;
        aux->life = life > 1 ? life : 1;
        aux->age = 0;
        aux->flag10 = flag;
        aux->slot = slot;
        return 1;
    }
    return 0;
}

/* Draws and ages the afterimages of a model (all of them when slot < 0), then flushes the draw. */
void model_draw_afterimages(s32 slot)
{
    ModelAux* aux;
    s32 drawn = 0;
    s32 i;
    s32 cur;
    GXColor color;
    u8* mask;
    u16 age;
    u16 life;
    u16 rest;

    aux = &g_model_afterimages[MODEL_AUX_COUNT - 1];
    for (i = MODEL_AUX_COUNT - 1; i >= 0; i--, aux--) {
        cur = aux->slot;
        if (cur < 0) {
            continue;
        }
        if (slot < 0) {
            if (!aux->flag10) {
                continue;
            }
        } else if (aux->flag10) {
            continue;
        }
        if (slot >= 0 && cur != slot) {
            continue;
        }
        if (model_is_in_view(cur, NULL, NULL, 0.0f) != 0) {
            age = aux->age;
            life = aux->life;
            rest = life - age;
            color.r = GAME_DIV((aux->color_from.r * rest + aux->color_to.r * age), life);
            color.g = GAME_DIV((aux->color_from.g * rest + aux->color_to.g * age), life);
            color.b = GAME_DIV((aux->color_from.b * rest + aux->color_to.b * age), life);
            color.a = GAME_DIV((aux->color_from.a * rest + aux->color_to.a * age), life);
            mask = NULL;
            if (aux->has_mask) {
                mask = aux->mask;
            }
            if (aux->flag10) {
                model_draw_request(aux->slot, &aux->anim, NULL, aux->blend, &color, -1, 0, mask, NULL, 0, 1, &aux->center);
            } else if (g_model_slots[aux->slot] != NULL) {
                model_draw(g_model_slots[aux->slot], &aux->anim, &aux->xform, aux->blend, &color, -1, 0, mask, NULL, 0, 0,
                            drawn);
                drawn = 1;
            }
        }
        if (++aux->age >= aux->life) {
            aux->slot = -1;
        }
    }
    if (drawn != 0) {
        model_pass_clear_quad(1);
        model_pass_end();
    }
}

/* Whether a sphere around the model lies between the near and far planes and on the 640 by 480 screen. */
s32 model_is_in_view(s32 slot, Vec* offset, Mtx view, f32 scale)
{
    ModelSlot* m;
    Vec pos;
    Vec cam;
    f32 depth;
    f32 radius;
    f32 x;
    f32 y;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (model_is_visible(slot) == 0) {
        return 0;
    }
    if (m->category != 0) {
        return 1;
    }
    if (!m->cull) {
        return 1;
    }
    if (model_get_center(slot, &pos) != 0) {
        radius = model_get_radius_bounds(slot);
        if (radius > 0.0f) {
            if (scale) {
                radius /= (scale >= 0.0f) ? scale : -scale;
            }
            if (offset != NULL) {
                pos.x += offset->x;
                pos.y += offset->y;
                pos.z += offset->z;
            }
            math_world_to_view(&pos, view, &cam, &depth);
            if (depth + radius < 0.1f || depth - radius > 16383.999f) {
                return 0;
            }
            depth = (depth >= 0.0f) ? depth : -depth;
            x = (633.0f * cam.x) / depth;
            y = (633.0f * cam.y) / depth;
            radius *= 633.0f / depth;
            if (x + radius < -320.0f || x - radius > 320.0f || y + radius < -240.0f || y - radius > 240.0f) {
                return 0;
            }
        }
    }
    return 1;
}

/* Whether the slot holds a model (state >= 0). */
s32 model_is_loaded(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    return m->state >= 0;
}

/* Whether the slot's archive is still loading. */
s32 model_is_loading(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    return m->loading != 0;
}

/* Whether the model is loaded, not loading and visible. */
s32 model_is_visible(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->state < 0) {
        return 0;
    }
    if (m->loading) {
        return 0;
    }
    return m->visible != 0;
}

/* Shows or hides the model. The flag setters below return 1, or 0 for an empty or invalid slot. */
s32 model_set_visible(s32 slot, s32 on)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->visible = on != 0;
    return 1;
}

/* The visible flag alone. */
s32 model_get_visible_flag(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    return m->visible != 0;
}

/* Makes model_update record the bounds corners every update. */
s32 model_set_track_bounds(s32 slot, s32 on)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->track_bounds = on != 0;
    return 1;
}

/* Makes the model take part in the visibility test. */
s32 model_set_cull(s32 slot, s32 on)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->cull = on != 0;
    return 1;
}

/* Draws the ground blob shadow under the model. */
s32 model_set_blob_shadow(s32 slot, s32 on)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->blob_shadow = on != 0;
    return 1;
}

/* Marks the model as a shadow caster for light_shadow_prepass. */
s32 model_set_user_flag(s32 slot, s32 on)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->user_flag = on != 0;
    return 1;
}

/* Whether the model is a shadow caster. */
s32 model_get_user_flag(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    return m->user_flag != 0;
}

/* Marks the model's materials for the shadow pass while it runs. */
s32 model_set_shadow_pass(s32 slot, s32 on)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->shadow_pass = on != 0;
    return 1;
}

/* Draws the model with fog. */
s32 model_set_fog(s32 slot, s32 on)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->fog = on != 0;
    return 1;
}

/* Stops model_update from stepping the animation. */
s32 model_set_paused(s32 slot, s32 on)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->paused = on != 0;
    return 1;
}

/* Resets an animation state to idle: set 0, speed 0.5, a 10-frame fade. */
s32 model_anim_init(ModelAnim* anim)
{
    if (anim == NULL) {
        return 0;
    }
    anim->chan[0].speed = 0.5f;
    anim->chan[0].frame = 0.0f;
    anim->chan[0].weight = 1.0f;
    anim->chan[1].speed = 0.5f;
    anim->chan[1].frame = 0.0f;
    anim->chan[1].weight = 0.0f;
    anim->set[0] = 0;
    anim->set[1] = -1;
    anim->set[2] = 0;
    anim->dir = 1;
    anim->fade_len = 10;
    anim->fade_pos = 0;
    anim->hold_frames = 0;
    return 1;
}

/* Animation set of channel 0. */
s32 model_get_set0(s32 slot)
{
    return model_get_set(slot, 0);
}

/* Animation set of channel 0, 1 or 2; -1 on error. */
s32 model_get_set(s32 slot, s32 channel)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return -1;
    }
    if (channel < 0 || channel >= 3) {
        return -1;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return -1;
    }
    return m->anim.set[channel];
}

/* Sets the set the model returns to when an animation ends. Returns 0 when the model has no such animation. */
s32 model_set_default_set(s32 slot, s32 set)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    if (set < 0 || set >= 9) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    set = model_resolve_set(m, set);
    if (m->anim_length[set] == 0) {
        return 0;
    }
    m->anim.set[2] = set;
    return 1;
}

/* Cross-fades to animation `set` over 10 frames. */
s32 model_play_set(s32 slot, s32 set)
{
    return model_cross_fade(slot, set, 10);
}

/* Cross-fades to animation `set` over `duration` frames. */
s32 model_cross_fade(s32 slot, s32 set, s32 duration)
{
    ModelSlot* m;
    ModelAnim* anim;
    ModelAnimChan* back;
    s8* set0;
    s8* set1;
    u32 length;
    f32 frames;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    if (set < 0 || set >= 9) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->no_anim) {
        return 0;
    }
    anim = &m->anim;
    back = &anim->chan[1];
    set0 = &anim->set[0];
    set1 = &anim->set[1];
    set = model_resolve_set(m, set);
    length = m->anim_length[set];
    if (length != 0) {
        frames = length;
        *back = anim->chan[0];
        *set1 = *set0;
        *set0 = set;
        if (anim->dir == -1) {
            anim->chan[0].frame = frames;
        } else {
            anim->chan[0].frame = 0.0f;
        }
        anim->chan[0].weight = 0.0f;
        back->weight = 1.0f - anim->chan[0].weight;
        anim->fade_len = duration;
        anim->fade_pos = 0;
        anim->hold_frames = 0;
        m->pose_overridden = 1;
        m->stepping = 0;
    } else {
        return 0;
    }
    return 1;
}

/* Swaps the two animation channels with a 10-frame fade. */
s32 model_swap_anim_default(s32 slot)
{
    return model_swap_anim(slot, 10);
}

/* Swaps the two animation channels, fading over `duration` frames. */
s32 model_swap_anim(s32 slot, s32 duration)
{
    ModelSlot* m;
    ModelAnim* anim;
    ModelAnimChan front;
    s8 set;
    ModelAnimChan* back;
    s8* set0;
    s8* set1;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->no_anim) {
        return 0;
    }
    anim = &m->anim;
    set0 = &anim->set[0];
    back = &anim->chan[1];
    set1 = &anim->set[1];
    if (*set0 >= 0 && (set = *set1) >= 0) {
        front = *back;
        *back = anim->chan[0];
        anim->chan[0] = front;
        *set1 = *set0;
        *set0 = set;
        anim->fade_pos = (u8) ((f32) (anim->fade_pos * duration) / (f32) anim->fade_len);
        anim->fade_len = duration;
        anim->fade_pos = anim->fade_len - anim->fade_pos;
        anim->hold_frames = 0;
        m->pose_overridden = 1;
        m->stepping = 0;
    } else {
        return 0;
    }
    return 1;
}

/* Plays animation `set` at once, without a fade. */
s32 model_play_anim(s32 slot, s32 set)
{
    ModelSlot* m;
    ModelAnim* anim;
    s8* set0;
    s8* set1;
    u32 length;
    f32 frames;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    if (set < 0 || set >= 9) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->no_anim) {
        return 0;
    }
    anim = &m->anim;
    set0 = &anim->set[0];
    set1 = &anim->set[1];
    set = model_resolve_set(m, set);
    length = m->anim_length[set];
    if (length != 0) {
        frames = length;
        *set1 = -1;
        *set0 = set;
        if (anim->dir == -1) {
            anim->chan[0].frame = frames;
        } else {
            anim->chan[0].frame = 0.0f;
        }
        anim->chan[0].weight = 1.0f;
        anim->hold_frames = 0;
        m->pose_overridden = 1;
        m->stepping = 0;
    } else {
        return 0;
    }
    return 1;
}

/* Playback direction: 1 forward, -1 backward, 0 stop at the ends; -1 on error. */
s32 model_get_dir(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return -1;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return -1;
    }
    return m->anim.dir;
}

/* Sets the playback direction. */
s32 model_set_dir(s32 slot, s32 dir)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->anim.dir = dir;
    return 1;
}

/* Sets the speed of channel 0. */
s32 model_set_speed0(s32 slot, f32 speed)
{
    return model_set_speed(slot, 0, speed);
}

/* Sets the per-tick speed of a channel; a negative speed means 0.5. */
s32 model_set_speed(s32 slot, s32 channel, f32 speed)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    if (channel < 0 || channel >= 2) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->anim.set[channel] < 0) {
        return 0;
    }
    if (speed < 0.0f) {
        speed = 0.5f;
    }
    m->anim.chan[channel].speed = speed;
    return 1;
}

/* Frame count of animation `set` (the current set when negative); -1 on error. */
s32 model_get_anim_length(s32 slot, s32 set)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return -1;
    }
    if (set < 0) {
        set = model_get_set0(slot);
    }
    if (set < 0 || set >= 9) {
        return -1;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return -1;
    }
    return m->anim_length[set];
}

/* Current frame of channel 0. */
f32 model_get_frame0(s32 slot)
{
    return model_get_frame(slot, 0);
}

/* Current frame of a channel; -1.0 when the channel is empty. */
f32 model_get_frame(s32 slot, s32 channel)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return -1.0f;
    }
    if (channel < 0 || channel >= 2) {
        return -1.0f;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return -1.0f;
    }
    if (m->anim.set[channel] < 0) {
        return -1.0f;
    }
    return m->anim.chan[channel].frame;
}

/* Sets the frame of channel 0. */
s32 model_set_frame0(s32 slot, f32 frame)
{
    return model_set_frame(slot, 0, frame);
}

/* Sets a channel's frame, clamped to the animation's length. */
s32 model_set_frame(s32 slot, s32 channel, f32 frame)
{
    ModelSlot* m;
    s32 set;
    f32 last;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    if (channel < 0 || channel >= 2) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->no_anim) {
        return 0;
    }
    set = m->anim.set[channel];
    if (set < 0) {
        return 0;
    }
    if (m->anim_length[set] != 0) {
        last = m->anim_length[set];
        if (frame < 0.0f) {
            frame = 0.0f;
        }
        if (frame > last) {
            frame = last;
        }
        m->anim.chan[channel].frame = frame;
        if (channel == 0) {
            m->pose_overridden = 1;
            m->stepping = 0;
        }
    } else {
        return 0;
    }
    return 1;
}

/* Copies the model's transform. */
s32 model_get_xform(s32 slot, ModelXform* out)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (out != NULL) {
        *out = m->xform;
    }
    return 1;
}

/* The bounds corners recorded by track_bounds when valid, else model_get_bounds. */
s32 model_get_bounds_recorded(s32 slot, Vec* out)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->track_bounds && m->bounds_valid) {
        out[0] = m->bounds[0];
        out[1] = m->bounds[1];
        return 1;
    }
    return model_get_bounds(slot, out);
}

/* Min and max corners from the model's centre and static size. */
s32 model_get_bounds(s32 slot, Vec* out)
{
    ModelSlot* m;
    Vec half;
    Vec center;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (model_get_center(slot, &center) != 0 && monster_get_size(m->model_index, &half.x) != 0) {
        half.x *= 0.5f;
        half.y *= 0.5f;
        half.z *= 0.5f;
        half.x *= m->xform.scale.x;
        half.y *= m->xform.scale.y;
        half.z *= m->xform.scale.z;
        out[0].x = center.x - half.x;
        out[0].y = center.y - half.y;
        out[0].z = center.z - half.z;
        out[1].x = center.x + half.x;
        out[1].y = center.y + half.y;
        out[1].z = center.z + half.z;
        return 1;
    }
    return 0;
}

/* Radius from the recorded bounds when valid, else model_get_radius. */
f32 model_get_radius_bounds(s32 slot)
{
    ModelSlot* m;
    f32 min_x, min_y, min_z, max_x, max_y, max_z;
    f32 radius;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return -1.0f;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return -1.0f;
    }
    if (m->track_bounds && m->bounds_valid) {
        radius = 1.0f;
        min_x = ((m->bounds[0].x - m->center.x) >= 0.0f) ? (m->bounds[0].x - m->center.x) : -(m->bounds[0].x - m->center.x);
        min_y = ((m->bounds[0].y - m->center.y) >= 0.0f) ? (m->bounds[0].y - m->center.y) : -(m->bounds[0].y - m->center.y);
        min_z = ((m->bounds[0].z - m->center.z) >= 0.0f) ? (m->bounds[0].z - m->center.z) : -(m->bounds[0].z - m->center.z);
        max_x = ((m->bounds[1].x - m->center.x) >= 0.0f) ? (m->bounds[1].x - m->center.x) : -(m->bounds[1].x - m->center.x);
        max_y = ((m->bounds[1].y - m->center.y) >= 0.0f) ? (m->bounds[1].y - m->center.y) : -(m->bounds[1].y - m->center.y);
        max_z = ((m->bounds[1].z - m->center.z) >= 0.0f) ? (m->bounds[1].z - m->center.z) : -(m->bounds[1].z - m->center.z);
        if (radius < min_x) {
            radius = min_x;
        }
        if (radius < min_y) {
            radius = min_y;
        }
        if (radius < min_z) {
            radius = min_z;
        }
        if (radius < max_x) {
            radius = max_x;
        }
        if (radius < max_y) {
            radius = max_y;
        }
        if (radius < max_z) {
            radius = max_z;
        }
        return radius;
    }
    return model_get_radius(slot);
}

/* Radius from the model's static size and scale, at least 1.0; -1.0 on error. */
f32 model_get_radius(s32 slot)
{
    ModelSlot* m;
    Vec size;
    f32 radius;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return -1.0f;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return -1.0f;
    }
    if (monster_get_size(m->model_index, &size.x) != 0) {
        radius = 1.0f;
        size.x *= 0.5f;
        size.y *= 0.5f;
        size.z *= 0.5f;
        size.x *= m->xform.scale.x;
        size.y *= m->xform.scale.y;
        size.z *= m->xform.scale.z;
        if (radius < size.x) {
            radius = size.x;
        }
        if (radius < size.y) {
            radius = size.y;
        }
        if (radius < size.z) {
            radius = size.z;
        }
        return radius;
    }
    return -1.0f;
}

/*
 * Placeholder for dropped code: unreferenced in the retail build, so the linker removes it. The original had a function
 * here that set a ModelXform to its defaults (four Vec templates in .rodata: zero position, rotation and unkC0, scale
 * one). It used a jobj.h accessor, whose assert strings "jobj.h" and "jobj" sit in the pool before the first float
 * literal of the unit. Matching shape: docs/hard-functions.md, model_dead_xform_default.
 */
f32 model_dead_xform_default(HSD_JObj* jobj, ModelXform* x)
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec rot = { 0.0f, 0.0f, 0.0f };
    Vec unkC0 = { 0.0f, 0.0f, 0.0f };
    Vec scale = { 1.0f, 1.0f, 1.0f };

    x->pos = pos;
    x->rot = rot;
    x->unkC0 = unkC0;
    x->scale = scale;
    return HSD_JObjGetTranslationX(jobj);
}

/* The model's position. */
s32 model_get_pos(s32 slot, Vec* out)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (out != NULL) {
        *out = m->xform.pos;
    }
    return 1;
}

/* Centre of the model's bounds; fails while the bounds are not valid. */
s32 model_get_center(s32 slot, Vec* out)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (!m->bounds_valid) {
        return 0;
    }
    if (out != NULL) {
        *out = m->center;
    }
    return 1;
}

/* Sets the position; NULL means the origin. */
s32 model_set_pos(s32 slot, Vec* pos)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (pos != NULL) {
        m->xform.pos = *pos;
    } else {
        Vec zero = { 0.0f, 0.0f, 0.0f };
        m->xform.pos = zero;
    }
    return 1;
}

/* The model's rotation in radians. */
s32 model_get_rot(s32 slot, Vec* out)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (out != NULL) {
        *out = m->xform.rot;
    }
    return 1;
}

/* Sets the rotation in radians; NULL means none. */
s32 model_set_rot(s32 slot, Vec* rot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (rot != NULL) {
        m->xform.rot = *rot;
    } else {
        Vec zero = { 0.0f, 0.0f, 0.0f };
        m->xform.rot = zero;
    }
    return 1;
}

/* Sets the transform's vector at +0xC0; NULL means zero. */
s32 model_set_unk_c0(s32 slot, Vec* v)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (v != NULL) {
        m->xform.unkC0 = *v;
    } else {
        Vec zero = { 0.0f, 0.0f, 0.0f };
        m->xform.unkC0 = zero;
    }
    return 1;
}

/* Sets the scale; NULL means 1.0. */
s32 model_set_scale(s32 slot, Vec* scale)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (scale != NULL) {
        m->xform.scale = *scale;
    } else {
        Vec one = { 1.0f, 1.0f, 1.0f };
        m->xform.scale = one;
    }
    return 1;
}

/* Sets colour effect A (blend mode 0..3) and its colour; NULL means grey 0x80808080. */
s32 model_set_color_a(s32 slot, s32 blend, GXColor* color)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (blend >= 0 && blend < 4) {
        m->blend_a = blend;
    }
    if (color != NULL) {
        m->color_a = *color;
    } else {
        GXColor gray = { 0x80, 0x80, 0x80, 0x80 };
        m->color_a = gray;
    }
    return 1;
}

/* Alpha of colour A; -1 on error. */
s32 model_get_alpha(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return -1;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return -1;
    }
    return m->color_a.a;
}

/* Sets the alpha of colour A. */
s32 model_set_alpha(s32 slot, u8 alpha)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    m->color_a.a = alpha;
    return 1;
}

/* Sets colour effect B (blend mode 0..4) and its colour; NULL means black. */
s32 model_set_color_b(s32 slot, s32 blend, GXColor* color)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (blend >= 0 && blend <= 4) {
        m->blend_b = blend;
    }
    if (color != NULL) {
        m->color_b = *color;
    } else {
        GXColor zero = { 0, 0, 0, 0 };
        m->color_b = zero;
    }
    return 1;
}

/* Sets the joint of attachment point `index`. */
s32 model_set_attach_joint(s32 slot, s32 index, s32 value)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (index < 0 || index >= 16) {
        return 0;
    }
    if (value < 0 || value >= 0x7FFF) {
        return 0;
    }
    if (model_is_loaded(slot) == 0) {
        return 0;
    }
    m->attach_joint[index] = value;
    return 1;
}

/* World position of attachment point 0..15, valid when bit 0x8000 of its joint entry is set. */
s32 model_get_attach_pos(s32 slot, s32 index, Vec* out)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (index < 0 || index >= 16) {
        return 0;
    }
    if (model_is_loaded(slot) == 0) {
        return 0;
    }
    if (!(m->attach_joint[index] & 0x8000)) {
        return 0;
    }
    if (out != NULL) {
        *out = m->attach_pos[index];
    }
    return 1;
}

/* Joint number `index` in traversal order. */
HSD_JObj* model_get_joint(s32 slot, s32 index)
{
    ModelSlot* m;
    s32 counter = 0;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return NULL;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return NULL;
    }
    if (index < 0 || index >= m->joint_count) {
        return NULL;
    }
    if (model_is_loaded(slot) == 0) {
        return NULL;
    }
    return model_find_joint(m->jobj != NULL ? m->jobj->child : NULL, index, &counter, NULL);
}

/* World translation of joint number `index`. */
s32 model_get_joint_pos(s32 slot, s32 index, Vec* out)
{
    HSD_JObj* jobj;

    jobj = model_get_joint(slot, index);
    if (jobj == NULL) {
        return 0;
    }
    if (out == NULL) {
        return 0;
    }
    HSD_JObjSetupMatrix(jobj);
    HSD_MtxGetTranslate(jobj->mtx, out);
    return 1;
}

/* Stores the 32-byte pobj culling mask; NULL clears it. */
s32 model_set_pobj_mask(s32 slot, u8* mask)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (mask != NULL) {
        mem_copy_bytes(m->mask, mask, 0x20);
        m->has_mask = 1;
    } else {
        game_memset(m->mask, 0, 0x20); /* x64-safe: pointer-free */
        m->has_mask = 0;
    }
    return 1;
}

/* Byte copy. */
void mem_copy_bytes(void* dst, void* src, u32 size)
{
    u8* dst8 = dst;
    u8* src8 = src;

    while (size != 0) {
        *dst8++ = *src8++;
        size--;
    }
}

/* Copies the culling mask to out. Returns whether a mask is set. */
s32 model_get_pobj_mask(s32 slot, u8* out)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (out != NULL) {
        mem_copy_bytes(out, m->mask, 0x20);
    }
    return m->has_mask != 0;
}

/* Saves the culling bits of the pobjs the mask selects, or sets the saved bits when set_flags is set. */
s32 model_set_cull_flags(s32 slot, u8* mask, s32 set_flags)
{
    ModelSlot* m;
    void (*cb)(s32, HSD_PObj*) = model_pobj_save_cull;
    s32 index = 0;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (model_is_loaded(slot) == 0) {
        return 0;
    }
    if (set_flags != 0) {
        cb = model_pobj_set_saved_cull;
    }
    return model_for_each_pobj(m->jobj != NULL ? m->jobj->child : NULL, mask, &index, cb);
}

/* Sets the saved culling bits (0xC000) of a pobj. */
void model_pobj_set_saved_cull(s32 index, HSD_PObj* pobj)
{
    if (pobj != NULL) {
        HSD_PObjSetFlags(pobj, 0xC000);
    }
}

/* Copies the culling flag bits 14..15 back to bits 0..1. */
void model_pobj_restore_cull(s32 index, HSD_PObj* pobj)
{
    if (pobj == NULL) {
        return;
    }
    if (pobj->flags & 0x4000) {
        pobj->flags |= 1;
    } else {
        pobj->flags &= ~1;
    }
    if (pobj->flags & 0x8000) {
        pobj->flags |= 2;
    } else {
        pobj->flags &= ~2;
    }
}

/* Copies the two culling flag bits 0..1 to bits 14..15. */
void model_pobj_save_cull(s32 index, HSD_PObj* pobj)
{
    if (pobj == NULL) {
        return;
    }
    if (pobj->flags & 1) {
        pobj->flags |= POBJ_CULLFRONT;
    } else {
        pobj->flags &= ~POBJ_CULLFRONT;
    }
    if (pobj->flags & 2) {
        pobj->flags |= POBJ_CULLBACK;
    } else {
        pobj->flags &= ~POBJ_CULLBACK;
    }
}

/* Calls cb(index, pobj) for every pobj of the joint tree under jobj; mask (if given) selects pobjs by index. */
s32 model_for_each_pobj(HSD_JObj* jobj, u8* mask, s32* index, void (*cb)(s32, HSD_PObj*))
{
    if (jobj == NULL) {
        return 0;
    }
    if (*index >= 0x100) {
        return 0;
    }
    if (union_type_dobj(jobj)) {
        HSD_DObj* dobj;
        for (dobj = jobj->u.dobj; dobj != NULL; dobj = dobj != NULL ? dobj->next : NULL) {
            HSD_PObj* pobj;
            for (pobj = dobj->pobj; pobj != NULL; pobj = pobj != NULL ? pobj->next : NULL) {
                s32 i = *index;
                s32 byte = i / 8;
                s32 bit = i % 8;
                if ((mask == NULL || (mask[byte] & (1 << bit))) && cb != NULL) {
                    cb(i, pobj);
                }
                if (*index >= 0x100) {
                    return 0;
                }
                (*index)++;
            }
        }
    }
    if (jobj->flags & JOBJ_INSTANCE) {
        return 0;
    }
    for (jobj = jobj != NULL ? jobj->child : NULL; jobj != NULL; jobj = jobj != NULL ? jobj->next : NULL) {
        model_for_each_pobj(jobj, mask, index, cb);
    }
    return 0;
}

/* Loads the archive's camera if needed and starts its camera animation `set` (0..8). */
HSD_CObj* model_start_cam_anim(s32 slot, s32 set, f32 frame, f32 rate)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return NULL;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return NULL;
    }
    if (m->state < 0) {
        return NULL;
    }
    if (m->loading) {
        return NULL;
    }
    if (m->cobj == NULL) {
        m->cobj = model_load_camera(m->scene_data);
    }
    if (set >= 0 && set < 9) {
        model_attach_cam_anim(m->cobj, m->scene_data, set, frame, rate);
    }
    return m->cobj;
}

/* The archive's camera, or NULL. */
HSD_CObj* model_get_cobj(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return NULL;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return NULL;
    }
    if (m->state < 0) {
        return NULL;
    }
    if (m->loading) {
        return NULL;
    }
    return m->cobj;
}

/* Removes the camera animation. Returns 1 when done. */
s32 model_stop_cam_anim(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->state < 0) {
        return 0;
    }
    if (m->loading) {
        return 0;
    }
    if (m->cobj != NULL) {
        HSD_CObjRemoveAnim(m->cobj);
    }
    return 1;
}

/* .bss objects are laid out in reverse order of definition: slots last, g_model_building first. */
ModelSlot* g_model_slots[MODEL_SLOT_COUNT];
ModelAux g_model_afterimages[MODEL_AUX_COUNT];
Vec g_model_bounds_box[2];
s32 g_model_pass_active;
ModelSlot* g_model_building;

HSD_MObjInfo g_mobj0_info = { { { model_mobj0_init } } };
HSD_MObjInfo g_mobj1_info = { { { model_mobj1_init } } };

/* First slot index of each category (see model_create). */
u8 g_model_category_starts[4] = { 0, 0x14, 0x28, 0 };

/* Pixel engine descriptors for materials without one, indexed by vertex colour | XLU << 1 | z always << 2 | no z update
   << 3 (model_joint_pe_defaults). */
HSD_PEDesc g_pe_default_table[16] = {
    { 0x7F, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x03, 0x07, 0x00, 0x07 },
    { 0x7B, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x03, 0x07, 0x00, 0x07 },
    { 0x77, 0x00, 0x00, 0xFF, 0x01, 0x04, 0x05, 0x0F, 0x03, 0x04, 0x00, 0x04 },
    { 0x73, 0x00, 0x00, 0xFF, 0x01, 0x04, 0x05, 0x0F, 0x03, 0x04, 0x00, 0x04 },
    { 0x7F, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x07, 0x07, 0x00, 0x07 },
    { 0x7B, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x07, 0x07, 0x00, 0x07 },
    { 0x77, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x07, 0x04, 0x00, 0x04 },
    { 0x73, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x07, 0x04, 0x00, 0x04 },
    { 0x5F, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x03, 0x07, 0x00, 0x07 },
    { 0x5B, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x03, 0x07, 0x00, 0x07 },
    { 0x57, 0x00, 0x00, 0xFF, 0x01, 0x04, 0x05, 0x0F, 0x03, 0x04, 0x00, 0x04 },
    { 0x53, 0x00, 0x00, 0xFF, 0x01, 0x04, 0x05, 0x0F, 0x03, 0x04, 0x00, 0x04 },
    { 0x5F, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x07, 0x07, 0x00, 0x07 },
    { 0x5B, 0x00, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x0F, 0x07, 0x07, 0x00, 0x07 },
    { 0x57, 0x00, 0x00, 0xFF, 0x01, 0x04, 0x05, 0x0F, 0x07, 0x04, 0x00, 0x04 },
    { 0x53, 0x00, 0x00, 0xFF, 0x01, 0x04, 0x05, 0x0F, 0x07, 0x04, 0x00, 0x04 },
};
/*
 * Offsets of the 20 scenery models inside a scene archive (model_scene_load_done): 21 words per scene, model i spans
 * [table[i], table[i + 1]). The first group belongs to Model/BATTLE%02d.MRG (20 arenas, pointer table
 * g_arena_scene_offsets), the second to Model/LOCAL%02d.MRG (30 stages, g_stage_scene_offsets).
 */
u32 scene_offsets_battle00[21] = { 0x0, 0xC440, 0x17560, 0x71C40, 0x94C60, 0xB9300, 0xDEC40, 0xE7460, 0xEFA80, 0xEFA80, 0xEFA80, 0xEFA80, 0xEFA80, 0xEFA80, 0xEFA80, 0xEFA80, 0xEFA80, 0xEFA80, 0xEFA80, 0xEFA80, 0x1048A0 };
u32 scene_offsets_battle01[21] = { 0x0, 0x2A4C0, 0xA2F80, 0xAB740, 0x10E200, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x116820, 0x12B640 };
u32 scene_offsets_battle02[21] = { 0x0, 0xFEC0, 0x204C0, 0x64D00, 0x6F540, 0x95960, 0xBCFA0, 0xC57E0, 0xCDE00, 0xCDE00, 0xCDE00, 0xCDE00, 0xCDE00, 0xCDE00, 0xCDE00, 0xCDE00, 0xCDE00, 0xCDE00, 0xCDE00, 0xCDE00, 0xE2C20 };
u32 scene_offsets_battle03[21] = { 0x0, 0x2DD80, 0x70C40, 0xF30C0, 0xFB880, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x103EA0, 0x118CC0 };
u32 scene_offsets_battle04[21] = { 0x0, 0x3D00, 0xC300, 0x10280, 0x25C20, 0x29600, 0x72480, 0x7AE20, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x98260 };
u32 scene_offsets_battle05[21] = { 0x0, 0x86300, 0x8BC00, 0x9FC00, 0xC02A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xC88A0, 0xDD6C0 };
u32 scene_offsets_battle06[21] = { 0x0, 0x880, 0x15CC0, 0xAF880, 0xB7FA0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xC05A0, 0xD53C0 };
u32 scene_offsets_battle07[21] = { 0x0, 0x104E0, 0x18B20, 0x21980, 0x2C460, 0x35860, 0x4CFC0, 0x73A00, 0x8B160, 0x94560, 0x94560, 0x94560, 0x94560, 0x94560, 0x94560, 0x94560, 0x94560, 0x94560, 0x94560, 0x94560, 0xA9380 };
u32 scene_offsets_battle08[21] = { 0x0, 0x4580, 0x4DE0, 0x32720, 0xC5260, 0xCD880, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xD6100, 0xEAF20 };
u32 scene_offsets_battle09[21] = { 0x0, 0x3CBE0, 0x97520, 0xBE660, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xC6C80, 0xDBAA0 };
u32 scene_offsets_battle10[21] = { 0x0, 0x1680, 0x8600, 0x8600, 0x3F940, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x50A40, 0x65860 };
u32 scene_offsets_battle11[21] = { 0x0, 0x3D40, 0x1FEC0, 0x25F20, 0x2BD60, 0x30340, 0x89A40, 0x92280, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0x9A8A0, 0xAF6C0 };
u32 scene_offsets_battle12[21] = { 0x0, 0x2AA0, 0xBCA0, 0xE660, 0x16F80, 0x1B520, 0x6CF00, 0x75740, 0x7DD60, 0x7DD60, 0x7DD60, 0x7DD60, 0x7DD60, 0x7DD60, 0x7DD60, 0x7DD60, 0x7DD60, 0x7DD60, 0x7DD60, 0x7DD60, 0x92B80 };
u32 scene_offsets_battle13[21] = { 0x0, 0x2A8C0, 0x2B540, 0x48D80, 0x55900, 0x5DBC0, 0x723E0, 0x7AD80, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x83440, 0x98260 };
u32 scene_offsets_battle14[21] = { 0x0, 0x47040, 0x8DEA0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0xB27E0 };
u32 scene_offsets_battle15[21] = { 0x0, 0x3A60, 0x38B20, 0x73980, 0x7C300, 0x9C5A0, 0x9EC60, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xA7280, 0xBC0A0 };
u32 scene_offsets_battle16[21] = { 0x0, 0xD8E0, 0xFEC0, 0x69F40, 0x8CF60, 0xB1600, 0xD6F40, 0xDF900, 0xE7F20, 0xE7F20, 0xE7F20, 0xE7F20, 0xE7F20, 0xE7F20, 0xE7F20, 0xE7F20, 0xE7F20, 0xE7F20, 0xE7F20, 0xE7F20, 0xFCD40 };
u32 scene_offsets_battle17[21] = { 0x0, 0x47040, 0x8DEA0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0x9D9C0, 0xB27E0 };
u32 scene_offsets_battle18[21] = { 0x0, 0x47040, 0x8DEA0, 0x9D9C0, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xA8400, 0xBD220 };
u32 scene_offsets_battle19[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };
u32* g_arena_scene_offsets[20] = {
    scene_offsets_battle00, scene_offsets_battle01, scene_offsets_battle02, scene_offsets_battle03,
    scene_offsets_battle04, scene_offsets_battle05, scene_offsets_battle06, scene_offsets_battle07,
    scene_offsets_battle08, scene_offsets_battle09, scene_offsets_battle10, scene_offsets_battle11,
    scene_offsets_battle12, scene_offsets_battle13, scene_offsets_battle14, scene_offsets_battle15,
    scene_offsets_battle16, scene_offsets_battle17, scene_offsets_battle18, scene_offsets_battle19,
};
u32 scene_offsets_local00[21] = { 0x0, 0x16480, 0x37020, 0x37020, 0x65A80, 0x65A80, 0xFBB80, 0x10D6C0, 0x10D6C0, 0x10D6C0, 0x138500, 0x141860, 0x14DD80, 0x159020, 0x1642C0, 0x1642C0, 0x1642C0, 0x1642C0, 0x1642C0, 0x1642C0, 0x1790E0 };
u32 scene_offsets_local01[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xC2040, 0xE0D20, 0xE0D20, 0xE0D20, 0x10BB60, 0x1108E0, 0x115660, 0x121B80, 0x12CE20, 0x1380C0, 0x143360, 0x143360, 0x143360, 0x143360, 0x158180 };
u32 scene_offsets_local02[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xC0040, 0xE3780, 0xE3780, 0xE3780, 0x10E5C0, 0x117920, 0x11C6A0, 0x121420, 0x12D940, 0x12D940, 0x12D940, 0x12D940, 0x12D940, 0x12D940, 0x142760 };
u32 scene_offsets_local03[21] = { 0x0, 0x14500, 0x1EB60, 0x1EB60, 0x2B100, 0x2B100, 0xE0B00, 0xF8E60, 0x103AC0, 0x103AC0, 0x12E900, 0x13A0E0, 0x143440, 0x14C7A0, 0x155B00, 0x15A880, 0x165B20, 0x165B20, 0x165B20, 0x165B20, 0x17A940 };
u32 scene_offsets_local04[21] = { 0x0, 0x1B4E0, 0x4E260, 0x4E260, 0x96B40, 0x96B40, 0x10FB80, 0x121CE0, 0x121CE0, 0x121CE0, 0x14CB20, 0x158300, 0x161660, 0x1663E0, 0x16B160, 0x176400, 0x176400, 0x176400, 0x176400, 0x176400, 0x18B220 };
u32 scene_offsets_local05[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xC47C0, 0xE03E0, 0xE03E0, 0xE03E0, 0x10B220, 0x114580, 0x11F820, 0x12AAC0, 0x12AAC0, 0x12AAC0, 0x12AAC0, 0x12AAC0, 0x12AAC0, 0x12AAC0, 0x13F8E0 };
u32 scene_offsets_local06[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xC83C0, 0xC83C0, 0xC83C0, 0xC83C0, 0xF3200, 0xFC560, 0x1012E0, 0x106060, 0x10ADE0, 0x10FB60, 0x11C080, 0x11C080, 0x11C080, 0x11C080, 0x130EA0 };
u32 scene_offsets_local07[21] = { 0x0, 0x0, 0x0, 0xA3E0, 0xA3E0, 0x13140, 0xD9200, 0xFBA00, 0x106CA0, 0x110BA0, 0x13B9E0, 0x1471C0, 0x1529A0, 0x15E180, 0x169960, 0x172CC0, 0x17C020, 0x188540, 0x194A60, 0x194A60, 0x1A9880 };
u32 scene_offsets_local08[21] = { 0x0, 0x0, 0x0, 0xA400, 0xA400, 0x13240, 0xDAA80, 0xEC120, 0xEC120, 0xEC120, 0x116F60, 0x1202C0, 0x125040, 0x131560, 0x131560, 0x131560, 0x131560, 0x131560, 0x131560, 0x131560, 0x146380 };
u32 scene_offsets_local09[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xC67E0, 0xDAE00, 0xDAE00, 0xDAE00, 0x105C40, 0x111420, 0x11D940, 0x129E60, 0x135100, 0x135100, 0x135100, 0x135100, 0x135100, 0x135100, 0x149F20 };
u32 scene_offsets_local10[21] = { 0x0, 0x14520, 0x1EB00, 0x1EB00, 0x2B0A0, 0x2B0A0, 0xE0C80, 0xE0C80, 0xE0C80, 0xE0C80, 0x10BAC0, 0x1172A0, 0x120600, 0x129960, 0x134C00, 0x134C00, 0x134C00, 0x134C00, 0x134C00, 0x134C00, 0x149A20 };
u32 scene_offsets_local11[21] = { 0x0, 0x0, 0x0, 0xBBE0, 0xBBE0, 0x15980, 0xD9A80, 0xF5560, 0xF5560, 0xFF460, 0x12A2A0, 0x135A80, 0x141FA0, 0x14E4C0, 0x15A9E0, 0x15A9E0, 0x15A9E0, 0x15A9E0, 0x15A9E0, 0x15A9E0, 0x16F800 };
u32 scene_offsets_local12[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xA8400, 0x10A3A0, 0x10A3A0, 0x10A3A0, 0x1351E0, 0x140480, 0x14B720, 0x1569C0, 0x161C60, 0x16CF00, 0x16CF00, 0x16CF00, 0x16CF00, 0x16CF00, 0x181D20 };
u32 scene_offsets_local13[21] = { 0x0, 0x10840, 0x35700, 0x3F280, 0x63FC0, 0x6C520, 0x12BA00, 0x148EC0, 0x148EC0, 0x154A80, 0x17F8C0, 0x18B0A0, 0x196880, 0x1A2060, 0x1A6DE0, 0x1ABB60, 0x1B8080, 0x1B8080, 0x1B8080, 0x1B8080, 0x1CCEA0 };
u32 scene_offsets_local14[21] = { 0x0, 0x0, 0x0, 0x94E0, 0x94E0, 0x11A20, 0xD68A0, 0xFA6E0, 0x105680, 0x10EE00, 0x139C40, 0x145420, 0x150C00, 0x15C3E0, 0x167BC0, 0x1763E0, 0x182900, 0x18EE20, 0x19B340, 0x19B340, 0x1B0160 };
u32 scene_offsets_local15[21] = { 0x0, 0x173C0, 0x45EE0, 0x45EE0, 0x8A1E0, 0x8A1E0, 0x10FEC0, 0x10FEC0, 0x10FEC0, 0x10FEC0, 0x13AD00, 0x147DE0, 0x151140, 0x15D660, 0x168900, 0x168900, 0x168900, 0x168900, 0x168900, 0x168900, 0x17D720 };
u32 scene_offsets_local16[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3B740, 0x5E2C0, 0x5E2C0, 0x5E2C0, 0x6F300, 0x6FF00, 0x70B00, 0x71700, 0x72300, 0x72F00, 0x73B00, 0x74700, 0x74700, 0x74700, 0x89520 };
u32 scene_offsets_local17[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x34F60, 0x4BEA0, 0x4BEA0, 0x4BEA0, 0x5CEE0, 0x5E880, 0x5F480, 0x60080, 0x60C80, 0x61880, 0x61880, 0x61880, 0x61880, 0x61880, 0x766A0 };
u32 scene_offsets_local18[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xA8400, 0x10A3A0, 0x10A3A0, 0x10A3A0, 0x1351E0, 0x140480, 0x14B720, 0x1569C0, 0x161C60, 0x16CF00, 0x16CF00, 0x16CF00, 0x16CF00, 0x16CF00, 0x181D20 };
u32 scene_offsets_local19[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xC83C0, 0xC83C0, 0xC83C0, 0xC83C0, 0xF3200, 0xFC560, 0x1012E0, 0x106060, 0x10ADE0, 0x10FB60, 0x11C080, 0x11C080, 0x11C080, 0x11C080, 0x130EA0 };
u32 scene_offsets_local20[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xC47C0, 0xE2E40, 0xE2E40, 0xE2E40, 0x10DC80, 0x116FE0, 0x122280, 0x12D520, 0x12D520, 0x12D520, 0x12D520, 0x12D520, 0x12D520, 0x12D520, 0x142340 };
u32 scene_offsets_local21[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xDC920, 0xDC920, 0xDC920, 0xDC920, 0x107760, 0x10C4E0, 0x111260, 0x115FE0, 0x11AD60, 0x11FAE0, 0x124860, 0x1295E0, 0x1295E0, 0x1295E0, 0x13E400 };
u32 scene_offsets_local22[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xA8400, 0x10A3A0, 0x10A3A0, 0x10A3A0, 0x1351E0, 0x140480, 0x14B720, 0x1569C0, 0x161C60, 0x16CF00, 0x16CF00, 0x16CF00, 0x16CF00, 0x16CF00, 0x181D20 };
u32 scene_offsets_local23[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xB7E0, 0x188C0, 0x21C20, 0x269A0, 0x351C0, 0x416E0, 0x4C980, 0x4C980, 0x4C980, 0x617A0 };
u32 scene_offsets_local24[21] = { 0x0, 0xD7080, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x101EC0, 0x116CE0 };
u32 scene_offsets_local25[21] = { 0x0, 0xBD760, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xE85A0, 0xFD3C0 };
u32 scene_offsets_local26[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x14E20 };
u32 scene_offsets_local27[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };
u32 scene_offsets_local28[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };
u32 scene_offsets_local29[21] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };
u32* g_stage_scene_offsets[30] = {
    scene_offsets_local00, scene_offsets_local01, scene_offsets_local02, scene_offsets_local03,
    scene_offsets_local04, scene_offsets_local05, scene_offsets_local06, scene_offsets_local07,
    scene_offsets_local08, scene_offsets_local09, scene_offsets_local10, scene_offsets_local11,
    scene_offsets_local12, scene_offsets_local13, scene_offsets_local14, scene_offsets_local15,
    scene_offsets_local16, scene_offsets_local17, scene_offsets_local18, scene_offsets_local19,
    scene_offsets_local20, scene_offsets_local21, scene_offsets_local22, scene_offsets_local23,
    scene_offsets_local24, scene_offsets_local25, scene_offsets_local26, scene_offsets_local27,
    scene_offsets_local28, scene_offsets_local29,
};

GXColor g_model_gray = { 0x80, 0x80, 0x80, 0x80 };
