// Give a slot its own copy of an indexed record. An empty slot takes a new pool
// entry; a shared entry is duplicated before the index is changed.
struct Record {
    unsigned references;
    char unknown04[12];
    unsigned index;
    unsigned unknown14;
};
struct RecordPool {
    unsigned size;
};
struct Owner {
    char unknown00[36];
    const unsigned char* available;
    char unknown28[300];
    RecordPool pool;
};
struct Slot {
    unsigned unknown00;
    Record* record;
};

extern "C" {
Record* InitRecord(void* record, unsigned index);
Record* ReserveRecord(RecordPool* pool);
void CopyRecord(Record* target, const Record* source);
Record* GetRecord(RecordPool* pool, unsigned index);

struct RecordValue : Record {
    RecordValue(unsigned index) { InitRecord(this, index); }
};

#define PUSH_RECORD(pool, value) \
    (CopyRecord(ReserveRecord(pool), &value), ++(pool)->size, GetRecord(pool, (pool)->size - 1))

void AssignIndex(Owner* owner, Slot* slot, unsigned index)
{
    if (!owner->available[index])
        return;
    Record* record = slot->record;
    if (!record) {
        RecordValue value(index);
        slot->record = PUSH_RECORD(&owner->pool, value);
    } else if (record->index == index || record->references == 0) {
        record->index = index;
    } else {
        RecordValue value(index);
        CopyRecord(PUSH_RECORD(&owner->pool, value), slot->record);
        InitRecord(slot->record, index);
    }
}
}
