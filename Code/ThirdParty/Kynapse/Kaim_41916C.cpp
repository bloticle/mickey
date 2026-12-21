struct KaimMapEntry {
    virtual void v0();
    virtual void v1();
    virtual void Invoke();
    unsigned int m_key;
    unsigned int pad[3];
};

struct KaimMap {
    unsigned int pad[2];
    KaimMapEntry* m_entries;
    unsigned int m_count;
};

extern "C" void fn_1_41916C(const KaimMap* self, unsigned int key) {
    unsigned char found = 0;
    KaimMapEntry* item = 0;
    unsigned int i = 0;
    while (!found && i < self->m_count) {
        item = &self->m_entries[i];
        found = (item->m_key == key);
        i++;
    }
    if (found) {
        item->Invoke();
    }
}
