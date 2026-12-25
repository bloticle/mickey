// Drain pending items by allocating 0x48-byte nodes from self+0xF4, initializing, and pushing.

extern "C" {
void* AllocNode(void* pool, unsigned int size);
void* InitNode(void* node, void* self, unsigned int val);
void PushNode(void* self, void* node, int flag);
int HasMore(void* self);

struct Queue {
    unsigned char pad00[0x05];
    unsigned char count;
    unsigned char pad06[0xEE];
    unsigned char pool[4];
};

void DrainQueueAndIncByte(Queue* self, const unsigned int* arg)
{
    while (HasMore(self) != 0) {
        void* node = AllocNode(self->pool, 0x48);
        if (node != 0)
            node = InitNode(node, self, *arg);
        PushNode(self, node, 1);
    }
    self->count++;
}
}
