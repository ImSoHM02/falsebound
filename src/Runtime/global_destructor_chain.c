// Adapted from doldecomp/melee src/Runtime/global_destructor_chain.c @ 3a2a8c0
#include "global_destructor_chain.h"

#include "platform.h"

typedef void (*Destructor)(void*, int);
typedef struct DestructorChain {
    struct DestructorChain* next;
    Destructor destructor;
    void* object;
} DestructorChain;
DestructorChain* __global_destructor_chain;

void __destroy_global_chain(void)
{
    while (__global_destructor_chain) {
        DestructorChain* cur = __global_destructor_chain;
        __global_destructor_chain = cur->next;
        cur->destructor(cur->object, -1);
    }
}

// Nothing in the DOL references this, the compiler emits calls to it for global C++ objects with destructors. It is still
// in the final link, so it was kept alive some other way (here via the pragma, or alternatively config.yml force_active).
#pragma force_active on
void* __register_global_object(void* object, void* destructor, void* regmem)
{
    ((DestructorChain*) regmem)->next = __global_destructor_chain;
    ((DestructorChain*) regmem)->destructor = (Destructor) destructor;
    ((DestructorChain*) regmem)->object = object;
    __global_destructor_chain = (DestructorChain*) regmem;
    return object;
}
#pragma force_active reset

SECTION_DTORS static void* const __destroy_global_chain_reference =
    __destroy_global_chain;
