// Call vtable+0x270(self, GetKey(KEY_ID), &out, 0) and return out.

#ifndef KEY_ID
#define KEY_ID 5
#endif

extern "C" {
extern const float GlobalZero;
void* GetKey(int id);

struct Vtbl270 {
    unsigned char pad00[0x270];
    void (*call270)(void* self, void* key, float* out, int zero);
};

struct Obj270 {
    Vtbl270* vtbl;
};

float QueryFloatVtbl270(Obj270* self)
{
    float out = GlobalZero;
    void* key = GetKey(KEY_ID);
    self->vtbl->call270(self, key, &out, 0);
    return out;
}
}
