// Zero a 3-word header, copy a pair of words from src via Init, and return dst.

extern "C" {
struct Header {
    unsigned int a;
    unsigned int b;
    unsigned int c;
};

struct Pair {
    unsigned int first;
    unsigned int second;
};

void Init(Header* dst, unsigned int first, unsigned int second);

Header* InitZeroRangeFromPair(Header* dst, const Pair* pair)
{
    unsigned int first = pair->first;
    unsigned int second = pair->second;
    dst->a = 0;
    dst->b = 0;
    dst->c = 0;
    Init(dst, first, second);
    return dst;
}
}
