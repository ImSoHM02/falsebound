// Reconstructed from the GYFEA4 binary (Metrowerks PPC EABI C++ exception unwinder). __register_fragment and
// __unregister_fragment are adapted from doldecomp/melee src/Runtime/Gecko_ExceptionPPC.c @ 3a2a8c0; the rest is
// written from the disassembly. Self-contained: MSL's stdbool.h and stddef.h clash with C++ keywords.

typedef struct __eti_init_info {
    void* eti_start;
    void* eti_end;
    void* code_start;
    unsigned long code_size;
} __eti_init_info;

extern "C" {
int __register_fragment(__eti_init_info*, char* TOC);
void __unregister_fragment(int fragmentID);
char __throw_catch_compare(const char* throwtype, const char* catchtype, int* offset_result);
void __throw(char* throwtype, void* location, void* dtor);
void __end__catch(struct CatchInfo* catchinfo);
void __unexpected(struct CatchInfo* catchinfo);
}

namespace std {
void terminate();
void unexpected();

class exception {
public:
    exception() throw() {}
    virtual ~exception() throw() {}
    virtual const char* what() const throw();
};

class bad_exception : public exception {
public:
    bad_exception() throw() {}
    virtual ~bad_exception() throw() {}
    virtual const char* what() const throw() { return "bad_exception\0\0\0exception"; }
};
} // namespace std

typedef struct CatchInfo {
    void* location;
    char* typeinfo;
    void* dtor;
    void* sublocation;
    long pointercopy;
    void* stacktop;
} CatchInfo;

// Exception action types (low 7 bits of the first byte; bit 7 ends the list).
enum {
    EXACTION_ENDBIT = 0x80,
    EXACTION_TYPEMASK = 0x7F,
    EXACTION_ENDOFLIST = 0,
    EXACTION_BRANCH = 1,
    EXACTION_DESTROYLOCAL = 2,
    EXACTION_DESTROYLOCALCOND = 3,
    EXACTION_DESTROYLOCALPOINTER = 4,
    EXACTION_DESTROYLOCALARRAY = 5,
    EXACTION_DESTROYBASE = 6,
    EXACTION_DESTROYMEMBER = 7,
    EXACTION_DESTROYMEMBERCOND = 8,
    EXACTION_DESTROYMEMBERARRAY = 9,
    EXACTION_DELETEPOINTER = 10,
    EXACTION_DELETEPOINTERCOND = 11,
    EXACTION_CATCHBLOCK = 12,
    EXACTION_ACTIVECATCHBLOCK = 13,
    EXACTION_TERMINATE = 14,
    EXACTION_SPECIFICATION = 15,
    EXACTION_CATCHBLOCK_32 = 16
};

typedef struct ex_branch {
    unsigned char action;
    unsigned char pad;
    unsigned short target;
} ex_branch;

typedef struct ex_destroylocal {
    unsigned char action;
    unsigned char pad;
    short local;
    void* dtor;
} ex_destroylocal;

typedef struct ex_destroylocalcond {
    unsigned char action;
    unsigned char flags;
    short cond;
    short local;
    void* dtor;
} ex_destroylocalcond;

typedef struct ex_destroylocalpointer {
    unsigned char action;
    unsigned char flags;
    short local;
    void* dtor;
} ex_destroylocalpointer;

typedef struct ex_destroylocalarray {
    unsigned char action;
    unsigned char pad;
    short localarray;
    unsigned short elements;
    unsigned short element_size;
    void* dtor;
} ex_destroylocalarray;

typedef struct ex_destroybase {
    unsigned char action;
    unsigned char flags;
    short objectptr;
    long offset;
    void* dtor;
} ex_destroybase;

typedef struct ex_destroymembercond {
    unsigned char action;
    unsigned char flags;
    short cond;
    short objectptr;
    long offset;
    void* dtor;
} ex_destroymembercond;

typedef struct ex_destroymemberarray {
    unsigned char action;
    unsigned char flags;
    short objectptr;
    long offset;
    long elements;
    long element_size;
    void* dtor;
} ex_destroymemberarray;

typedef struct ex_deletepointer {
    unsigned char action;
    unsigned char flags;
    short objectptr;
    void* deletefunc;
} ex_deletepointer;

typedef struct ex_deletepointercond {
    unsigned char action;
    unsigned char flags;
    short cond;
    short objectptr;
    void* deletefunc;
} ex_deletepointercond;

typedef struct ex_catchblock {
    unsigned char action;
    unsigned char pad;
    short unused;
    char* catch_type;
    unsigned short catch_pc_offset;
    short cinfo_ref;
} ex_catchblock;

typedef struct ex_catchblock_32 {
    unsigned char action;
    unsigned char pad;
    short unused;
    char* catch_type;
    long catch_pc_offset;
    long cinfo_ref;
} ex_catchblock_32;

