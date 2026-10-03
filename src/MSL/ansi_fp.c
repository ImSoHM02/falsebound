// Reconstructed from the GYFEA4 binary (Metrowerks MSL C ansi_fp.c, double to decimal conversion)
#include "ansi_fp.h"

extern double frexp(double x, int* exponent);
extern double ldexp(double x, int exponent);
extern double modf(double x, double* iptr);

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

#define __HI(x) (((int*) &x)[0])
#define __LO(x) (((int*) &x)[1])

static int __fpclassifyd(double x)
{
    switch (__HI(x) & 0x7FF00000) {
    case 0x7FF00000:
        if ((__HI(x) & 0x000FFFFF) || (__LO(x) & 0xFFFFFFFF)) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
    case 0:
        if ((__HI(x) & 0x000FFFFF) || (__LO(x) & 0xFFFFFFFF)) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
    }
    return FP_NORMAL;
}

#define isfinite(x) (__fpclassifyd(x) > FP_INFINITE)
#define isnan(x) (__fpclassifyd(x) == FP_NAN)
#define signbit(x) ((unsigned long) __HI(x) >> 31)

static int __count_trailing_zerol(unsigned long x)
{
    int result = 0;
    int bits_not_checked = 32;
    int n = 16;
    int shift = 16;
    unsigned long mask = 0xFFFF;

    while (bits_not_checked != 0) {
        if ((x & mask) == 0) {
            result += shift;
            x >>= shift;
            bits_not_checked -= shift;
        } else if (mask == 1) {
            break;
        }
        if (n > 1) {
            n /= 2;
        }
        if (mask > 1) {
            mask >>= n;
            shift -= n;
        }
    }
    return result;
}

static int __count_trailing_zeros(double x)
{
    if ((unsigned long) __LO(x) != 0) {
        return __count_trailing_zerol(__LO(x));
    }
    return __count_trailing_zerol(__HI(x) | 0x100000) + 32;
}

static void __ull2dec(decimal* result, unsigned long long val)
{
    unsigned char* i;
    unsigned char* j;

    result->sign = 0;
    if (val == 0) {
        result->exp = 0;
        result->sig.length = 1;
        result->sig.text[0] = 0;
        return;
    }
    result->sig.length = 0;
    for (; val != 0; val /= 10) {
        result->sig.text[result->sig.length++] = (unsigned char) (val % 10);
    }
    i = result->sig.text;
    j = result->sig.text + result->sig.length;
    for (; i < --j; i++) {
        unsigned char t = *i;
        *i = *j;
        *j = t;
    }
    result->exp = result->sig.length - 1;
}

static int __must_round(const decimal* d, int digits)
{
    const unsigned char* i = d->sig.text + digits;
    const unsigned char* e;

    if (*i > 5) {
        return 1;
    }
    if (*i < 5) {
        return -1;
    }
    e = d->sig.text + d->sig.length;
    for (i++; i < e; i++) {
        if (*i != 0) {
            return 1;
        }
    }
    if (d->sig.text[digits - 1] & 1) {
        return 1;
    }
    return -1;
}

static void __dorounddecup(decimal* d, int digits)
{
    unsigned char* b = d->sig.text;
    unsigned char* i = b + digits - 1;

    for (;;) {
        if (*i < 9) {
            (*i)++;
            break;
        }
        if (i == b) {
            *i = 1;
            d->exp++;
            break;
        }
        *i = 0;
        i--;
    }
}

static void __rounddec(decimal* d, int digits)
{
    if (digits > 0 && digits < d->sig.length) {
        int c = __must_round(d, digits);
        d->sig.length = digits;
        if (c >= 0) {
            __dorounddecup(d, digits);
        }
    }
}

static void __timesdec(decimal* result, const decimal* x, const decimal* y)
{
    unsigned long accumulator = 0;
    int i;
    unsigned char mantissa[SIGDIGLEN * 2];
    unsigned char* ip;
    unsigned char* ie;

    i = x->sig.length + y->sig.length - 1;
    ip = mantissa + i + 1;
    result->sign = 0;
    ie = ip;
    for (; i > 0; i--) {
        int yi = y->sig.length - 1;
        int xi = i - yi - 1;
        int n;
        const unsigned char* xp;
        const unsigned char* yp;
        if (xi < 0) {
            xi = 0;
            yi = i - 1;
        }
        xp = x->sig.text + xi;
        yp = y->sig.text + yi;
        n = yi + 1;
        if (n > x->sig.length - xi) {
            n = x->sig.length - xi;
        }
        for (; n > 0; --n) {
            accumulator += (*xp) * (*yp);
            ++xp;
            --yp;
        }
        *--ip = accumulator % 10;
        accumulator /= 10;
    }
    result->exp = x->exp + y->exp;
    if (accumulator != 0) {
        *--ip = accumulator;
        result->exp++;
    }
    for (i = 0; i < SIGDIGLEN && ip < ie; i++) {
        result->sig.text[i] = *ip++;
    }
    result->sig.length = i;
    if (ip < ie && *ip >= 5) {
        if (*ip == 5) {
            unsigned char* p = ip + 1;
            for (; p < ie; p++) {
                if (*p != 0) {
                    goto round;
                }
            }
            if (!(ip[-1] & 1)) {
                return;
            }
        }
    round:
        __dorounddecup(result, result->sig.length);
    }
}

