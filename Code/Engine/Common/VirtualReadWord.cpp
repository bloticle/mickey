// Virtual stream/reader word read into output pointer.
struct Reader {
    virtual void Pad00() = 0;
    virtual void Pad04() = 0;
    virtual void Pad08() = 0;
    virtual unsigned int Read(int tag) = 0; // +0x14
};

extern "C" {
void Entry(unsigned int* out, Reader* reader) {
    *out = reader->Read(READ_ARG);
}
}