typedef struct ex_activecatchblock {
    unsigned char action;
    unsigned char pad;
    short cinfo_ref;
} ex_activecatchblock;

typedef struct ex_specification {
    unsigned char action;
    unsigned char pad;
    unsigned short specs;
    long pcoffset;
    long cinfo_ref;
    char* spec[1];
} ex_specification;

typedef struct ex_pcaction_small {
    unsigned short start;
    unsigned short end;
    unsigned short action;
} ex_pcaction_small;

typedef struct ex_pcaction_large {
    unsigned long start;
    unsigned short length;
    unsigned short action;
} ex_pcaction_large;

typedef struct ExceptionTableSmall {
    unsigned short flags;
    ex_pcaction_small actions[1];
} ExceptionTableSmall;

typedef struct ExceptionTableLarge {
    unsigned short flags;
    unsigned short pad;
    ex_pcaction_large actions[1];
} ExceptionTableLarge;

#define EXA_BIT7(f) ((f) >> 7)
#define EXA_BIT6(f) (((f) >> 6) & 1)
#define EXFLAGS_GPRS(f) ((f) >> 11)
#define EXFLAGS_FPRS(f) (((f) >> 6) & 0x1F)
#define EXFLAGS_HASFP(f) (((f) >> 4) & 1)
#define EXFLAGS_LARGE(f) (((f) >> 3) & 1)
#define EXFLAGS_VECTORS(f) (((f) >> 1) & 1)

typedef struct ExceptionTableIndex {
    unsigned long function_offset;
    unsigned long function_size;
    unsigned long exception_table;
} ExceptionTableIndex;

typedef struct ExceptionInfo {
    ExceptionTableSmall* exception_record;
    char* current_function;
    char* action_pointer;
    char* code_section;
    char* data_section;
    char* TOC;
} ExceptionInfo;

typedef struct ActionCursor {
    ExceptionInfo info;
    char* SP;
    char* FP;
    unsigned long r31;
} ActionCursor;

typedef struct Reg16 {
    double d;
    float f0;
    float f1;
} Reg16;

typedef struct ThrowContext {
    Reg16 FPR[32];
    unsigned long GPR[32];
    unsigned long CR;
    char* SP;
    char* FP;
    char* throwSP;
    char* returnaddr;
    char* throwtype;
    void* location;
    void* dtor;
    CatchInfo* catchinfo;
} ThrowContext;

typedef struct FragmentInfo {
    ExceptionTableIndex* exception_start;
    ExceptionTableIndex* exception_end;
    char* code_start;
    char* code_end;
    char* data_start;
    char* data_end;
    char* TOC;
    int active;
} FragmentInfo;

typedef struct ProcessInfo {
    __eti_init_info* exception_info;
    char* TOC;
    int active;
} ProcessInfo;

static ProcessInfo fragmentinfo[1];

typedef void (*DtorFn)(void*, short);
typedef void (*DeleteFn)(void*);

static void ExPPC_ThrowHandler(ThrowContext* context);
static void ExPPC_UnwindStack(ThrowContext* context, ExceptionInfo* info, char* catchaction);
static char* ExPPC_PopStackFrame(ThrowContext* context, ExceptionInfo* info);
static unsigned char ExPPC_NextAction(ActionCursor* cursor);
static void ExPPC_FindExceptionRecord(char* returnaddr, ExceptionInfo* info);

// The original link kept every function of this unit although nothing in the DOL references them (the C++ unwinder
// is only reached through compiler-generated calls and extab entries), so they are kept alive explicitly.
#pragma force_active on

