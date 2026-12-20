typedef struct {
    unsigned long handle;
    struct {
        unsigned int open_mode : 2;
        unsigned int io_mode : 3;
        unsigned int buffer_mode : 2;
        unsigned int file_kind : 3;
        unsigned int file_orientation : 2;
        unsigned int binary_io : 1;
    } mode;
} FILE;

int __fwide(FILE *stream, int mode);

int fwide(FILE *stream, int mode) {
    return __fwide(stream, mode);
}

int __fwide(FILE *stream, int mode) {
    int orientation;

    if (!stream || stream->mode.file_kind == 0)
        return 0;

    orientation = stream->mode.file_orientation;
    switch (orientation) {
    case 0:
        if (mode > 0)
            stream->mode.file_orientation = 2;
        else if (mode < 0)
            stream->mode.file_orientation = 1;
        break;
    case 2:
        mode = 1;
        break;
    case 1:
        mode = -1;
        break;
    }
    return mode;
}
