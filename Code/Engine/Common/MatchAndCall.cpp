// Compare key against pair->key and tail-call CallFn(ctx, pair->value) on match.

extern "C" {
struct KeyValPair {
    void* key;
    void* value;
};

int CallFn(void* ctx, void* value);

int MatchAndCall(void* key, void* ctx, const KeyValPair* pair)
{
    if (key != pair->key)
        return 0;
    return CallFn(ctx, pair->value);
}
}
