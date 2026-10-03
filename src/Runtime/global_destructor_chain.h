// Adapted from doldecomp/melee src/Runtime/global_destructor_chain.h @ 3a2a8c0
#ifndef RUNTIME_GLOBAL_DESTRUCTOR_CHAIN_H
#define RUNTIME_GLOBAL_DESTRUCTOR_CHAIN_H

void __destroy_global_chain(void);
void* __register_global_object(void* object, void* destructor, void* regmem);

#endif
