extern "C" {
extern int fn_80024A50(const char*, const char*);
struct GraphEntry {
    void* vtbl;
    char name[0x80];
    void* m_84;
};
struct GraphList {
    unsigned int m_0;
    GraphEntry** m_items;
    unsigned int m_count;
};
void* fn_1_41F028(GraphList* self, const char* name) {
    for (unsigned int i = 0; i < self->m_count; i++) {
        if (fn_80024A50(name, self->m_items[i]->name) == 0) {
            return self->m_items[i]->m_84;
        }
    }
    return 0;
}
}
