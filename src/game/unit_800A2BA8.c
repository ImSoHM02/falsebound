#include <sysdolphin/baselib/displayfunc.h>
#include <sysdolphin/baselib/generator.h>
#include <sysdolphin/baselib/jobj.h>
#include <sysdolphin/baselib/particle.h>
#include <sysdolphin/baselib/psappsrt.h>

/* Functions of units that are not matched yet; move to their headers later. */
void game_memset(void* ptr, u8 value, u32 size);
HSD_CObj* cam_get_cobj(s32 slot);

/* 0x620 bytes of particle-system state; nothing else in main.dll refers to it (the REL modules might). */
u8 particle_work[0x620];

/* Particle system start-up: clear the state, preallocate the HSD tables and hook the JObj callbacks. */
void particle_init(void)
{
    game_memset(particle_work, 0, 0x620); /* x64-safe: byte array */
    psInitParticle(0);
    psInitGenerator(0);
    psInitAppSRT(0, 0xA4);
    HSD_JObjSetSPtclCallback((void (*)(s32, s32, s32, HSD_JObj*)) psAddGeneratorJObjTracked);
    HSD_JObjSetDPtclCallback((DPCtlCallback) psAddGeneratorJObj);
    HSD_JObjSetPtclTgtCallback((void (*)(HSD_JObj*, s32)) psSetPointJObjNodup);
    psSetCamera(cam_get_cobj(0));
}
