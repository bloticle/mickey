// Destroy all 32-byte entries in an indexed table, free its buffer, and destroy two fields.

extern "C" {
struct TableIter {
    char** table;
    unsigned int index;

    TableIter() : table(0), index(0) {}
    TableIter(char** t, unsigned int i) : table(t), index(i) {}
};

TableIter Begin(void* table);
void Advance(TableIter* it);
int AtEnd(const TableIter* it, const TableIter* end);
void ElemDtor(void* elem);
void FreeBuf(void* buf);

struct Container {
    unsigned char pad00[0x10];
    unsigned int table;
    void* buffer;
    unsigned char pad18[0x10];
    unsigned char field28[0x10];
    unsigned char field38[0x10];
};

#pragma always_inline on
static inline bool NotEqual(const TableIter& a, TableIter b)
{
    return !AtEnd(&a, &b);
}

static inline TableIter MakeEnd()
{
    return TableIter();
}

static inline void DestroyRange(TableIter it, TableIter /*end*/)
{
    while (NotEqual(it, MakeEnd())) {
        ElemDtor(*it.table + (it.index << 5) + 0x18);
        Advance(&it);
    }
}
#pragma always_inline reset

void DestroyIndexedContainer(Container* self)
{
    TableIter first = Begin(&self->table);
    DestroyRange(first, MakeEnd());
    if (self->buffer != 0)
        FreeBuf(self->buffer);
    ElemDtor(&self->field28);
    ElemDtor(&self->field38);
}
}
