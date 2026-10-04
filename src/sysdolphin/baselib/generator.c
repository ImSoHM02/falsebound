// Original decompilation work for this project (HSD particle system, early
// revision). The structure follows Melee's later generator.c.
#include "generator.h"

#include <math.h>
#include <string.h>

#include "list.h"
#include "memory.h"
#include "object.h"
#include "particle.h"
#include "psappsrt.h"
#include "psstructs.h"
#include "random.h"

double atan2(double, double);
double fabs(double);

static u16 psGeneratorIdNum = 0x100;

static HSD_SList* psTrackedList = NULL;
static HSD_Generator* psGeneratorCursor = NULL;
static HSD_Generator* psGeneratorHead = NULL;
static HSD_Generator* psGeneratorFree = NULL;
static HSD_CObj* psCamera = NULL;
static void (*psTypeSetupHook)(HSD_Generator*) = NULL;
static void (*psEmitHook)(HSD_Generator*, Mtx) = NULL;

void psInitGenerator(int num)
{
    HSD_Generator* gen;
    int i;

    psGeneratorHead = NULL;
    psGeneratorFree = NULL;
    for (i = num - 1; i >= 0; i--) {
        gen = HSD_MemAlloc(sizeof(HSD_Generator));
        memset(gen, 0, sizeof(HSD_Generator));
        if (gen == NULL) {
            return;
        }
        gen->next = psGeneratorFree;
        psGeneratorFree = gen;
    }
    psNumGenerator = 0;
    psPeakGenerator = 0;
    psTrackedList = NULL;
    psCamera = NULL;
    psEmitHook = NULL;
    psTypeSetupHook = NULL;
    psGeneratorCursor = NULL;
}

// Not linked in this game: the linker stripped the generator emission code
// that sat here. Only the order of its float constants survives, in the
// .sdata2 pool (0.0, 1.0, sqrtf's 0.5 and 3.0, 1.19e-7, FLT_MIN, +-pi/2, and
// only then the ones psAddGenerator creates), so this keeps the opening of
// Melee's later version of that function, which creates them in that order.
f32 psGeneratorEmit(HSD_Generator* gen)
{
    f32 angle1;
    f32 angle3;
    f32 speed;
    f32 azimuth;

    angle3 = angle1 = 0.0F;
    if (gen->count < 1.0F) {
        return gen->count;
    }
    speed = sqrtf(gen->vel.z * gen->vel.z +
                  (gen->vel.x * gen->vel.x + gen->vel.y * gen->vel.y));
    if ((gen->type & 0xF) != 1 && speed > 1.1920929e-7F) {
        if (fabs(gen->vel.z) < 1.1754944e-38F) {
            if (gen->vel.y >= 0.0F) {
                azimuth = 1.5707964F;
            } else {
                azimuth = -1.5707964F;
            }
        } else {
            azimuth = atan2(gen->vel.y, gen->vel.z);
        }
        angle1 = azimuth;
    }
    return angle1 + angle3;
}

static inline HSD_Generator* allocGenerator(void)
{
    HSD_Generator* gen;

    if (psGeneratorFree == NULL) {
        psGeneratorFree = HSD_MemAlloc(sizeof(HSD_Generator));
        memset(psGeneratorFree, 0, sizeof(HSD_Generator));
    }
    gen = psGeneratorFree;
    if (gen == NULL) {
        return NULL;
    }

    psNumGenerator++;
    if (psNumGenerator > psPeakGenerator) {
        psPeakGenerator = psNumGenerator;
    }

    psGeneratorFree = gen->next;
    if (psGeneratorCursor == NULL || psGeneratorCursor->next == NULL) {
        if (psGeneratorHead == NULL) {
            gen->next = NULL;
            psGeneratorHead = gen;
        } else {
            gen->next = psGeneratorHead->next;
            psGeneratorHead->next = gen;
        }
    } else {
        gen->next = psGeneratorCursor->next->next;
        psGeneratorCursor->next->next = gen;
    }

    psGeneratorIdNum++;
    if (psGeneratorIdNum < 0x100) {
        psGeneratorIdNum = 0x100;
    }
    gen->idnum = psGeneratorIdNum;
    gen->appsrt = NULL;
    gen->userfunc = NULL;
    return gen;
}

