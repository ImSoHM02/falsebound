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

/* From game/card_data.c (not matched yet): store the volume options in the save state. */
int game_set_sound_a(u8 volume);
int game_set_sound_b(u8 volume);

/* Cue file name stems by kind (snd_load_cues builds "sd_intr/<stem>%03d.bin"). */
char* snd_cue_stems[4] = { "m", "item", "etc", NULL };

SndIfState snd_if;

int snd_resume(void)
{
    SndIfState* s = &snd_if;

    if (!(s->active && s->loaded)) {
        return 0;
    }
    if (!s->paused) {
        return 1;
    }
    sd_resume_all();
    s->paused = 0;
    return 1;
}

int snd_pause(void)
{
    SndIfState* s = &snd_if;

    if (!(s->active && s->loaded)) {
        return 0;
    }
    if (s->paused) {
        return 1;
    }
    sd_pause_all();
    s->paused = 1;
    return 1;
}

int snd_get_vol_a(void)
{
    if (snd_if.active) {
        return sd_get_volume_a();
    }
    return -1;
}

int snd_set_vol_a(int volume)
{
    SndIfState* s = &snd_if;

    if (!s->active) {
        return 0;
    }
    volume = MIN(MAX(volume, 0), 0x7F);
    sd_set_volume_a(volume);
    game_set_sound_a((u8)volume);
    return 1;
}

int snd_get_vol_b(void)
{
    if (snd_if.active) {
        return sd_get_volume_b();
    }
    return -1;
}

int snd_set_vol_b(int volume)
{
    SndIfState* s = &snd_if;

    if (!s->active) {
        return 0;
    }
    volume = MIN(MAX(volume, 0), 0x7F);
    sd_set_volume_b(volume);
    game_set_sound_b((u8)volume);
    return 1;
}

int snd_get_stereo(void)
{
    if (snd_if.active) {
        return sd_get_output_mode();
    }
    return 0;
}

int snd_set_stereo(int stereo)
{
    if (!snd_if.active) {
        return 0;
    }
    sd_set_output_mode(stereo != 0);
    return 1;
}

int snd_fade(int id, int time, int volume, int flags)
{
    SndIfState* s = &snd_if;

    if (!(s->active && s->loaded)) {
        return 0;
    }
    sd_sound_fade(id, time, volume, flags);
    return 1;
}

int snd_play(int id)
{
    SndIfState* s = &snd_if;

    if (!(s->active && s->loaded)) {
        return 0;
    }
    sd_command(id);
    return 1;
}

int snd_is_done(int id)
{
    SndIfState* s = &snd_if;

    if (!(s->active && s->loaded)) {
        return 1;
    }
    return sd_sound_ready(id) != 0;
}

int snd_play_in_group(int group, int sound)
{
    if (!snd_group_loaded(group)) {
        return 0;
    }
    sd_play_a(group, sound);
    return 1;
}

int snd_group_loaded(int group)
{
    if (!(snd_if.active && snd_if.loaded)) {
        return 0;
    }
    if (group < 0 || group >= SND_GROUP_COUNT) {
        return 0;
    }
    if (snd_if.group_bank[group] >= 0xFFFF) {
        return 0;
    }
    return sd_group_has_bank(group);
}

SndCue* snd_get_cues(int kind, int index)
{
    SndIfState* s = &snd_if;
    int slot = -1;

    if (!(s->active && s->loaded)) {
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
    return s->cues[slot];
}

int snd_load_cues(int kind, int index, int unused)
{
    SndIfState* s = &snd_if;
    char path[DVD_PATH_MAX];
    int slot = -1;
    int size = 0x100;
    int offset = 0;

    if (!(s->active && s->loaded)) {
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
        if (asset_load_mode.mode != 0) {
            slot = 0;
            size = -1;
        }
        break;
    }
    if (slot < 0 || slot >= SND_SLOT_COUNT) {
        return 0;
    }
    switch (asset_load_mode.mode) {
    case 0:
        snprintf(path, DVD_PATH_MAX, "%s%s%03d.bin", "sd_intr/", snd_cue_stems[kind], index);
        break;
    case 1:
    case 2:
        offset = slot << 8;
        snprintf(path, DVD_PATH_MAX, "%sSECTL.MRG", "sd_intr/");
        break;
    }
    return dvd_request_queue(0x20000000, 0, path, s->cues[slot], size, offset, NULL, NULL) != NULL;
}

int snd_load_bank(int group, int bank)
{
    return sd_group_load_bank(group, bank);
}

int snd_set_group_bank(int group, int bank, int force)
{
    if (!(snd_if.active && snd_if.loaded)) {
        return 0;
    }
    if (group < 0 || group >= SND_GROUP_COUNT) {
        return 0;
    }
    if (bank < 0 || bank >= 0xFFFF) {
        return 0;
    }
    if (snd_if.group_bank[group] == bank) {
        if (force == 0) {
            return 1;
        }
        sd_group_reset(group);
    } else {
        snd_if.group_bank[group] = bank;
    }
    return snd_load_bank(group, bank);
}

int snd_is_active(void)
{
    return snd_if.active != 0;
}

void snd_shutdown(void)
{
    SndIfState* s = &snd_if;
    if (s->active) {
        sd_shutdown();
        s->active = 0;
        s->loaded = 0;
        s->ready = 0;
        s->paused = 0;
    }
}

int snd_poll(void)
{
    SndIfState* s = &snd_if;
    int i;

    if (!s->active) {
        return 0;
    }
    if (s->loaded && s->ready) {
        return 1;
    }
    if (s->loaded) {
        if (snd_group_loaded(0)) {
            s->ready = 1;
        }
    } else if (sd_headers_ready()) {
        s->loaded = 1;
        snd_set_group_bank(0, 0xBC, 0);
        snd_set_group_bank(7, 0, 0);
        if (asset_load_mode.mode != 0) {
            snd_load_cues(SND_KIND_ALL, 0, 0);
        } else {
            for (i = 0; i < SND_SLOT_ITEM_COUNT; i++) {
                snd_load_cues(SND_KIND_ITEM, i, 0);
            }
        }
    }
    return 0;
}

void snd_init(void)
{
    SndIfState* s = &snd_if;
    if (!s->active) {
        sd_init();
        s->active = 1;
        s->loaded = 0;
        s->ready = 0;
        s->paused = 0;
    }
}

void snd_reset_state(void)
{
    SndIfState* s = &snd_if;
    int i;
    int j;

    game_memset(s, 0, SND_STATE_CLEAR_SIZE);
    for (i = 0; i < SND_SLOT_COUNT; i++) {
        for (j = 0; j < SND_CUES_PER_SLOT; j++) {
            s->cues[i][j].type = 0xF;
        }
    }
    for (i = 0; i < SND_GROUP_COUNT; i++) {
        s->group_bank[i] = 0xFFFF;
    }
}
