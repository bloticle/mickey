// Reverse byte-array hash: h = (h + (h << 5)) ^ buf[len].

extern "C" unsigned int HashBytesReverse(const unsigned char* buf, unsigned int len, unsigned int hash)
{
    while (len-- != 0) {
        hash = ((hash << 5) + hash) ^ buf[len];
    }
    return hash;
}
