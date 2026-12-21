extern "C" {
struct GraphDataVirt { virtual void v0(); virtual void v1(); virtual void* GetClass(); };
struct GraphEntry { void* vtbl; char name[0x80]; void* m_84; unsigned char m_88; GraphDataVirt* m_data[0x20]; unsigned int m_10c; };
struct GraphList { unsigned int m_0; GraphEntry** m_items; unsigned int m_count; };
void* fn_1_41F78C(GraphList* self, void* graph, void* cls) {
    for (unsigned int i = 0; i < self->m_count; i++) {
        if (self->m_items[i]->m_84 == graph) {
            for (unsigned int j = 0; j < self->m_items[i]->m_10c; j++) {
                GraphDataVirt* d = *(GraphDataVirt**)((char*)self->m_items[i] + 0x8C + j * 4);
                if (cls == d->GetClass()) {
                    return self->m_items[i]->m_data[j];
                }
            }
        }
    }
    return 0;
}
}
