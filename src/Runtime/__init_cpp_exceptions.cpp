// Adapted from doldecomp/melee src/Runtime/__init_cpp_exceptions.c @ 3a2a8c0
// Self-contained: MSL's stdbool.h and stddef.h clash with C++ keywords.

typedef struct __eti_init_info {
    void* eti_start;
    void* eti_end;
    void* code_start;
    unsigned long code_size;
} __eti_init_info;

extern "C" {
int __register_fragment(__eti_init_info*, char* TOC);
void __unregister_fragment(int fragmentID);
void __destroy_global_chain(void);
void __fini_cpp_exceptions(void);
void __init_cpp_exceptions(void);
}

#define SECTION_INIT __declspec(section ".init")
#define SECTION_CTORS __declspec(section ".ctors")
#define SECTION_DTORS __declspec(section ".dtors")

static int fragmentID = -2;

extern "C" SECTION_INIT __eti_init_info _eti_init_info[];

static asm char* GetR2(void)
{ // clang-format off
    mr r3, r2
} // clang-format on

extern "C" void __fini_cpp_exceptions(void)
{
    if (fragmentID != -2) {
        __unregister_fragment(fragmentID);
        fragmentID = -2;
    }
}

extern "C" void __init_cpp_exceptions(void)
{
    if (fragmentID == -2) {
        fragmentID = __register_fragment(_eti_init_info, GetR2());
    }
}

extern "C" {
SECTION_CTORS void* const __init_cpp_exceptions_reference =
    (void*)__init_cpp_exceptions;
SECTION_DTORS void* const __destroy_global_chain_reference =
    (void*)__destroy_global_chain;
SECTION_DTORS void* const __fini_cpp_exceptions_reference =
    (void*)__fini_cpp_exceptions;
}
