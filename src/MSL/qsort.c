// MSL qsort (heap sort). Written for this game's MSL revision.
#include <stdlib.h>

#define SWAP_BYTES(a_, b_, size_)                                                                                      \
    do {                                                                                                               \
        char* pa = (a_) - 1;                                                                                           \
        char* pb = (b_) - 1;                                                                                           \
        size_t n = (size_) + 1;                                                                                        \
        int t;                                                                                                         \
        while (--n) {                                                                                                  \
            t = *++pb;                                                                                                 \
            *pb = *++pa;                                                                                               \
            *pa = t;                                                                                                   \
        }                                                                                                              \
    } while (0)

void qsort(void* base, size_t nmemb, size_t size, _compare_function compare)
{
    size_t l, r, i;
    char *l_ptr, *r_ptr, *tmp, *i_ptr, *j_ptr;

    if (nmemb >= 2) {
        l = (nmemb >> 1) + 1;
        r = nmemb;
        l_ptr = (char*) base + size * (l - 1);
        r_ptr = (char*) base + size * (r - 1);

        for (;;) {
            if (l > 1) {
                l--;
                l_ptr -= size;
            } else {
                SWAP_BYTES(r_ptr, l_ptr, size);
                r--;
                if (r == 1) {
                    break;
                }
                r_ptr -= size;
            }

            i = l;
            i_ptr = (char*) base + size * (i - 1);

            while (i * 2 <= r) {
                tmp = i_ptr;
                i *= 2;
                i_ptr = (char*) base + size * (i - 1);

                if (i < r) {
                    j_ptr = i_ptr + size;
                    if (compare(i_ptr, j_ptr) < 0) {
                        i_ptr = j_ptr;
                        i++;
                    }
                }

                if (compare(tmp, i_ptr) < 0) {
                    SWAP_BYTES(i_ptr, tmp, size);
                } else {
                    break;
                }
            }
        }
    }
}
