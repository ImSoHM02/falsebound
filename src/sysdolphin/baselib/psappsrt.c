// Original decompilation work for this project (HSD particle system, early
// revision). The structure follows Melee's later psappsrt.c.
#include "psappsrt.h"

#include <string.h>

#include "memory.h"
#include "object.h"
#include "particle.h"
#include "psstructs.h"

static u16 appSrtSize = 0;
static HSD_psAppSRT* appSrtFree = NULL;
static HSD_Particle* particleFree = NULL;

int psInitAppSRT(int num, int size)
{
    HSD_psAppSRT* srt;
    int i;

    psNumAppSRT = 0;
    psPeakAppSRT = 0;
    appSrtSize = size;
    appSrtFree = NULL;
    for (i = 0; i < num; i++) {
        srt = HSD_MemAlloc(size);
        if (srt == NULL) {
            return i;
        }
        memset(srt, 0, size);
        srt->next = appSrtFree;
        appSrtFree = srt;
    }
    return i;
}

HSD_psAppSRT* psAddGeneratorAppSRT_begin(HSD_Generator* gp, s32 status)
{
    HSD_psAppSRT* srt;
    u16 idnum = gp->idnum;

    if (appSrtFree == NULL) {
        appSrtFree = HSD_MemAlloc(appSrtSize);
        if (appSrtFree != NULL) {
            memset(appSrtFree, 0, appSrtSize);
        }
    }
    srt = appSrtFree;
    if (srt != NULL) {
        appSrtFree = srt->next;
        srt->next = NULL;
        srt->usedCount = 1;
        srt->frameNum = 0;
        srt->status = status;
        srt->translate.z = 0.0F;
        srt->translate.y = 0.0F;
        srt->translate.x = 0.0F;
        srt->rot.z = 0.0F;
        srt->rot.y = 0.0F;
        srt->rot.x = 0.0F;
        srt->scale.z = 1.0F;
        srt->scale.y = 1.0F;
        srt->scale.x = 1.0F;
        srt->freefunc = NULL;
        srt->xA2 = 0;
        srt->gp = NULL;
        srt->idnum = idnum;
        psNumAppSRT += 1;
        if (psNumAppSRT > psPeakAppSRT) {
            psPeakAppSRT = psNumAppSRT;
        }
    }
    return gp->appsrt = srt;
}

static HSD_Particle* psParticleHead0[16];
static HSD_Particle* psParticleHead1[16];
static HSD_Particle* psParticleHead2[16];

int psInitParticleAlloc(int num)
{
    HSD_Particle* p;
    int i;

    for (i = 0; i < 16; i++) {
        psParticleHead0[i] = NULL;
        psParticleHead1[i] = NULL;
        psParticleHead2[i] = NULL;
    }
    particleFree = NULL;
    for (i = num - 1; i >= 0; i--) {
        p = HSD_MemAlloc(sizeof(HSD_Particle));
        memset(p, 0, sizeof(HSD_Particle));
        if (p == NULL) {
            return -1;
        }
        p->next = particleFree;
        particleFree = p;
    }
    return i;
}
