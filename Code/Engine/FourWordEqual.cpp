// Compare two four-word keys for equality.
struct Key {
    unsigned words[4];
};

extern "C" bool KeysEqual(const Key* left, const Key* right)
{
    return left->words[0] == right->words[0] && left->words[1] == right->words[1]
        && left->words[2] == right->words[2] && left->words[3] == right->words[3];
}
