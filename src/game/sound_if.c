/*
 * The game's interface to the Konami sound driver. See game/sound_if.h for the
 * state and the cue tables; the driver entry points are in sound/driver.h.
 */
#include <game/asset_path.h>
#include <game/dvd_file.h>
#include <game/sound_if.h>
#include <sound/driver.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

int snprintf(char* s, size_t n, const char* format, ...);

/* From game/card_data.c (not matched yet): store the volume options in the save state. */
int fn_800A6D50(u8 volume);
int fn_800A6D74(u8 volume);

/* Cue file name stems by kind (fn_800CA944 builds "sd_intr/<stem>%03d.bin"). */
char* lbl_8018CBA0[4] = { "m", "item", "etc", NULL };

SndIfState lbl_801C1060;

int fn_800CA3C4(void)
{
    SndIfState* s = &lbl_801C1060;

    if (!(s->active && s->loaded)) {
        return 0;
    }
    if (!s->paused) {
        return 1;
    }
    fn_800DAF34();
    s->paused = 0;
    return 1;
}

int fn_800CA43C(void)
{
    SndIfState* s = &lbl_801C1060;

    if (!(s->active && s->loaded)) {
        return 0;
    }
    if (s->paused) {
        return 1;
    }
    fn_800DAFB0();
    s->paused = 1;
    return 1;
}

int fn_800CA4B4(void)
{
    if (lbl_801C1060.active) {
        return fn_800DB028();
    }
    return -1;
}

int fn_800CA4F4(int volume)
{
    SndIfState* s = &lbl_801C1060;

    if (!s->active) {
        return 0;
    }
    volume = MIN(MAX(volume, 0), 0x7F);
    fn_800DB23C(volume);
    fn_800A6D50((u8)volume);
    return 1;
}

int fn_800CA574(void)
{
    if (lbl_801C1060.active) {
        return fn_800DB040();
    }
    return -1;
}

int fn_800CA5B4(int volume)
{
    SndIfState* s = &lbl_801C1060;

    if (!s->active) {
        return 0;
    }
    volume = MIN(MAX(volume, 0), 0x7F);
    fn_800DB420(volume);
    fn_800A6D74((u8)volume);
    return 1;
}

int fn_800CA634(void)
{
    if (lbl_801C1060.active) {
        return fn_800DB99C();
    }
    return 0;
}

int fn_800CA674(int stereo)
{
    if (!lbl_801C1060.active) {
        return 0;
    }
    fn_800DB9B4(stereo != 0);
    return 1;
}

int fn_800CA6C4(int id, int time, int volume, int flags)
{
    SndIfState* s = &lbl_801C1060;

    if (!(s->active && s->loaded)) {
        return 0;
    }
    fn_800E0A5C(id, time, volume, flags);
    return 1;
}

int fn_800CA714(int id)
{
    SndIfState* s = &lbl_801C1060;

    if (!(s->active && s->loaded)) {
        return 0;
    }
    fn_800E25F4(id);
    return 1;
}

int fn_800CA764(int id)
{
    SndIfState* s = &lbl_801C1060;

    if (!(s->active && s->loaded)) {
        return 1;
    }
    return fn_800DDD20(id) != 0;
}

int fn_800CA7BC(int group, int volume)
{
    if (!fn_800CA814(group)) {
        return 0;
    }
    fn_800E0F68(group, volume);
    return 1;
}

int fn_800CA814(int group)
{
    if (!(lbl_801C1060.active && lbl_801C1060.loaded)) {
        return 0;
    }
    if (group < 0 || group >= SND_GROUP_COUNT) {
        return 0;
    }
    if (lbl_801C1060.group_bank[group] >= 0xFFFF) {
        return 0;
    }
    return fn_800E0224(group);
}

SndCue* fn_800CA88C(int kind, int index)
{
    int slot = -1;

    if (!(lbl_801C1060.active && lbl_801C1060.loaded)) {
        return NULL;
    }
    switch (kind) {
    case SND_KIND_MONSTER:
        if (index >= 0 && index < SND_SLOT_MONSTER_COUNT) {
            slot = index;
        }
        break;
    case SND_KIND_ITEM:
        if (index >= 0 && index < SND_SLOT_ITEM_COUNT) {
            slot = index + SND_SLOT_ITEM_BASE;
        }
        break;
    case SND_KIND_ETC:
        if (index >= 0 && index < SND_SLOT_ETC_COUNT) {
            slot = index + SND_SLOT_ETC_BASE;
        }
        break;
    }
    if (slot < 0 || slot >= SND_SLOT_COUNT) {
        return NULL;
    }
    return lbl_801C1060.cues[slot];
}

