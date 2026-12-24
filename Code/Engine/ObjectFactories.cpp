// Allocate an engine object and either construct it from the caller's
// arguments or clone another object into it. Object classes are unidentified.
extern "C" {
void* NiNewObject(unsigned bytes, const unsigned& tag);
void* ConstructObject(void* memory);
void* ConstructTimed(void* memory, float time, void* first, void* second);
void CopyMembers(void* source, void* clone, void* context);
extern const char objectTable[];
}

inline void* Allocate(unsigned bytes)
{
    unsigned tag = 0;
    return NiNewObject(bytes, tag);
}

struct PlainObject {
    const void* dispatch;
    unsigned references;
    unsigned word;
    void* first;
    void* second;
};

inline PlainObject* NewPlainObject()
{
    unsigned tag = 0;
    PlainObject* object = (PlainObject*)NiNewObject(sizeof(PlainObject), tag);
    if (object) {
        ConstructObject(object);
        object->dispatch = objectTable;
        object->second = 0;
        object->first = 0;
    }
    return object;
}

extern "C" {
#if defined(CREATE_TIMED)
void* CreateTimed(void*, void*, void* first, void* second, float time)
{
    void* memory = Allocate(0x34);
    if (memory)
        memory = ConstructTimed(memory, time, first, second);
    return memory;
}
#elif defined(CLONE_PLAIN)
void* Clone(void* self, void* context)
{
    PlainObject* clone = NewPlainObject();
    CopyMembers(self, clone, context);
    return clone;
}
#elif defined(CLONE)
void* Clone(void* self, void* context)
{
    void* clone = Allocate(OBJECT_SIZE);
    if (clone)
        clone = ConstructObject(clone);
    CopyMembers(self, clone, context);
    return clone;
}
#endif
}
