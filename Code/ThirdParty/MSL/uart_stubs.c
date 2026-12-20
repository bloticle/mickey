typedef unsigned long size_t;

extern int __console_read(unsigned long handle, void *buffer, size_t *count, void *idle_proc);
extern int __TRK_access_console(unsigned long handle, void *buffer, size_t *count, void *idle_proc);
extern unsigned long OSGetConsoleType(void);
extern int InitializeUART(unsigned long baud);
extern int ReadUARTN(void *bytes, unsigned long length);

static int initialized;

int __read_console(unsigned long handle, void *buffer, size_t *count, void *idle_proc) {
    size_t limit;
    int status;

    if ((OSGetConsoleType() & 0x20000000) == 0) {
        status = 0;
        if (initialized == 0) {
            status = InitializeUART(0xE100);
            if (status == 0)
                initialized = 1;
        }
        if (status != 0)
            return 1;
        limit = *count;
        if (ReadUARTN(buffer, limit) != 0) {
            *count = 0;
            return 1;
        }
    }
    __TRK_access_console(handle, buffer, count, idle_proc);
    return 0;
}

int __delete_file(const char *name) {
    (void)name;
    return 0;
}

int __rename_file(const char *old_name, const char *new_name) {
    (void)old_name;
    (void)new_name;
    return 0;
}

int __temp_file_name(char *name_str, void *filespec) {
    (void)name_str;
    (void)filespec;
    return 0;
}