static asm void ExPPC_LongJump(register ThrowContext* context, register void* newRTOC, register void* newPC)
{
    nofralloc
    mr r8, newPC
    mr r2, newRTOC
    lwz r0, 0x280(context)
    mtcrf 255, r0
    lmw r13, 0x234(context)
    addi r7, context, 0xe8
    psq_lx f14, r0, r7, 0, 0
    lfd f14, 0xe0(context)
    addi r7, context, 0xf8
    psq_lx f15, r0, r7, 0, 0
    lfd f15, 0xf0(context)
    addi r7, context, 0x108
    psq_lx f16, r0, r7, 0, 0
    lfd f16, 0x100(context)
    addi r7, context, 0x118
    psq_lx f17, r0, r7, 0, 0
    lfd f17, 0x110(context)
    addi r7, context, 0x128
    psq_lx f18, r0, r7, 0, 0
    lfd f18, 0x120(context)
    addi r7, context, 0x138
    psq_lx f19, r0, r7, 0, 0
    lfd f19, 0x130(context)
    addi r7, context, 0x148
    psq_lx f20, r0, r7, 0, 0
    lfd f20, 0x140(context)
    addi r7, context, 0x158
    psq_lx f21, r0, r7, 0, 0
    lfd f21, 0x150(context)
    addi r7, context, 0x168
    psq_lx f22, r0, r7, 0, 0
    lfd f22, 0x160(context)
    addi r7, context, 0x178
    psq_lx f23, r0, r7, 0, 0
    lfd f23, 0x170(context)
    addi r7, context, 0x188
    psq_lx f24, r0, r7, 0, 0
    lfd f24, 0x180(context)
    addi r7, context, 0x198
    psq_lx f25, r0, r7, 0, 0
    lfd f25, 0x190(context)
    addi r7, context, 0x1a8
    psq_lx f26, r0, r7, 0, 0
    lfd f26, 0x1a0(context)
    addi r7, context, 0x1b8
    psq_lx f27, r0, r7, 0, 0
    lfd f27, 0x1b0(context)
    addi r7, context, 0x1c8
    psq_lx f28, r0, r7, 0, 0
    lfd f28, 0x1c0(context)
    addi r7, context, 0x1d8
    psq_lx f29, r0, r7, 0, 0
    lfd f29, 0x1d0(context)
    addi r7, context, 0x1e8
    psq_lx f30, r0, r7, 0, 0
    lfd f30, 0x1e0(context)
    addi r7, context, 0x1f8
    psq_lx f31, r0, r7, 0, 0
    lfd f31, 0x1f0(context)
    mtlr r8
    lwz r1, 0x28c(context)
    lwz context, 0x284(context)
    lwz context, 0(context)
    stw context, 0(r1)
    blr
}

asm void __throw(char* throwtype, void* location, void* dtor)
{
    nofralloc
    stwu r1, -0x2c0(r1)
    mflr r0
    stw r0, 0x2c4(r1)
    stw r3, 8(r1)
    stw r4, 0xc(r1)
    stw r5, 0x10(r1)
    stmw r13, 0x24c(r1)
    stfd f14, 0xf8(r1)
    addi r3, r1, 0x100
    psq_stx f14, r0, r3, 0, 0
    stfd f15, 0x108(r1)
    addi r3, r1, 0x110
    psq_stx f15, r0, r3, 0, 0
    stfd f16, 0x118(r1)
    addi r3, r1, 0x120
    psq_stx f16, r0, r3, 0, 0
    stfd f17, 0x128(r1)
    addi r3, r1, 0x130
    psq_stx f17, r0, r3, 0, 0
    stfd f18, 0x138(r1)
    addi r3, r1, 0x140
    psq_stx f18, r0, r3, 0, 0
    stfd f19, 0x148(r1)
    addi r3, r1, 0x150
    psq_stx f19, r0, r3, 0, 0
    stfd f20, 0x158(r1)
    addi r3, r1, 0x160
    psq_stx f20, r0, r3, 0, 0
    stfd f21, 0x168(r1)
    addi r3, r1, 0x170
    psq_stx f21, r0, r3, 0, 0
    stfd f22, 0x178(r1)
    addi r3, r1, 0x180
    psq_stx f22, r0, r3, 0, 0
    stfd f23, 0x188(r1)
    addi r3, r1, 0x190
    psq_stx f23, r0, r3, 0, 0
    stfd f24, 0x198(r1)
    addi r3, r1, 0x1a0
    psq_stx f24, r0, r3, 0, 0
    stfd f25, 0x1a8(r1)
    addi r3, r1, 0x1b0
    psq_stx f25, r0, r3, 0, 0
    stfd f26, 0x1b8(r1)
    addi r3, r1, 0x1c0
    psq_stx f26, r0, r3, 0, 0
    stfd f27, 0x1c8(r1)
    addi r3, r1, 0x1d0
    psq_stx f27, r0, r3, 0, 0
    stfd f28, 0x1d8(r1)
    addi r3, r1, 0x1e0
    psq_stx f28, r0, r3, 0, 0
    stfd f29, 0x1e8(r1)
    addi r3, r1, 0x1f0
    psq_stx f29, r0, r3, 0, 0
    stfd f30, 0x1f8(r1)
    addi r3, r1, 0x200
    psq_stx f30, r0, r3, 0, 0
    stfd f31, 0x208(r1)
    addi r3, r1, 0x210
    psq_stx f31, r0, r3, 0, 0
    mfcr r3
    stw r3, 0x298(r1)
    lwz r3, 0(r1)
    lwz r4, 4(r3)
    stw r3, 0x29c(r1)
    stw r3, 0x2a4(r1)
    stw r4, 0x2a8(r1)
    lwz r3, 8(r1)
    stw r3, 0x2ac(r1)
    lwz r3, 0xc(r1)
    stw r3, 0x2b0(r1)
    lwz r3, 0x10(r1)
    stw r3, 0x2b4(r1)
    addi r3, r1, 0x18
    bl ExPPC_ThrowHandler
    nop
    lwz r0, 0x2c4(r1)
    mtlr r0
    addi r1, r1, 0x2c0
    blr
}

