// Adapted from doldecomp/melee libs/dolphin/include/libc/assert.h @ 3a2a8c0
#ifndef _ASSERT_H_
#define _ASSERT_H_

#if __STDC_VERSION__ >= 201112L
// The C11 way
#define static_assert(cond, msg) _Static_assert(cond, #msg)
#else
// The old, hacky way
#define static_assert(cond, msg)                                              \
    typedef char static_assertion_##msg[(cond) ? 1 : -1]
#endif

#endif
