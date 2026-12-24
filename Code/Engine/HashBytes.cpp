// Shift-add-xor hash of the four bytes of one word, compiled once per hash table key type.
extern "C" unsigned int HashWord(const signed char* key)
{
    unsigned int hash = 0;
    const signed char* end = key + 4;
    for (; key != end; key++)
        hash ^= *key + 0xEBB961AC + (hash << 5) + (hash >> 2);
    return hash;
}
