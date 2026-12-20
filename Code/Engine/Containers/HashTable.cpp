// Chained hash tables with 16-bit bucket counts. The recovered specializations
// vary in payload size and ownership of keys and values. The link follows
// the entire payload, including any storage beyond the first two words.
typedef unsigned short Index;
typedef unsigned Word;
struct Node {
    Word key;
#if !defined(NODE_LINK_OFFSET) || NODE_LINK_OFFSET >= 8
    Word value;
#endif
#if defined(NODE_LINK_OFFSET) && NODE_LINK_OFFSET > 8
    char extra[NODE_LINK_OFFSET - 8];
#endif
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

    void Release() {
        if (data) {
            count = 0;
            FreeBuckets(Allocator(), data);
            data = 0;
        }
        capacity = 0;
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

// Replacing an entry recycles its node. Clearing the table also frees
// the backing storage, either per node or once for the entire pool.
#if defined(HASH_REPLACE) || defined(HASH_CLEAR) || defined(HASH_ERASE)
inline void DestroyPayload(Node* node) {
#if defined(DestroyValue) || defined(DestroyKey)
    if (node) {
#ifdef DestroyValue
        DestroyValue(&node->value, -1);
#endif
#ifdef DestroyKey
        DestroyKey(&node->key, -1);
#endif
    }
#endif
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
            DestroyPayload(node);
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
            DestroyPayload(node);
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

#ifdef HASH_DESTROY
void Clear(Table*);
void ReleaseTable(Table*);

Table* DestroyTable(Table* self, int mode) {
    if (self) {
        self->methods = dispatch;
        Clear(self);
        if (&self->buckets)
            self->buckets.Release();
        if (mode > 0)
            ReleaseTable(self);
    }
    return self;
}
#endif

#ifdef HASH_SIZE
int Size(Table* self) {
    return self->size;
}
#endif

#ifdef HASH_BEGIN
void End(Iterator*, Table*);
void Begin(Iterator* out, Table* self) {
    unsigned bucket;
    Node* node;
    Node** heads;
    if (!self->buckets.count) {
        End(out, self);
        return;
    }
    heads = self->buckets.data;
    bucket = 0;
    node = heads[0];
    while (!node) {
        if (++bucket >= self->buckets.count)
            break;
        node = heads[Index(bucket)];
    }
    out->owner = self;
    out->bucket = bucket;
    out->current = node;
    out->previous = 0;
}
#endif

#ifdef HASH_ADVANCE
void Advance(Iterator* it) {
    it->previous = it->current;
    it->current = it->current->next;
    while (!it->current) {
        it->previous = 0;
        if (++it->bucket >= it->owner->buckets.count)
            return;
        it->current = it->owner->buckets.data[Index(it->bucket)];
    }
}
#endif

#ifdef HASH_REBUILD
struct NodeList : Buckets {
    static int Growth(Index capacity, Index requested) {
        if (capacity > 0x7FFF)
            return 0xFFFF - capacity;
        return requested > Index(capacity * 2) ? requested - capacity : capacity;
    }

    void Reserve(int requested) {
        Index current = capacity;
        if (requested > current) {
            int extra = Growth(current, requested);
            if (extra > 0) {
                Index next = capacity + Index(extra);
                if (data)
                    data = Resize(Allocator(), data, count, next, Tag());
                else
                    data = Allocate(Allocator(), next * sizeof(Node*), Tag());
                capacity = next;
            }
        }
    }

    void ReleaseStorage() {
        FreeBuckets(Allocator(), data);
    }

    void Clear() {
        if (data) {
            count = 0;
            ReleaseStorage();
            data = 0;
        }
        capacity = 0;
    }
};

int Size(Table*);
void Begin(Iterator*, Table*);
void End(Iterator*, Table*);
void Advance(Iterator*);
void Insert(NodeList*, unsigned index, Node* const&);
unsigned Replace(Table*, Node*);

inline bool SamePosition(const Position& a, const Position& b) {
    return (a.owner == b.owner && a.bucket == b.bucket) && a.current == b.current;
}

inline bool SameIterator(const Iterator& a, const Iterator& b) {
    return SamePosition(a, b) && a.previous == b.previous;
}

inline bool AtEnd(const Iterator& it, Table* self) {
    Iterator end;
    End(&end, self);
    return SameIterator(it, end);
}

void Rebuild(Table* self, int level) {
    NodeList nodes;
    nodes.data = 0;
    nodes.count = 0;
    nodes.capacity = 0;
    nodes.Reserve(Size(self));

    // Save node pointers before replacing the bucket array.
    Iterator it = {};
    Iterator first;
    Begin(&first, self);
    it = first;
    while (!AtEnd(it, self)) {
        Insert(&nodes, nodes.count, it.current);
        Advance(&it);
    }

    self->buckets.count = 0;
    self->buckets.SetCount(BucketCount(level));
    for (int i = 0; i < nodes.count; ++i)
        Replace(self, nodes.data[Index(i)]);
    nodes.Clear();
}
#endif

}
