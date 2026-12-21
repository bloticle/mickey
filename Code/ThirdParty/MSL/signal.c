typedef void (*__signal_func_ptr)(int);

#define SIG_DFL ((__signal_func_ptr)0)
#define SIG_IGN ((__signal_func_ptr)1)
#define SIGABRT 1
#define __msl_signal_max 7

extern void exit(int status);

static __signal_func_ptr signal_funcs[__msl_signal_max];

int raise(int sig) {
    __signal_func_ptr signal_func;
    int signal_index;

    if (sig < 1 || sig > __msl_signal_max)
        return -1;

    signal_index = sig - 1;
    signal_func = signal_funcs[signal_index];

    if (signal_func != SIG_IGN)
        signal_funcs[signal_index] = SIG_DFL;

    if (signal_func == SIG_IGN || (signal_func == SIG_DFL && sig == SIGABRT))
        return 0;

    if (signal_func == SIG_DFL)
        exit(0);

    (*signal_func)(sig);
    return 0;
}