void __end__catch(CatchInfo* catchinfo)
{
    if (catchinfo->location && catchinfo->dtor) {
        ((DtorFn)catchinfo->dtor)(catchinfo->location, -1);
    }
}

static inline int ExPPC_SpecMatches(char* throwtype, ex_specification* spec)
{
    int i;
    int offset;
    for (i = 0; i < spec->specs; i++) {
        if (__throw_catch_compare(throwtype, spec->spec[i], &offset)) {
            return 1;
        }
    }
    return 0;
}

static inline unsigned char ExPPC_CurrentAction(ActionCursor* cursor)
{
    if (cursor->info.action_pointer == 0) {
        return 0;
    }
    return *(unsigned char*)cursor->info.action_pointer & EXACTION_TYPEMASK;
}

static void ExPPC_ThrowHandler(ThrowContext* context)
{
    ExceptionInfo info;
    ActionCursor cursor;
    unsigned char action;
    long offset;

    ExPPC_FindExceptionRecord(context->returnaddr, &info);
    if (info.exception_record == 0) {
        std::terminate();
    }
    context->FP = EXFLAGS_HASFP(info.exception_record->flags) ? (char*)context->GPR[31] : context->SP;

    if (context->throwtype == 0) {
        CatchInfo* catchinfo;

        cursor.info = info;
        cursor.SP = context->SP;
        cursor.FP = context->FP;
        cursor.r31 = context->GPR[31];
        action = ExPPC_CurrentAction(&cursor);
        for (;;) {
            switch (action) {
            case EXACTION_ACTIVECATCHBLOCK:
                goto found_active;
            case EXACTION_BRANCH:
            case EXACTION_TERMINATE:
            default:
                std::terminate();
                goto found_active;
            case EXACTION_ENDOFLIST:
            case EXACTION_DESTROYLOCAL:
            case EXACTION_DESTROYLOCALCOND:
            case EXACTION_DESTROYLOCALPOINTER:
            case EXACTION_DESTROYLOCALARRAY:
            case EXACTION_DESTROYBASE:
            case EXACTION_DESTROYMEMBER:
            case EXACTION_DESTROYMEMBERCOND:
            case EXACTION_DESTROYMEMBERARRAY:
            case EXACTION_DELETEPOINTER:
            case EXACTION_DELETEPOINTERCOND:
            case EXACTION_CATCHBLOCK:
            case EXACTION_SPECIFICATION:
            case EXACTION_CATCHBLOCK_32:
                action = ExPPC_NextAction(&cursor);
                break;
            }
        }
    found_active:
        catchinfo = (CatchInfo*)(cursor.FP + ((ex_activecatchblock*)cursor.info.action_pointer)->cinfo_ref);
        context->throwtype = catchinfo->typeinfo;
        context->location = catchinfo->location;
        context->dtor = 0;
        context->catchinfo = catchinfo;
    } else {
        context->catchinfo = 0;
    }

    cursor.info = info;
    cursor.SP = context->SP;
    cursor.FP = context->FP;
    cursor.r31 = context->GPR[31];
    action = ExPPC_CurrentAction(&cursor);
    for (;;) {
        switch (action) {
        case EXACTION_CATCHBLOCK_32:
            if (__throw_catch_compare(context->throwtype, ((ex_catchblock_32*)cursor.info.action_pointer)->catch_type,
                                      (int*)&offset)) {
                goto found_handler;
            }
            break;
        case EXACTION_CATCHBLOCK:
            if (__throw_catch_compare(context->throwtype, ((ex_catchblock*)cursor.info.action_pointer)->catch_type,
                                      (int*)&offset)) {
                goto found_handler;
            }
            break;
        case EXACTION_SPECIFICATION:
            if (!ExPPC_SpecMatches(context->throwtype, (ex_specification*)cursor.info.action_pointer)) {
                // Written this way to match the original build; see docs/hard-functions.md, ExPPC_ThrowHandler.
                ex_specification* spec = (0, (ex_specification*)cursor.info.action_pointer);
#pragma exception_terminate
                ExPPC_UnwindStack(context, &info, (char*)spec);
                {
                    CatchInfo* catchinfo = (CatchInfo*)(context->FP + spec->cinfo_ref);
                    catchinfo->location = context->location;
                    catchinfo->typeinfo = context->throwtype;
                    catchinfo->dtor = context->dtor;
                    catchinfo->stacktop = spec;
                }
                ExPPC_LongJump(context, info.TOC, info.current_function + spec->pcoffset);
            }
            break;
        case EXACTION_BRANCH:
        case EXACTION_TERMINATE:
        default:
            std::terminate();
            goto found_handler;
        case EXACTION_ENDOFLIST:
        case EXACTION_DESTROYLOCAL:
        case EXACTION_DESTROYLOCALCOND:
        case EXACTION_DESTROYLOCALPOINTER:
        case EXACTION_DESTROYLOCALARRAY:
        case EXACTION_DESTROYBASE:
        case EXACTION_DESTROYMEMBER:
        case EXACTION_DESTROYMEMBERCOND:
        case EXACTION_DESTROYMEMBERARRAY:
        case EXACTION_DELETEPOINTER:
        case EXACTION_DELETEPOINTERCOND:
        case EXACTION_ACTIVECATCHBLOCK:
            break;
        }
        action = ExPPC_NextAction(&cursor);
    }
found_handler:
    if (action == EXACTION_CATCHBLOCK_32) {
        ex_catchblock_32* catchblock = (ex_catchblock_32*)cursor.info.action_pointer;
        CatchInfo* catchinfo;
        ExPPC_UnwindStack(context, &info, (char*)catchblock);
        catchinfo = (CatchInfo*)(context->FP + catchblock->cinfo_ref);
        catchinfo->location = context->location;
        catchinfo->typeinfo = context->throwtype;
        catchinfo->dtor = context->dtor;
        if (*context->throwtype == '*') {
            catchinfo->sublocation = &catchinfo->pointercopy;
            catchinfo->pointercopy = *(long*)context->location + offset;
        } else {
            catchinfo->sublocation = (char*)context->location + offset;
        }
        ExPPC_LongJump(context, info.TOC, info.current_function + catchblock->catch_pc_offset);
    } else {
        ex_catchblock* catchblock = (ex_catchblock*)cursor.info.action_pointer;
        CatchInfo* catchinfo;
        ExPPC_UnwindStack(context, &info, (char*)catchblock);
        catchinfo = (CatchInfo*)(context->FP + catchblock->cinfo_ref);
        catchinfo->location = context->location;
        catchinfo->typeinfo = context->throwtype;
        catchinfo->dtor = context->dtor;
        if (*context->throwtype == '*') {
            catchinfo->sublocation = &catchinfo->pointercopy;
            catchinfo->pointercopy = *(long*)context->location + offset;
        } else {
            catchinfo->sublocation = (char*)context->location + offset;
        }
        ExPPC_LongJump(context, info.TOC, info.current_function + catchblock->catch_pc_offset);
    }
}