HSD_Generator* psAddGeneratorJObj(s32 linkNo, s32 bank, s32 id, HSD_JObj* jobj)
{
    HSD_Generator* gen;

    gen = psAddGenerator(linkNo, bank, id);
    if (gen == NULL) {
        return NULL;
    }
    if (gen != NULL) {
        gen->jobj = jobj;
        if (jobj != NULL) {
            ref_INC(jobj);
        }
    }
    gen->type |= 0x200;
    return gen;
}

HSD_Generator* psAddGenerator(s32 linkNo, s32 bank, s32 id)
{
    HSD_Generator* gen;

    if (bank >= PS_NUM_BANKS) {
        return NULL;
    }
    if (linkNo >= PS_NUM_LINKS) {
        return NULL;
    }
    if (id >= psCmdListArray[bank]) {
        return NULL;
    }
    if (psCmdListTable[bank][id] == NULL) {
        return NULL;
    }

    gen = allocGenerator();
    if (gen != NULL) {
        gen->type = psCmdListTable[bank][id]->type;
        gen->bank = bank;
        gen->linkNo = linkNo;
        gen->kind = psCmdListTable[bank][id]->kind;
        gen->texGroup = psCmdListTable[bank][id]->texGroup;
        gen->life = psCmdListTable[bank][id]->life;
        gen->genLife = psCmdListTable[bank][id]->genLife;
        gen->pos.z = 0.0F;
        gen->pos.y = 0.0F;
        gen->pos.x = 0.0F;
        gen->vel.x = psCmdListTable[bank][id]->vx;
        gen->vel.y = psCmdListTable[bank][id]->vy;
        gen->vel.z = psCmdListTable[bank][id]->vz;
        gen->grav = psCmdListTable[bank][id]->grav;
        gen->fric = psCmdListTable[bank][id]->fric;
        gen->size = psCmdListTable[bank][id]->size;
        gen->cmdList = psCmdListTable[bank][id]->cmdList;
        gen->radius = psCmdListTable[bank][id]->radius;
        gen->angle = psCmdListTable[bank][id]->angle;
        gen->random = psCmdListTable[bank][id]->random;

        if (gen->kind & 0x100) {
            if (gen->random < 0.0F) {
                gen->count = (1.0F + gen->random > 1.1920929e-7F) ? 1.0F : 0.0F;
            } else {
                gen->count = 0.9999999F;
            }
        } else if (gen->random < 0.0F) {
            gen->count = 0.0F;
        } else {
            gen->count = HSD_Randf();
        }

        {
            HSD_PSTexGroup* tg = psTexGroupArray[bank][gen->texGroup];
            if (tg != NULL && tg->palflag != 0) {
                gen->kind |= 0x10;
            }
        }

        gen->jobj = NULL;
        gen->numChild = 0;

        switch (gen->type & 0xF) {
        case 0:
        case 3:
        case 4: {
            HSD_PSCmdList* c = psCmdListTable[bank][id];
            f32 p1 = c->param1;
            if (p1 == 0.0F && c->param2 == 0.0F) {
                gen->aux.disc.minAngle = 0.0F;
                gen->aux.disc.maxAngle = 6.2831855F;
            } else {
                gen->aux.disc.minAngle = p1;
                gen->aux.disc.maxAngle = psCmdListTable[bank][id]->param2;
            }
            break;
        }
        case 1:
            gen->aux.line.x2 = psCmdListTable[bank][id]->param1;
            gen->aux.line.y2 = psCmdListTable[bank][id]->param2;
            gen->aux.line.z2 = psCmdListTable[bank][id]->param3;
            break;
        case 2:
            break;
        case 6:
        case 7: {
            HSD_PSCmdList* c = psCmdListTable[bank][id];
            f32 p1 = c->param1;
            if (p1 == 0.0F && c->param2 == 0.0F) {
                gen->aux.cone.minAngle = 0.0F;
                gen->aux.cone.maxAngle = 6.2831855F;
            } else {
                gen->aux.cone.minAngle = p1;
                gen->aux.cone.maxAngle = psCmdListTable[bank][id]->param2;
            }
            gen->aux.cone.height = psCmdListTable[bank][id]->param3;
            break;
        }
        case 5: {
            gen->aux.rect.xx = gen->aux.rect.x =
                psCmdListTable[bank][id]->param1;
            gen->aux.rect.yy = gen->aux.rect.y =
                psCmdListTable[bank][id]->param2;
            gen->aux.rect.zz = gen->aux.rect.z =
                psCmdListTable[bank][id]->param3;
            gen->aux.rect.zy = 0.0F;
            gen->aux.rect.zx = 0.0F;
            gen->aux.rect.yz = 0.0F;
            gen->aux.rect.yx = 0.0F;
            gen->aux.rect.xz = 0.0F;
            gen->aux.rect.xy = 0.0F;
            gen->aux.rect.flag = 0;
            if (psCmdListTable[bank][id]->param1 < 0.0F) {
                gen->aux.rect.flag |= 1;
            }
            if (psCmdListTable[bank][id]->param2 < 0.0F) {
                gen->aux.rect.flag |= 2;
            }
            if (psCmdListTable[bank][id]->param3 < 0.0F) {
                gen->aux.rect.flag |= 4;
            }
            break;
        }
        case 8: {
            f32 mag;

            gen->aux.sphere.speed =
                sqrtf(gen->vel.x * gen->vel.x + gen->vel.y * gen->vel.y +
                      gen->vel.z * gen->vel.z);

            mag = sqrtf(gen->vel.x * gen->vel.x + gen->vel.z * gen->vel.z);

            if (mag < 1.1754944e-38F) {
                if (gen->vel.y >= 0.0F) {
                    gen->aux.sphere.latMid = 1.5707964F;
                } else {
                    gen->aux.sphere.latMid = -1.5707964F;
                }
            } else {
                gen->aux.sphere.latMid = atan2(gen->vel.y, mag);
            }

            if (fabs(gen->vel.x) < 1.1754943508222875e-38) {
                if (gen->vel.z >= 0.0F) {
                    gen->aux.sphere.lonMid = 1.5707964F;
                } else {
                    gen->aux.sphere.lonMid = -1.5707964F;
                }
            } else {
                gen->aux.sphere.lonMid = atan2(gen->vel.z, gen->vel.x);
            }
            gen->aux.sphere.latRange = psCmdListTable[bank][id]->param1;
            if (gen->aux.sphere.latRange < 0.0F) {
                gen->aux.sphere.latRange = -gen->aux.sphere.latRange;
                gen->aux.sphere.speed = -gen->aux.sphere.speed;
            }
            gen->aux.sphere.lonRange = psCmdListTable[bank][id]->param2;
            break;
        }
        default:
            if (psTypeSetupHook != NULL) {
                psTypeSetupHook(gen);
            }
            break;
        }

        if (gen->kind & 0x20000) {
            gen->type |= 0x100;
            psAddGeneratorAppSRT_begin(gen, 0);
            if (gen->appsrt != NULL) {
                gen->appsrt->xA2 = 1;
                gen->appsrt->gp = gen;
            }
        }
    }
    return gen;
}

HSD_Generator* psAddGeneratorJObjTracked(s32 linkNo, s32 bank, s32 id,
                                         HSD_JObj* jobj)
{
    HSD_Generator* gen;

    gen = psAddGenerator(linkNo, bank, id);
    if (gen == NULL) {
        return NULL;
    }
    if (gen != NULL) {
        gen->jobj = jobj;
        if (jobj != NULL) {
            ref_INC(jobj);
        }
    }
    gen->type |= 0x200;
    psTrackedList = HSD_SListAllocAndAppend(psTrackedList, gen);
    return gen;
}

static inline void psCObjUnref(HSD_CObj* cobj)
{
    if (cobj != NULL && ref_DEC(cobj)) {
        if (cobj != NULL) {
            HSD_OBJECT_METHOD(cobj)->release((HSD_Class*) cobj);
            HSD_OBJECT_METHOD(cobj)->destroy((HSD_Class*) cobj);
        }
    }
}

void psSetCamera(HSD_CObj* cobj)
{
    if (psCamera != NULL) {
        psCObjUnref(psCamera);
    }
    if (cobj != NULL) {
        ref_INC(cobj);
    }
    psCamera = cobj;
}
