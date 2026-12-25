// Deleting destructor calling BaseDtor(self, 0) and NiDeleteObject(self, 0x48).

extern "C" {
void BaseDtor(void* self, int flags);
void NiDeleteObject(void* ptr, unsigned int size);

void* DeleteSized72(void* self, int flags)
{
    if (self != 0) {
        BaseDtor(self, 0);
        if (flags > 0) {
            NiDeleteObject(self, 0x48);
        }
    }
    return self;
}
}
