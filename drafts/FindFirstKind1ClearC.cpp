// Find first entry in self->arrF4[0..countFC) with e->p0->w30 == 1 && e->bC == 0.

extern "C" {
struct MetaObj {
    unsigned char pad00[0x30];
    int kind30;
};

struct ItemObj {
    MetaObj* meta;
    unsigned char pad04[8];
    unsigned char flagC;
};

struct ContainerF4 {
    unsigned char pad00[0xF4];
    ItemObj** items;
    unsigned int padF8;
    unsigned int count;
};

ItemObj* FindFirstKind1ClearC(ContainerF4* self)
{
    for (unsigned int i = 0; i < self->count; ++i) {
        ItemObj* item = self->items[i];
        if (item->meta->kind30 == 1 && item->flagC == 0) {
            return item;
        }
    }
    return 0;
}
}
