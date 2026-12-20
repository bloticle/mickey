extern int raise(int sig);
extern void exit(int status);
extern int __aborting;

void abort(void) {
    raise(1);
    __aborting = 1;
    exit(1);
}
