// Compare two hash-set iterators: any two exhausted iterators are equal, otherwise
// both must refer to the same slot of the same table.
struct HashTable;

struct HashIterator {
    HashTable* table;
    int index;
};

extern "C" {
bool IsAtEnd(const HashIterator* iterator);

bool IteratorsEqual(const HashIterator* left, const HashIterator* right)
{
    if (IsAtEnd(left) && IsAtEnd(right))
        return true;
    return left->table == right->table && left->index == right->index;
}
}