void __unexpected(CatchInfo* catchinfo)
{
    ex_specification* unexp = (ex_specification*)catchinfo->stacktop;
#pragma exception_magic
    try {
        std::unexpected();
    } catch (...) {
        if (ExPPC_SpecMatches(((CatchInfo*)&__exception_magic)->typeinfo, unexp)) {
            throw;
        }
        if (ExPPC_SpecMatches("!bad_exception!!", unexp)) {
            throw std::bad_exception();
        }
        if (ExPPC_SpecMatches("!std::bad_exception!!", unexp)) {
            throw std::bad_exception();
        }
    }
    std::terminate();
}

static void ExPPC_UnwindStack(ThrowContext* context, ExceptionInfo* info, char* catchaction)
{
#pragma exception_terminate
    for (;;) {
        char* ptr = info->action_pointer;
        unsigned char action;
        if (ptr == 0) {
            ExPPC_FindExceptionRecord(ExPPC_PopStackFrame(context, info), info);
            if (info->exception_record == 0) {
                std::terminate();
            }
            context->FP = EXFLAGS_HASFP(info->exception_record->flags) ? (char*)context->GPR[31] : context->SP;
            continue;
        }
        action = *(unsigned char*)ptr;
        switch (action & EXACTION_TYPEMASK) {
        case EXACTION_BRANCH:
            info->action_pointer = (char*)info->exception_record + ((ex_branch*)ptr)->target;
            break;
        case EXACTION_DESTROYLOCAL: {
            ex_destroylocal* ex = (ex_destroylocal*)info->action_pointer;
            ((DtorFn)ex->dtor)(context->FP + ex->local, -1);
            info->action_pointer += sizeof(ex_destroylocal);
            break;
        }
        case EXACTION_DESTROYLOCALCOND: {
            ex_destroylocalcond* ex = (ex_destroylocalcond*)info->action_pointer;
            char cond;
            if (EXA_BIT7(ex->flags)) {
                cond = (char)context->GPR[ex->cond];
            } else {
                cond = *(char*)(context->FP + ex->cond);
            }
            if (cond) {
                ((DtorFn)ex->dtor)(context->FP + ex->local, -1);
            }
            info->action_pointer += sizeof(ex_destroylocalcond);
            break;
        }
        case EXACTION_DESTROYLOCALPOINTER: {
            ex_destroylocalpointer* ex = (ex_destroylocalpointer*)info->action_pointer;
            void* object;
            if (EXA_BIT7(ex->flags)) {
                object = (void*)context->GPR[ex->local];
            } else {
                object = *(void**)(context->FP + ex->local);
            }
            ((DtorFn)ex->dtor)(object, -1);
            info->action_pointer += sizeof(ex_destroylocalpointer);
            break;
        }
        case EXACTION_DESTROYLOCALARRAY: {
            ex_destroylocalarray* ex = (ex_destroylocalarray*)info->action_pointer;
            long size;
            long i;
            char* p;
            i = ex->elements;
            size = ex->element_size;
            p = context->FP + ex->localarray;
            p += size * i;
            for (; i > 0; i--) {
                p -= size;
                ((DtorFn)ex->dtor)(p, -1);
            }
            info->action_pointer += sizeof(ex_destroylocalarray);
            break;
        }
        case EXACTION_DESTROYBASE: {
            ex_destroybase* ex = (ex_destroybase*)info->action_pointer;
            char* object;
            if (EXA_BIT7(ex->flags)) {
                object = (char*)context->GPR[ex->objectptr];
            } else {
                object = *(char**)(context->FP + ex->objectptr);
            }
            ((DtorFn)ex->dtor)(object + ex->offset, 0);
            info->action_pointer += sizeof(ex_destroybase);
            break;
        }
        case EXACTION_DESTROYMEMBER: {
            ex_destroybase* ex = (ex_destroybase*)info->action_pointer;
            char* object;
            if (EXA_BIT7(ex->flags)) {
                object = (char*)context->GPR[ex->objectptr];
            } else {
                object = *(char**)(context->FP + ex->objectptr);
            }
            ((DtorFn)ex->dtor)(object + ex->offset, -1);
            info->action_pointer += sizeof(ex_destroybase);
            break;
        }
        case EXACTION_DESTROYMEMBERCOND: {
            ex_destroymembercond* ex = (ex_destroymembercond*)info->action_pointer;
            char* object;
            short cond;
            if (EXA_BIT6(ex->flags)) {
                object = (char*)context->GPR[ex->objectptr];
            } else {
                object = *(char**)(context->FP + ex->objectptr);
            }
            if (EXA_BIT7(ex->flags)) {
                cond = (short)context->GPR[ex->cond];
            } else {
                cond = *(short*)(context->FP + ex->cond);
            }
            if (cond) {
                ((DtorFn)ex->dtor)(object + ex->offset, 0);
            }
            info->action_pointer += sizeof(ex_destroymembercond);
            break;
        }
        case EXACTION_DESTROYMEMBERARRAY: {
            ex_destroymemberarray* ex = (ex_destroymemberarray*)info->action_pointer;
            long size;
            long i;
            char* object;
            if (EXA_BIT7(ex->flags)) {
                object = (char*)context->GPR[ex->objectptr];
            } else {
                object = *(char**)(context->FP + ex->objectptr);
            }
            i = ex->elements;
            size = ex->element_size;
            object += ex->offset;
            object += size * i;
            for (; i > 0; i--) {
                object -= size;
                ((DtorFn)ex->dtor)(object, -1);
            }
            info->action_pointer += sizeof(ex_destroymemberarray);
            break;
        }
        case EXACTION_DELETEPOINTER: {
            ex_deletepointer* ex = (ex_deletepointer*)info->action_pointer;
            void* object;
            if (EXA_BIT7(ex->flags)) {
                object = (void*)context->GPR[ex->objectptr];
            } else {
                object = *(void**)(context->FP + ex->objectptr);
            }
            ((DeleteFn)ex->deletefunc)(object);
            info->action_pointer += sizeof(ex_deletepointer);
            break;
        }
        case EXACTION_DELETEPOINTERCOND: {
            ex_deletepointercond* ex = (ex_deletepointercond*)info->action_pointer;
            void* object;
            char cond;
            if (EXA_BIT6(ex->flags)) {
                object = (void*)context->GPR[ex->objectptr];
            } else {
                object = *(void**)(context->FP + ex->objectptr);
            }
            if (EXA_BIT7(ex->flags)) {
                cond = (char)context->GPR[ex->cond];
            } else {
                cond = *(char*)(context->FP + ex->cond);
            }
            if (cond) {
                ((DeleteFn)ex->deletefunc)(object);
            }
            info->action_pointer += sizeof(ex_deletepointercond);
            break;
        }
        case EXACTION_CATCHBLOCK:
            if (catchaction == ptr) {
                return;
            }
            info->action_pointer = ptr + sizeof(ex_catchblock);
            break;
        case EXACTION_CATCHBLOCK_32:
            if (catchaction == ptr) {
                return;
            }
            info->action_pointer = ptr + sizeof(ex_catchblock_32);
            break;
        case EXACTION_ACTIVECATCHBLOCK: {
            ex_activecatchblock* ex = (ex_activecatchblock*)info->action_pointer;
            CatchInfo* catchinfo = (CatchInfo*)(context->FP + ex->cinfo_ref);
            if (catchinfo->dtor) {
                if (context->location == catchinfo->location) {
                    context->dtor = catchinfo->dtor;
                } else {
                    ((DtorFn)catchinfo->dtor)(catchinfo->location, -1);
                }
            }
            info->action_pointer += sizeof(ex_activecatchblock);
            break;
        }
        case EXACTION_SPECIFICATION:
            if (catchaction == ptr) {
                return;
            }
            info->action_pointer += ((ex_specification*)ptr)->specs * sizeof(char*) +
                                    (sizeof(ex_specification) - sizeof(char*));
            break;
        case EXACTION_TERMINATE:
        default:
            std::terminate();
            break;
        }
        if (action & EXACTION_ENDBIT) {
            info->action_pointer = 0;
        }
    }
}

