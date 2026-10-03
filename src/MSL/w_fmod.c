// MSL libm wrapper around the fdlibm kernel (written for this game's MSL).
#include "fdlibm.h"

double fmod(double x, double y)
{
    return __ieee754_fmod(x, y);
}
