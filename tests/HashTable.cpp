#include <cassert>
#include <cstdlib>
#define HASH_INIT
#define HASH_FIND
#define HASH_END
#define HASH_READ
#define HASH_REPLACE
#define HASH_CLEAR
#include "../Code/Engine/Containers/HashTable.cpp"

static int keys, values, released;
static unsigned hashKey(const Word& key) { return key; }
static int equalKey(const Word& a, const Word& b) { return a == b; }

extern "C" {
extern const char dispatch[] = "test";
unsigned BucketCount(int level) { return level == 1 ? 2 : 5; }
Node** Resize(const Allocator&, Node** data, unsigned, unsigned size, const Tag&) {
    return static_cast<Node**>(std::realloc(data, size * sizeof(Node*)));
}
Node** Allocate(const Allocator&, unsigned bytes, const Tag&) {
    return static_cast<Node**>(std::malloc(bytes));
}
void FreeBuckets(const Allocator&, Node** data) { std::free(data); }
void Free(void* data) { ++released; std::free(data); }
void DestroyKey(Word*, int mode) { assert(mode == -1); ++keys; }
void DestroyValue(Word*, int mode) { assert(mode == -1); ++values; }
}

int main() {
    Table table;
    Iterator it;
    Position pos;
    Init(&table, 0, 0, hashKey, equalKey);
    Find(&it, &table, 7);
    assert(it.owner == &table && !it.current && !it.previous && it.bucket == 0);
    Read(&pos, &table, 7);
    assert(pos.owner == &table && !pos.current && pos.bucket == 0);

    Init(&table, 1, 0, hashKey, equalKey);
    table.pool = static_cast<Node*>(std::calloc(3, sizeof(Node)));
    Node* first = table.pool;
    Node* second = first + 1;
    Node* replacement = first + 2;
    first->key = 1;
    second->key = 3;
    replacement->key = 1;
    replacement->value = 77;
    table.size = 3;
    assert(Replace(&table, first) == 1);
    assert(Replace(&table, second) == 1);
    Find(&it, &table, 1);
    assert(it.previous == second && it.current == first);
    assert(Replace(&table, replacement) == 1);
    assert(table.available == first && table.size == 2 && keys == 1);
    Read(&pos, &table, 1);
    assert(pos.current == replacement && pos.current->value == 77);
    Find(&it, &table, 9);
    assert(!it.current && !it.previous && it.bucket == table.buckets.count);
    Clear(&table);
    assert(keys == 3 && values == 2 && released == 1);
    assert(!table.size && !table.pool && !table.available);
    assert(!table.buckets.data[0] && !table.buckets.data[1]);
    std::free(table.buckets.data);
}