static char* ExPPC_PopStackFrame(ThrowContext* context, ExceptionInfo* info)
{
    unsigned short flags = info->exception_record->flags;
    char* newSP = *(char**)context->SP;
    int vectors = EXFLAGS_VECTORS(flags);
    int nfprs = EXFLAGS_FPRS(flags);
    char* fprs;
    char* gprs;
    int i;

    if (vectors) {
        fprs = newSP - nfprs * 16;
        gprs = fprs;
    } else {
        gprs = newSP - nfprs * 8;
    }

    if (vectors) {
        int k = 0;
        for (i = 32 - nfprs; i < 32; ++i, ++k) {
            Reg16* src = (Reg16*)fprs + k;
            context->FPR[i].f0 = src->f0;
            context->FPR[i].f1 = src->f1;
            context->FPR[i].d = src->d;
        }
    } else {
        int k = 0;
        for (i = 32 - nfprs; i < 32; ++i, ++k) {
            context->FPR[i].d = ((double*)gprs)[k];
        }
    }
    {
        int ngprs = EXFLAGS_GPRS(info->exception_record->flags);
        unsigned long* saved = (unsigned long*)gprs;
        int k;
        saved -= ngprs;
        for (i = 32 - ngprs, k = 0; i < 32; ++i, ++k) {
            context->GPR[i] = saved[k];
        }
    }
    context->SP = newSP;
    return *(char**)(newSP + 4);
}

