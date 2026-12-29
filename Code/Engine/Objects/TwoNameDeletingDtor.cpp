// Two-member NiFixedString deleting destructor (REL, 104 B).
struct TwoNameHost {
    char pad0[OFF2];
    const char* second;
};

extern "C" {
void ReleaseName(const char** field);
void FreeMem(void* ptr);

static inline void DestroyName(const char** field) {
    if (field) {
        ReleaseName(field);
    }
}

void* Entry(char* self, int mode) {
    if (self) {
        DestroyName(reinterpret_cast<const char**>(self + OFF1));
        DestroyName(reinterpret_cast<const char**>(self + OFF2));
        if (mode > 0) {
            FreeMem(self);
        }
    }
    return self;
}
}
