// Gamebryo NiObject::RegisterStreamables pattern (base + single member).
struct Streamable {
    virtual void Pad00() = 0;
    virtual void Pad04() = 0;
    virtual void Pad08() = 0;
    virtual void Pad0C() = 0;
    virtual void Pad10() = 0;
    virtual void Pad14() = 0;
    virtual void RegisterStreamables(void* stream) = 0; // +0x20
};

struct StreamHost {
    char pad[MEMBER_OFF];
    Streamable* member;
};

extern "C" {
bool BaseRegister(StreamHost* self, void* stream);

bool Entry(StreamHost* self, void* stream) {
    if (!BaseRegister(self, stream)) {
        return false;
    }
    if (self->member) {
        self->member->RegisterStreamables(stream);
    }
    return true;
}
}