static unsigned char ExPPC_NextAction(ActionCursor* cursor)
{
    for (;;) {
        if (cursor->info.action_pointer == 0 || (*(unsigned char*)cursor->info.action_pointer & EXACTION_ENDBIT)) {
            char* newSP = *(char**)cursor->SP;
            if (EXFLAGS_GPRS(cursor->info.exception_record->flags)) {
                cursor->r31 = *(unsigned long*)(newSP - EXFLAGS_FPRS(cursor->info.exception_record->flags) * 8 - 4);
            }
            ExPPC_FindExceptionRecord(*(char**)(newSP + 4), &cursor->info);
            if (cursor->info.exception_record == 0) {
                std::terminate();
            }
            cursor->SP = newSP;
            cursor->FP = EXFLAGS_HASFP(cursor->info.exception_record->flags) ? (char*)cursor->r31 : cursor->SP;
            if (cursor->info.action_pointer == 0) {
                continue;
            }
        } else {
            switch (*(unsigned char*)cursor->info.action_pointer) {
            case EXACTION_DESTROYLOCAL:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_destroylocal);
                break;
            case EXACTION_DESTROYLOCALCOND:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_destroylocalcond);
                break;
            case EXACTION_DESTROYLOCALPOINTER:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_destroylocalpointer);
                break;
            case EXACTION_DESTROYLOCALARRAY:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_destroylocalarray);
                break;
            case EXACTION_DESTROYBASE:
            case EXACTION_DESTROYMEMBER:
                cursor->info.action_pointer += sizeof(ex_destroybase);
                break;
            case EXACTION_DESTROYMEMBERCOND:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_destroymembercond);
                break;
            case EXACTION_DESTROYMEMBERARRAY:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_destroymemberarray);
                break;
            case EXACTION_DELETEPOINTER:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_deletepointer);
                break;
            case EXACTION_DELETEPOINTERCOND:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_deletepointercond);
                break;
            case EXACTION_CATCHBLOCK:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_catchblock);
                break;
            case EXACTION_CATCHBLOCK_32:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_catchblock_32);
                break;
            case EXACTION_ACTIVECATCHBLOCK:
                cursor->info.action_pointer = cursor->info.action_pointer + sizeof(ex_activecatchblock);
                break;
            case EXACTION_SPECIFICATION:
                cursor->info.action_pointer +=
                    ((ex_specification*)cursor->info.action_pointer)->specs * sizeof(char*) +
                    (sizeof(ex_specification) - sizeof(char*));
                break;
            default:
                std::terminate();
                break;
            }
        }
        {
            char* ap = cursor->info.action_pointer;
            unsigned char type = *(unsigned char*)ap & EXACTION_TYPEMASK;
            if (type == EXACTION_BRANCH) {
                cursor->info.action_pointer = (char*)cursor->info.exception_record + ((ex_branch*)ap)->target;
                return *(unsigned char*)cursor->info.action_pointer & EXACTION_TYPEMASK;
            }
            return type;
        }
    }
}

