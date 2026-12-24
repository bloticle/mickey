// Create an array of 20-byte records with new[], and read or write the records
// one after another through a stream.
#include "NiSystem/NiMemObject.h"

struct Record {
    char bytes[20];
};
struct Stream;

extern "C" {
void ConstructRecord(void* record);
void DestroyRecord(void* record, int mode);
void* ConstructArray(void* block, void (*construct)(void*), void (*destroy)(void*, int),
                     unsigned size, unsigned count);
void TransferRecord(void* target, void* source);

inline Record* NewRecords(unsigned count)
{
    unsigned flags = 0;
    return static_cast<Record*>(ConstructArray(NiNewArray(count * sizeof(Record) + 16, &flags),
                                               ConstructRecord, DestroyRecord, sizeof(Record), count));
}

#ifdef CREATE
Record* CreateRecords(unsigned count)
{
    return NewRecords(count);
}
#endif

#ifdef SAVE
void SaveRecords(Stream* stream, Record* records, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
        TransferRecord(stream, &records[i]);
}
#endif
}
