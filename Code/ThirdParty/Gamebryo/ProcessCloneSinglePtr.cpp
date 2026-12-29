// Gamebryo NiObject::ProcessClone single-pointer-member remapping (220 B).
struct MapItem {
    MapItem* next;
    void* key;
    void* value;
};

struct CloneMap {
    void* vptr;
    unsigned int hashSize;
    MapItem** buckets;

    inline bool GetAt(void* key, void*& out) const {
        unsigned int idx = reinterpret_cast<unsigned int>(key) % hashSize;
        for (MapItem* item = buckets[idx]; item != 0; item = item->next) {
            if (key == item->key) {
                out = item->value;
                return true;
            }
        }
        return false;
    }
};

struct CloningProcess {
    CloneMap* cloneMap;
};

struct CloneHost {
    char pad[MEMBER_OFF];
    void* member;
};

extern "C" {
void BaseProcessClone(CloneHost* self, CloningProcess* proc);

void Entry(CloneHost* self, CloningProcess* proc) {
    BaseProcessClone(self, proc);
    void* obj = 0;
    proc->cloneMap->GetAt(self, obj);
    CloneHost* clone = static_cast<CloneHost*>(obj);
    if (proc->cloneMap->GetAt(self->member, obj)) {
        clone->member = obj;
    } else {
        clone->member = self->member;
    }
}
}