static void __str2dec(decimal* d, const char* s, short exp)
{
    int i;

    d->exp = exp;
    d->sign = 0;
    for (i = 0; i < SIGDIGLEN && *s; ) {
        d->sig.text[i++] = *s++ - '0';
    }
    d->sig.length = i;
    if (*s != 0 && *s >= 5) {
        const char* p = s + 1;
        while (*p != 0) {
            if (*p != '0') {
                goto round;
            }
            p++;
        }
        if (!(d->sig.text[i - 1] & 1)) {
            return;
        }
    round:
        __dorounddecup(d, d->sig.length);
    }
}

static void __two_exp(decimal* result, short exp)
{
    switch (exp) {
    case -64:
        __str2dec(result, "542101086242752217003726400434970855712890625", -20);
        break;
    case -53:
        __str2dec(result, "11102230246251565404236316680908203125", -16);
        break;
    case -32:
        __str2dec(result, "23283064365386962890625", -10);
        break;
    case -16:
        __str2dec(result, "152587890625", -5);
        break;
    case -8:
        __str2dec(result, "390625", -3);
        break;
    case -7:
        __str2dec(result, "78125", -3);
        break;
    case -6:
        __str2dec(result, "15625", -2);
        break;
    case -5:
        __str2dec(result, "3125", -2);
        break;
    case -4:
        __str2dec(result, "625", -2);
        break;
    case -3:
        __str2dec(result, "125", -1);
        break;
    case -2:
        __str2dec(result, "25", -1);
        break;
    case -1:
        __str2dec(result, "5", -1);
        break;
    case 0:
        __str2dec(result, "1", 0);
        break;
    case 1:
        __str2dec(result, "2", 0);
        break;
    case 2:
        __str2dec(result, "4", 0);
        break;
    case 3:
        __str2dec(result, "8", 0);
        break;
    case 4:
        __str2dec(result, "16", 1);
        break;
    case 5:
        __str2dec(result, "32", 1);
        break;
    case 6:
        __str2dec(result, "64", 1);
        break;
    case 7:
        __str2dec(result, "128", 2);
        break;
    case 8:
        __str2dec(result, "256", 2);
        break;
    default: {
        decimal r;
        decimal temp;
        decimal two;
        decimal half;
        __two_exp(&r, exp / 2);
        __timesdec(result, &r, &r);
        if (exp & 1) {
            temp = *result;
            if (exp > 0) {
                __str2dec(&two, "2", 0);
                __timesdec(result, &temp, &two);
            } else {
                __str2dec(&half, "5", -1);
                __timesdec(result, &temp, &half);
            }
        }
        break;
    }
    }
}

static void __num2dec_internal(decimal* d, double x)
{
    char sign = signbit(x);

    if (x == 0.0) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = 0;
        return;
    }
    if (!isfinite(x)) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = isnan(x) ? 'N' : 'I';
        return;
    }
    if (sign) {
        x = -x;
    }
    {
        decimal int_d;
        decimal pow2_d;
        double dec_val;
        double int_val;
        int exp2;
        short bin_exp;

        dec_val = frexp(x, &exp2);
        bin_exp = 53 - __count_trailing_zeros(dec_val);
        __two_exp(&pow2_d, exp2 - bin_exp);
        dec_val = ldexp(dec_val, bin_exp);
        modf(dec_val, &int_val);
        __ull2dec(&int_d, (unsigned long long) int_val);
        __timesdec(d, &int_d, &pow2_d);
        d->sign = sign;
    }
}

void __num2dec(const decform* f, double x, decimal* d)
{
    short digits = f->digits;
    int i;

    __num2dec_internal(d, x);
    if (d->sig.text[0] > 9) {
        return;
    }
    if (digits > SIGDIGLEN) {
        digits = SIGDIGLEN;
    }
    __rounddec(d, digits);
    while (d->sig.length < digits) {
        d->sig.text[d->sig.length++] = 0;
    }
    d->exp -= d->sig.length - 1;
    for (i = 0; i < d->sig.length; i++) {
        d->sig.text[i] += '0';
    }
}

// Nothing refers to this. It only has to be compiled before everything else so that the string pool of this unit
// starts with this string, as in the original.
static void __dbl_max_dec(decimal* d)
{
    __str2dec(d, "179769313486231580793729011405303420", 309);
}
