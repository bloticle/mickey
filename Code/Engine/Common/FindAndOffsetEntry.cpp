// Look up an index via Find; if non-negative return base + index * STRIDE + 0x10, else 0.

extern "C" {
int Find(void* self, const void* key);

struct Table {
    char* base;
};

char* FindAndOffsetEntry(Table* self, const void* key)
{
    int index = Find(self, key);
    if (index >= 0)
        return self->base + index * STRIDE + 0x10;
    return 0;
}
}
