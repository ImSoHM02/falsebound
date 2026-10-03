// MSL signal handling (raise). Written for this game's MSL revision.
#include <stdlib.h>

#define SIG_DFL ((__signal_func_ptr) 0)
#define SIG_IGN ((__signal_func_ptr) 1)

#define SIGABRT 1

#define __NSIG 6

typedef void (*__signal_func_ptr)(int);

static __signal_func_ptr signal_funcs[__NSIG];

int raise(int sig)
{
    __signal_func_ptr signal_func;

    if (sig < 1 || sig > __NSIG) {
        return -1;
    }

    signal_func = signal_funcs[sig - 1];

    if (signal_func != SIG_IGN) {
        signal_funcs[sig - 1] = SIG_DFL;
    }

    if (signal_func == SIG_IGN || (signal_func == SIG_DFL && sig == SIGABRT)) {
        return 0;
    }

    if (signal_func == SIG_DFL) {
        exit(0);
    }

    (*signal_func)(sig);
    return 0;
}
