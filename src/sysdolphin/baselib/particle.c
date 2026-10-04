// Original decompilation work for this project (HSD particle system, early
// revision). The structure follows Melee's later particle.c.
#include "particle.h"

#include <dolphin/os.h>

#include "object.h"
#include "psappsrt.h"
#include "psstructs.h"

static int (**psCallback)(HSD_Particle* part) = NULL;

u16 psPeakAppSRT = 0;
u16 psPeakGenerator = 0;
static u16 psPeakParticle = 0;
u16 psNumAppSRT = 0;
u16 psNumGenerator = 0;
static u16 psNumParticle = 0;

u32* psRefArray[PS_NUM_BANKS];
HSD_PSFormGroup** psFormGroupArray[PS_NUM_BANKS];
HSD_PSTexGroup** psTexGroupArray[PS_NUM_BANKS];
HSD_PSFormGroup** psNumCmdList[PS_NUM_BANKS];
int psCmdListArray[PS_NUM_BANKS];
HSD_PSCmdList** psCmdListTable[PS_NUM_BANKS];
static HSD_JObj* psPointJObj[8];

// Not linked in this game: the linker stripped it. It is kept because it is
// the first user of the bank tables, and the order of first use in the unit
// sets their order in .bss. Adapted from Melee's later psInitDataBankLoad.
void psInitDataBankLoad(int bank, const int* cmdBank, const int* texBank,
                        const u32* ref, const int* formBank)
{
    u16 version;

    if (formBank != NULL && *formBank != *texBank) {
        OSPanic(__FILE__, 177,
                "illigal form data (strange number of group)\n");
    }

    psRefArray[bank] = (u32*) ref;
    ((s32*) psFormGroupArray)[bank] = *texBank;
    psTexGroupArray[bank] = (HSD_PSTexGroup**) (texBank + 1);

    if (formBank != NULL) {
        psNumCmdList[bank] = (HSD_PSFormGroup**) (formBank + 1);
    } else {
        psNumCmdList[bank] = NULL;
    }

    version = *(u16*) cmdBank;
    switch (version) {
    case 0:
        psCmdListArray[bank] = cmdBank[1];
        psCmdListTable[bank] = (HSD_PSCmdList**) (cmdBank + 2);
        break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43: {
        s32 count = cmdBank[1];
        psCmdListArray[bank] = cmdBank[2] + count;
        psCmdListTable[bank] = (HSD_PSCmdList**) (cmdBank + 3 - count);
        break;
    }
    default:
        OSPanic(__FILE__, 207, "psInitDataBanks: unknown version\n");
    }
}

void psInitParticle(int num)
{
    int i;

    psInitParticleAlloc(num);
    psNumParticle = 0;
    psPeakParticle = 0;
    for (i = 0; i < PS_NUM_BANKS; i++) {
        psCmdListArray[i] = 0;
        psFormGroupArray[i] = NULL;
        psCmdListTable[i] = NULL;
        psTexGroupArray[i] = NULL;
        psNumCmdList[i] = NULL;
        psRefArray[i] = NULL;
    }
    psCallback = NULL;
    psPointJObj[0] = NULL;
    psPointJObj[1] = NULL;
    psPointJObj[2] = NULL;
    psPointJObj[3] = NULL;
    psPointJObj[4] = NULL;
    psPointJObj[5] = NULL;
    psPointJObj[6] = NULL;
    psPointJObj[7] = NULL;
}

void psSetPointJObjNodup(HSD_JObj* jobj, int no)
{
    int i;

    if (no < 0 || no > 8) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (psPointJObj[i] == jobj) {
            HSD_JObjUnref(psPointJObj[i]);
            psPointJObj[i] = NULL;
        }
    }
    if (no != 0) {
        psPointJObj[no - 1] = jobj;
        ref_INC(jobj);
    }
}