int fn_800CA944(int kind, int index, int unused)
{
    char path[DVD_PATH_MAX];
    int slot = -1;
    int size = 0x100;
    int offset = 0;

    if (!(lbl_801C1060.active && lbl_801C1060.loaded)) {
        return 0;
    }
    switch (kind) {
    case SND_KIND_MONSTER:
        if (index >= 0 && index < SND_SLOT_MONSTER_COUNT) {
            slot = index;
        }
        break;
    case SND_KIND_ITEM:
        if (index >= 0 && index < SND_SLOT_ITEM_COUNT) {
            slot = index + SND_SLOT_ITEM_BASE;
        }
        break;
    case SND_KIND_ETC:
        if (index >= 0 && index < SND_SLOT_ETC_COUNT) {
            slot = index + SND_SLOT_ETC_BASE;
        }
        break;
    case SND_KIND_ALL:
        if (lbl_8018AD90.mode != 0) {
            slot = 0;
            size = -1;
        }
        break;
    }
    if (slot < 0 || slot >= SND_SLOT_COUNT) {
        return 0;
    }
    switch (lbl_8018AD90.mode) {
    case 0:
        snprintf(path, DVD_PATH_MAX, "%s%s%03d.bin", "sd_intr/", lbl_8018CBA0[kind], index);
        break;
    case 1:
    case 2:
        offset = slot << 8;
        snprintf(path, DVD_PATH_MAX, "%sSECTL.MRG", "sd_intr/");
        break;
    }
    return fn_80092740(0x20000000, 0, path, lbl_801C1060.cues[slot], size, offset, NULL, NULL) != NULL;
}

int fn_800CAAFC(int group, int bank)
{
    return fn_800E00AC(group, bank);
}

int fn_800CAB1C(int group, int bank, int force)
{
    if (!(lbl_801C1060.active && lbl_801C1060.loaded)) {
        return 0;
    }
    if (group < 0 || group >= SND_GROUP_COUNT) {
        return 0;
    }
    if (bank < 0 || bank >= 0xFFFF) {
        return 0;
    }
    if (lbl_801C1060.group_bank[group] == bank) {
        if (force == 0) {
            return 1;
        }
        fn_800E0248(group);
    } else {
        lbl_801C1060.group_bank[group] = bank;
    }
    return fn_800CAAFC(group, bank);
}

int fn_800CABE8(void)
{
    return lbl_801C1060.active != 0;
}

void fn_800CAC0C(void)
{
    if (lbl_801C1060.active) {
        fn_800DD3A0();
        lbl_801C1060.active = 0;
        lbl_801C1060.loaded = 0;
        lbl_801C1060.ready = 0;
        lbl_801C1060.paused = 0;
    }
}

int fn_800CAC84(void)
{
    int i;

    if (!lbl_801C1060.active) {
        return 0;
    }
    if (lbl_801C1060.loaded && lbl_801C1060.ready) {
        return 1;
    }
    if (lbl_801C1060.loaded) {
        if (fn_800CA814(0)) {
            lbl_801C1060.ready = 1;
        }
    } else if (fn_800E2758()) {
        lbl_801C1060.loaded = 1;
        fn_800CAB1C(0, 0xBC, 0);
        fn_800CAB1C(7, 0, 0);
        if (lbl_8018AD90.mode != 0) {
            fn_800CA944(SND_KIND_ALL, 0, 0);
        } else {
            for (i = 0; i < SND_SLOT_ITEM_COUNT; i++) {
                fn_800CA944(SND_KIND_ITEM, i, 0);
            }
        }
    }
    return 0;
}

void fn_800CAD98(void)
{
    if (!lbl_801C1060.active) {
        fn_800E2790();
        lbl_801C1060.active = 1;
        lbl_801C1060.loaded = 0;
        lbl_801C1060.ready = 0;
        lbl_801C1060.paused = 0;
    }
}

void fn_800CAE14(void)
{
    int i;
    int j;

    fn_80090918(&lbl_801C1060, 0, sizeof(SndIfState));
    for (i = 0; i < SND_SLOT_COUNT; i++) {
        for (j = 0; j < SND_CUES_PER_SLOT; j++) {
            lbl_801C1060.cues[i][j].type = 0xF;
        }
    }
    for (i = 0; i < SND_GROUP_COUNT; i++) {
        lbl_801C1060.group_bank[i] = 0xFFFF;
    }
}
