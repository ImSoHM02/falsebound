// Adapted from fdlibm 5.3 (Sun Microsystems) fdlibm.h
/*
 * ====================================================
 * Copyright (C) 2004 by Sun Microsystems, Inc. All rights reserved.
 *
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
#ifndef MSL_FDLIBM_H
#define MSL_FDLIBM_H

// Big-endian word access to the halves of a double.
#define __HI(x) *(int*) &x
#define __LO(x) *(1 + (int*) &x)
#define __HIp(x) *(int*) x
#define __LOp(x) *(1 + (int*) x)

extern int signgam;

extern int __float_nan[];
extern int __float_huge[];
#define NAN (*(float*) __float_nan)
#define INFINITY (*(float*) __float_huge)

// fabs is the compiler intrinsic (fabs instruction).
double __fabs(double);
float __fabsf(float);
static inline double fabs(double f)
{
    return __fabs(f);
}

// sqrt is expanded inline with the frsqrte estimate and Newton iterations.
double __frsqrte(double);
static inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0.0) {
        return 0.0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}

double acos(double);
double asin(double);
double atan(double);
double atan2(double, double);
double cos(double);
double sin(double);
double tan(double);
double exp(double);
double frexp(double, int*);
double ldexp(double, int);
double log(double);
double modf(double, double*);
double pow(double, double);
double floor(double);
double fmod(double, double);
double copysign(double, double);
double scalbn(double, int);

double __ieee754_sqrt(double);
double __ieee754_acos(double);
double __ieee754_asin(double);
double __ieee754_atan2(double, double);
double __ieee754_exp(double);
double __ieee754_fmod(double, double);
double __ieee754_log(double);
double __ieee754_pow(double, double);
int __ieee754_rem_pio2(double, double*);

double __kernel_sin(double, double, int);
double __kernel_cos(double, double);
double __kernel_tan(double, double, int);
int __kernel_rem_pio2(double*, double*, int, int, int, const int*);

#endif
