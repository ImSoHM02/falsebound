// Original decompilation work for this project. This game links a reduced,
// early revision of HSD's particle system (particle.c, generator.c and
// psappsrt.c only; the display, update and data-bank code is absent), so
// this header replaces the one Melee's later revision uses. The struct types
// are in psstructs.h.
#ifndef SYSDOLPHIN_BASELIB_PARTICLE_H
#define SYSDOLPHIN_BASELIB_PARTICLE_H

#include <Runtime/platform.h>

#include <sysdolphin/baselib/forward.h>

#include <sysdolphin/baselib/jobj.h>
#include <sysdolphin/baselib/psstructs.h>

/// Number of data banks (and so entries in each of the bank tables).
#define PS_NUM_BANKS 64
/// Number of generator link numbers (and so lists) the system keeps.
#define PS_NUM_LINKS 8

void psInitParticle(int num);
void psSetPointJObjNodup(HSD_JObj* jobj, int no);

/// Not linked in this game (see particle.c).
void psInitDataBankLoad(int bank, const int* cmdBank, const int* texBank,
                        const u32* ref, const int* formBank);

// Per-bank tables, defined in particle.c. A bank is a loaded particle data
// archive; psCmdListTable[bank][i] is the i'th generator command list in it.
extern u32* psRefArray[PS_NUM_BANKS];
extern HSD_PSFormGroup** psFormGroupArray[PS_NUM_BANKS];
extern HSD_PSTexGroup** psTexGroupArray[PS_NUM_BANKS];
extern HSD_PSFormGroup** psNumCmdList[PS_NUM_BANKS];
extern int psCmdListArray[PS_NUM_BANKS];
extern HSD_PSCmdList** psCmdListTable[PS_NUM_BANKS];

// Live and peak object counts, defined in particle.c and updated by the
// allocators in generator.c and psappsrt.c.
extern u16 psPeakAppSRT;
extern u16 psPeakGenerator;
extern u16 psNumAppSRT;
extern u16 psNumGenerator;

#endif
