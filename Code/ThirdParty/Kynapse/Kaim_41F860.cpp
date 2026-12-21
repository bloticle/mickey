struct KaimListItem {
    unsigned char pad[0x84];
    unsigned int m_id;
};

struct KaimList {
    unsigned int pad0;
    KaimListItem** m_items;
    unsigned int m_count;
};

extern "C" int fn_1_41F860(const KaimList* self, unsigned int id) {
    for (unsigned int i = 0; i < self->m_count; i++) {
        unsigned int x = self->m_items[i]->m_id;
        if (x == id) {
            return 1;
        }
    }
    return 0;
}
