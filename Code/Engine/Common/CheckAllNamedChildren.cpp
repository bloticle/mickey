// Visit every child of list whose name differs from SkipName; return false on first rejection.

extern "C" {
extern const char SkipName[];
void* GetChild(void* list, unsigned int index);
const char* GetName(void* child);
int strcmp(const char* a, const char* b);

struct Visitor {
    virtual void Slot0();
    virtual void Slot1();
    virtual unsigned char Visit(void* child);
};

struct ChildList {
    unsigned char pad00[0x20];
    unsigned int count;
};

bool CheckAllNamedChildren(Visitor* self, ChildList* list)
{
    for (unsigned int i = 0; i < list->count; ++i) {
        void* child = GetChild(list, i);
        if (strcmp(GetName(child), SkipName) != 0) {
            if (!self->Visit(child))
                return false;
        }
    }
    return true;
}
}
