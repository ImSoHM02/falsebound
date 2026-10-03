// MSL libm wrapper around the fdlibm kernel (written for this game's MSL).
#include "fdlibm.h"

double acos(double x)
{
    return __ieee754_acos(x);
}
