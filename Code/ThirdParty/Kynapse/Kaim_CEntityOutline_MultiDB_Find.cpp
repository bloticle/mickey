extern "C" {
struct OutlineSlot {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    void* key;
    unsigned char pad[0xC];
};

struct OutlineDB {
    unsigned int pad0;
    unsigned int pad1;
    OutlineSlot* slots;
    unsigned int count;
};

OutlineSlot* fn_1_4190D4(OutlineDB* self, void* key) {
    unsigned char found = 0;
    OutlineSlot* slot = 0;
    unsigned int i = 0;
    while (!found && i < self->count) {
        slot = &self->slots[i];
        found = (slot->key == key || slot->key == 0);
        i++;
    }
    if (found) {
        slot->v1();
    }
    return slot;
}
}