static inline int ExPPC_FindExceptionFragment(char* returnaddr, FragmentInfo* frag)
{
    ProcessInfo* f;
    int i;

    for (i = 0, f = fragmentinfo; i < 1; ++i, ++f) {
        if (f->active) {
            __eti_init_info* eti_info;
            eti_info = f->exception_info;
            for (;;) {
                if (!eti_info->code_size) {
                    break;
                }
                if (returnaddr >= (char*)eti_info->code_start && returnaddr < (char*)eti_info->code_start + eti_info->code_size) {
                    frag->exception_start = (ExceptionTableIndex*)eti_info->eti_start;
                    frag->exception_end = (ExceptionTableIndex*)eti_info->eti_end;
                    frag->code_start = 0;
                    frag->code_end = 0;
                    frag->data_start = 0;
                    frag->data_end = 0;
                    frag->TOC = f->TOC;
                    frag->active = f->active;
                    return 1;
                }
                ++eti_info;
            }
        }
    }
    return 0;
}

static void ExPPC_FindExceptionRecord(char* returnaddr, ExceptionInfo* info)
{
    FragmentInfo frag;
    FragmentInfo* fragment = &frag;
    ExceptionTableIndex* exceptionindex;
    long i;
    long k;
    ExceptionTableIndex* p;
    long j;
    unsigned long returnoffset;

    info->exception_record = 0;
    info->action_pointer = 0;

    if (!ExPPC_FindExceptionFragment(returnaddr, fragment)) {
        return;
    }

    info->code_section = fragment->code_start;
    info->data_section = fragment->data_start;
    exceptionindex = fragment->exception_start;
    info->TOC = fragment->TOC;
    j = fragment->exception_end - fragment->exception_start;
    returnoffset = returnaddr - fragment->code_start;

    i = 0;
    for (;;) {
        if (i > j) {
            return;
        }
        k = (i + j) / 2;
        p = exceptionindex + k;
        if (returnoffset < p->function_offset) {
            j = k - 1;
        } else if (returnoffset > p->function_offset + (p->function_size & 0x7FFFFFFF)) {
            i = k + 1;
        } else {
            ExceptionTableSmall* record;
            info->current_function = frag.code_start + p->function_offset;
            info->exception_record = (p->function_size >> 31) ? (ExceptionTableSmall*)&p->exception_table : (ExceptionTableSmall*)(frag.data_start + p->exception_table);
            record = info->exception_record;
            returnoffset -= p->function_offset;
            if (EXFLAGS_LARGE(record->flags)) {
                ex_pcaction_large* pc;
                for (pc = ((ExceptionTableLarge*)record)->actions; pc->start; ++pc) {
                    unsigned long end = pc->start + pc->length * 4;
                    if (pc->start <= returnoffset && end >= returnoffset) {
                        info->action_pointer = (char*)record + pc->action;
                        return;
                    }
                }
            } else {
                ex_pcaction_small* pc;
                for (pc = record->actions; pc->start; ++pc) {
                    if (pc->start <= returnoffset && pc->end >= returnoffset) {
                        info->action_pointer = (char*)record + pc->action;
                        return;
                    }
                }
            }
            return;
        }
    }
}

#pragma force_active reset

#pragma peephole off

void __unregister_fragment(int fragmentID)
{
    ProcessInfo* f;
    if (fragmentID >= 0 && fragmentID < 1) {
        f = &fragmentinfo[fragmentID];
        f->exception_info = 0;
        f->TOC = 0;
        f->active = 0;
    }
}

int __register_fragment(struct __eti_init_info* info, char* TOC)
{
    ProcessInfo* f;
    int i;

    for (i = 0, f = fragmentinfo; i < 1; ++i, ++f) {
        if (f->active == 0) {
            f->exception_info = info;
            f->TOC = TOC;
            f->active = 1;
            return i;
        }
    }

    return -1;
}
