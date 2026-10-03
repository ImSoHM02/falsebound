// Float entry points of MSL's libm (provisional file name; written for this
// game, the sqrtf body follows doldecomp/melee src/MSL/math_ppc.h).
#include "fdlibm.h"

// -inline deferred emits functions in reverse source order.
float atan2f(float y, float x)
{
    return (float) atan2((double) y, (double) x);
}

float cosf(float x)
{
    return (float) cos((double) x);
}

float sinf(float x)
{
    return (float) sin((double) x);
}

float tanf(float x)
{
    return (float) tan((double) x);
}

float powf(float x, float y)
{
    return (float) pow((double) x, (double) y);
}

float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double) x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (float) (x * guess);
        return y;
    }
    return x;
}

float fabsf(float x)
{
    return __fabsf(x);
}
