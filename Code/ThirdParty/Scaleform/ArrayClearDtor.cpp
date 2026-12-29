// Scaleform GArray clear/reset helper (DOL, 64 B).
struct GArrayBase {
    void* data;
    unsigned int size;
    unsigned int capacity;
};

extern "C" {
void GFree(void* ptr);

void Entry(GArrayBase* self) {
    GFree(self->data);
    self->data = 0;
    self->capacity = 0;
    self->size = 0;
}
}
