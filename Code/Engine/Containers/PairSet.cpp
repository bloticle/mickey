// Append an eight-byte element to a compact set, doubling its storage when it
// is full. The element's two words are still unidentified.
typedef void* (*Constructor)(void*, int);
typedef void (*Destructor)(void*, int);
typedef void (*Deallocator)(void*);

extern "C" {
void* NiNewArray(unsigned bytes, const unsigned& tag);
void NiDeleteArray(void*);
void* ConstructArray(void* memory, Constructor, Destructor, unsigned size, unsigned count);
void DestroyArray(void* data, Destructor, Deallocator, int hasHeader);
void* ConstructPair(void*, int);
}

struct Pair {
    unsigned first;
    unsigned second;
};

inline Pair* NewPairs(unsigned count)
{
    unsigned tag = 0;
    return (Pair*)ConstructArray(NiNewArray(count * sizeof(Pair) + 16, tag), ConstructPair, 0, sizeof(Pair), count);
}

struct PairSet {
    Pair* data;
    unsigned capacity;
    unsigned count;

    void SetCapacity(unsigned wanted)
    {
        if (wanted < count)
            wanted = count;
        if (wanted != capacity) {
            Pair* pairs;
            if (wanted) {
                pairs = NewPairs(wanted);
                for (unsigned i = 0; i < count; ++i)
                    pairs[i] = data[i];
            } else {
                pairs = 0;
            }
            DestroyArray(data, 0, NiDeleteArray, 1);
            data = pairs;
            capacity = wanted;
        }
    }
};

extern "C" unsigned AddPair(PairSet* self, const Pair& pair)
{
    if (self->count == self->capacity)
        self->SetCapacity(self->capacity ? self->capacity * 2 : 1);
    self->data[self->count++] = pair;
    return self->count - 1;
}
