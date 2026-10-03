// MSL libm wrapper around the fdlibm kernel (written for this game's MSL).
#include "fdlibm.h"

double atan2(double x, double y)
{
    return __ieee754_atan2(x, y);
}
