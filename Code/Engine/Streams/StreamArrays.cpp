// Read or write arrays of four-byte values and length-prefixed names through a binary stream.
struct BinaryStream;
typedef unsigned (*TransferFunction)(BinaryStream* stream, void* data, unsigned bytes,
                                     unsigned* componentSizes, unsigned componentCount);

struct BinaryStream {
    const void* dispatch;
    unsigned position;
    TransferFunction read;
    TransferFunction write;

    void Read(void* data, unsigned bytes, unsigned* sizes, unsigned count)
    {
        position += read(this, data, bytes, sizes, count);
    }
    void Write(void* data, unsigned bytes, unsigned* sizes, unsigned count)
    {
        position += write(this, data, bytes, sizes, count);
    }
};

extern "C" {
#ifdef TRANSFER
void TransferWords(BinaryStream* stream, void* values, unsigned count)
{
    unsigned size = 4;
    stream->TRANSFER(values, count * 4, &size, 1);
}
#endif

#ifdef LOAD_NAME
void ReadLength(BinaryStream* stream, int* length);
const char* fn_8046F6C0(const char* text);
void fn_80009214(const char** name);

inline void AssignName(const char*& name, const char* text)
{
    if (name != text) {
        const char* old = name;
        name = fn_8046F6C0(text);
        fn_80009214(&old);
    }
}

void LoadName(void* unused, BinaryStream* stream, const char** name)
{
    int length;
    char text[0x400];
    ReadLength(stream, &length);
    if (length > 0) {
        unsigned size = 1;
        stream->Read(text, length, &size, 1);
        text[length] = 0;
        AssignName(*name, text);
    } else {
        AssignName(*name, 0);
    }
}
#endif

#ifdef SAVE_HEADER
struct HeaderRecord {
    int field00;
    int field04;
    int field08;
    int field0C;
    int field10;
    short field14;
    short field16;
    short field18;
    short field1A;
    short field1C;
    short field1E;
};

void TransferWord(BinaryStream* stream, int* value);
void TransferFlags(BinaryStream* stream, short* value);
void TransferShort(BinaryStream* stream, short* value);

void TransferHeader(HeaderRecord* record, BinaryStream* stream)
{
    TransferWord(stream, &record->field00);
    TransferWord(stream, &record->field04);
    TransferWord(stream, &record->field08);
    TransferWord(stream, &record->field0C);
    TransferWord(stream, &record->field10);
    TransferFlags(stream, &record->field14);
    TransferShort(stream, &record->field16);
    TransferShort(stream, &record->field18);
    TransferShort(stream, &record->field1A);
    TransferShort(stream, &record->field1C);
    TransferShort(stream, &record->field1E);
}
#endif
}
