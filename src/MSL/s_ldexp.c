// Adapted from fdlibm 5.3 (Sun Microsystems) s_scalbn.c and s_ldexp.c
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunSoft, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

/*
 * ldexp(x, n) = x * 2**n, with scalbn(x, n) expanded inline.
 */

#include "fdlibm.h"

enum {
    FP_NAN = 1,
    FP_INFINITE = 2,
    FP_ZERO = 3,
    FP_NORMAL = 4,
    FP_SUBNORMAL = 5
};

static inline int __fpclassifyd(double x)
{
    switch (__HI(x) & 0x7ff00000) {
    case 0x7ff00000:
        if ((__HI(x) & 0x000fffff) || __LO(x)) {
            return FP_NAN;
        }
        return FP_INFINITE;
    case 0:
        if ((__HI(x) & 0x000fffff) || __LO(x)) {
            return FP_SUBNORMAL;
        }
        return FP_ZERO;
    default:
        return FP_NORMAL;
    }
}

#define isfinite(x) (__fpclassifyd((double) (x)) > FP_INFINITE)

static const double two54 = 1.80143985094819840000e+16, /* 0x43500000, 0x00000000 */
    twom54 = 5.55111512312578270212e-17, /* 0x3C900000, 0x00000000 */
    huge = 1.0e+300, tiny = 1.0e-300;

static inline double scalbn(double x, int n)
{
    int k, hx, lx;
    if (!isfinite(x) || x == 0.0) {
        return x;
    }
    hx = __HI(x);
    lx = __LO(x);
    k = (hx & 0x7ff00000) >> 20; /* extract exponent */
    if (k == 0) {                /* 0 or subnormal x */
        if ((lx | (hx & 0x7fffffff)) == 0) {
            return x; /* +-0 */
        }
        x *= two54;
        hx = __HI(x);
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) {
            return tiny * x; /*underflow*/
        }
    }
    if (k == 0x7ff) {
        return x + x; /* NaN or Inf */
    }
    k = k + n;
    if (k > 0x7fe) {
        return huge * copysign(huge, x); /* overflow  */
    }
    if (k > 0) { /* normal result */
        __HI(x) = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) { /* in case integer overflow in n+k */
            return huge * copysign(huge, x); /*overflow*/
        } else {
            return tiny * copysign(tiny, x); /*underflow*/
        }
    }
    k += 54; /* subnormal result */
    __HI(x) = (hx & 0x800fffff) | (k << 20);
    return x * twom54;
}

double ldexp(double value, int exp)
{
    return scalbn(value, exp);
}
