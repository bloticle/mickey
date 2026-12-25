// Initialize a two-word header with w0 = 1 and p4 = &GlobalSym.

extern "C" {
extern char GlobalSym;

struct Header8 {
    unsigned int w0;
    void* p4;
};

void InitOneAndGlobalPtr(Header8* self)
{
    self->w0 = 1;
    self->p4 = &GlobalSym;
}
}
