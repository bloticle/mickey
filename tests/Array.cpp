#include <cassert>
#include <cstdlib>
#include <vector>

#define ARRAY_INSERT
#include "../Code/Engine/Containers/Array.cpp"

static unsigned capacity;
static unsigned allocations;
static unsigned resizes;

extern "C" Word* Allocate(const Allocator&, unsigned bytes, const Tag& tag) {
    assert(tag.id == 0 && bytes == sizeof(Word));
    ++allocations;
    capacity = bytes / sizeof(Word);
    return static_cast<Word*>(std::malloc(bytes));
}

extern "C" Word* Resize(const Allocator&, Word* data, unsigned count,
                        unsigned next, const Tag& tag) {
    assert(tag.id == 0 && count == capacity);
    assert(next == capacity * 2);
    ++resizes;
    capacity = next;
    return static_cast<Word*>(std::realloc(data, next * sizeof(Word)));
}

int main() {
    Array array = {};
    std::vector<Word> expected;
    for (Word value = 1; value <= 257; ++value) {
        unsigned position = value % 3 == 0 ? 0 :
                            value % 3 == 1 ? array.count : array.count / 2;
        Insert(&array, position, value);
        expected.insert(expected.begin() + position, value);
        assert(array.count == expected.size());
        assert(array.capacity == capacity);
        for (unsigned i = 0; i < array.count; ++i)
            assert(array.data[i] == expected[i]);
    }
    assert(allocations == 1 && resizes == 9);
    assert(Array::Growth(4, 13) == 9);
    assert(Array::Growth(0x7FFF, 0x8000) == 0x7FFF);
    assert(Array::Growth(0x8000, 0x8001) == 0x7FFF);
    assert(Array::Growth(0xFFFE, 0xFFFF) == 1);
    std::free(array.data);
}
