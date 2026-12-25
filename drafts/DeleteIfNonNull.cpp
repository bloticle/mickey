// Invoke the deleting virtual destructor (slot +0x8 with flag 1) if the pointer is non-null.

struct Deletable {
    virtual ~Deletable();
};

void DeleteIfNonNull(Deletable* object)
{
    delete object;
}
