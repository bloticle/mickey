// Chained hash tables with 16-bit bucket counts. The recovered specializations
// store a four-byte key and four-byte value. Their actual types vary.
typedef unsigned short Index;
typedef unsigned Word;
struct Node {
    Word key;
    Word value;
    Node* next;
};
typedef unsigned (*Hash)(const Word&);
typedef int (*Equal)(const Word&, const Word&);
struct Allocator { Allocator() {} };
struct Tag { unsigned id; Tag() : id(0) {} };
extern "C" {
unsigned BucketCount(int);
Node** Resize(const Allocator&, Node**, unsigned, unsigned, const Tag&);
Node** Allocate(const Allocator&, unsigned, const Tag&);
void FreeBuckets(const Allocator&, Node**);
void Free(void*);
void DestroyKey(Word*, int);
void DestroyValue(Word*, int);
extern const char dispatch[];
}

struct Buckets {
    Node** data;
    Index count;
    Index capacity;

    static void ClearSlots(Node** first, int added) {
        for (int i = 0; i < added; ++i)
            first[i] = 0;
    }

    void SetCount(Index size) {
        if (size > count) {
            if (size > capacity) {
                int extra = size - capacity;
                if (extra > 0) {
                    Index next = capacity + Index(extra);
                    if (data)
                        data = Resize(Allocator(), data, count, next, Tag());
                    else
                        data = Allocate(Allocator(), next * sizeof(Node*), Tag());
                    capacity = next;
                }
            }
            ClearSlots(data + count, size - count);
        }
        count = size;
        Compact();
    }

    void Compact() {
        if (count != capacity && data) {
            if (count)
                data = Resize(Allocator(), data, count, count, Tag());
            else {
                FreeBuckets(Allocator(), data);
                data = 0;
            }
            capacity = count;
        }
    }
};

struct Table {
    const void* methods;
    Hash hash;
    Equal equal;
    Node* available;
    Buckets buckets;
    Node* pool;
    unsigned size;
};
struct Position {
    Table* owner;
    unsigned bucket;
    Node* current;
};
struct Iterator : Position {
    Node* previous;
};
extern "C" {
#ifdef HASH_INIT
Table* Init(Table* self, int level, unsigned, Hash hash, Equal equal) {
    self->hash = hash;
    self->methods = dispatch;
    self->equal = equal;
    self->available = 0;
    self->buckets.data = 0;
    self->buckets.count = 0;
    self->buckets.capacity = 0;
    self->pool = 0;
    self->size = 0;
    if (level > 0) {
        self->buckets.SetCount(BucketCount(level));
    }
    return self;
}
#endif

#ifdef HASH_END
void End(Iterator* out, Table* self) {
    out->bucket = 0;
    out->current = 0;
    out->previous = 0;
    out->owner = self;
    out->bucket = self->buckets.count;
    out->previous = 0;
    out->current = 0;
}
#endif

#ifdef HASH_FIND
void End(Iterator*, Table*);
void Find(Iterator* out, Table* self, const Word& key) {
    if (!self->buckets.count) {
        End(out, self);
        return;
    }
    unsigned bucket = self->hash(key) % self->buckets.count;
    Node* previous = 0;
    Node* node = self->buckets.data[Index(bucket)];
    while (node) {
        if (self->equal(node->key, key)) {
            out->owner = self;
            out->bucket = bucket;
            out->current = node;
            out->previous = previous;
            return;
        }
        previous = node;
        node = node->next;
    }
    End(out, self);
}
#endif

#ifdef HASH_READ
void Read(Position* out, Table* self, const Word& key) {
    Index count = self->buckets.count;
    if (!count) {
        out->owner = self;
        out->bucket = count;
        out->current = 0;
        return;
    }
    {
        unsigned bucket = self->hash(key) % self->buckets.count;
        Node* node = self->buckets.data[Index(bucket)];
        while (node) {
            if (self->equal(node->key, key)) {
                out->owner = self;
                out->bucket = bucket;
                out->current = node;
                return;
            }
            node = node->next;
        }
    }
    unsigned end = self->buckets.count;
    out->owner = self;
    out->bucket = end;
    out->current = 0;
}
#endif

#ifdef HASH_REPLACE
unsigned Replace(Table* self, Node* incoming) {
    unsigned bucket = self->hash(incoming->key) % self->buckets.count;
    Node* node;
    Node* previous = 0;
    node = self->buckets.data[Index(bucket)];
    while (node) {
        if (self->equal(incoming->key, node->key)) {
            if (previous)
                previous->next = incoming;
            else
                self->buckets.data[Index(bucket)] = incoming;
            incoming->next = node->next;
            node->next = self->available;
            self->available = node;
            if (node)
                DestroyKey(&node->key, -1);
            --self->size;
            return bucket;
        }
        previous = node;
        node = node->next;
    }
    incoming->next = self->buckets.data[Index(bucket)];
    self->buckets.data[Index(bucket)] = incoming;
    return bucket;
}
#endif

#if defined(HASH_CLEAR) || defined(HASH_ERASE)
void Clear(Table* self) {
    for (int i = 0; i < self->buckets.count; ++i) {
        Node* node = self->buckets.data[Index(i)];
        while (node) {
            Node* next = node->next;
            if (node) {
#ifdef HASH_CLEAR
                DestroyValue(&node->value, -1);
#endif
                DestroyKey(&node->key, -1);
            }
            if (!self->pool)
                Free(node);
            node = next;
        }
        self->buckets.data[Index(i)] = 0;
    }
    while (self->available) {
        Node* next = self->available->next;
        if (!self->pool)
            Free(self->available);
        self->available = next;
    }
    if (self->pool) {
        Free(self->pool);
        self->pool = 0;
    }
    self->size = 0;
}
#endif
}
