struct EventListener;
struct EventFilter;

struct EventNode {
    EventNode* next;
    EventListener* listener;
    EventFilter* filter;
};

struct EventMap {
    unsigned unknown00;
    unsigned bucketCount;
    EventNode** buckets;

    bool Find(EventListener* listener, EventFilter** outFilter) const {
        EventNode* node = buckets[(unsigned)listener % bucketCount];
        while (node) {
            if (listener == node->listener) {
                *outFilter = node->filter;
                return true;
            }
            node = node->next;
        }
        return false;
    }
};

struct FilterNode {
    unsigned unknown00;
    bool muted;
};

struct FilterIter {
    unsigned word0;
    unsigned word1;
    FilterNode* node;
    unsigned word3;

    bool Equal(const FilterIter& other) const {
        return word0 == other.word0 &&
               word1 == other.word1 &&
               node == other.node &&
               word3 == other.word3;
    }
};

struct QueuedEventEntry {
    unsigned short* event;
    unsigned unknown04;
};

struct EventManager {
    unsigned unknown00;
    unsigned maxPriority;
    EventMap* maps[0xB1];
    EventMap** customMaps;
    char mutedTable[0x40];
    QueuedEventEntry* queuedEvents;
    unsigned short queuedCount;
};

extern "C" {
void MutedTable_Find(FilterIter*, char*, EventListener**);
void MutedTable_End(FilterIter*, char*);

#ifdef RANGE_IsListenerFiltered
bool IsListenerFiltered(EventManager* manager, EventListener* listener) {
    FilterIter it, end;
    MutedTable_Find(&it, manager->mutedTable, &listener);
    MutedTable_End(&end, manager->mutedTable);
    bool found = !it.Equal(end);
    if (found) {
        return it.node->muted;
    }
    return false;
}
#endif

#ifdef RANGE_FindListenerFilter
bool FindListenerFilter(EventManager* manager, short type, EventListener* listener, EventFilter** outFilter) {
    if (type & 0x8000) {
        if (manager->customMaps[type & 0x4FFF]->Find(listener, outFilter))
            return true;
    } else {
        if (manager->maps[type]->Find(listener, outFilter))
            return true;
    }
    return false;
}
#endif

#ifdef RANGE_HasQueuedEvent
bool HasQueuedEvent(const EventManager* manager, unsigned int eventType) {
    for (int i = 0; i < manager->queuedCount; ++i) {
        if (*manager->queuedEvents[(unsigned short)i].event == eventType) {
            return true;
        }
    }
    return false;
}
#endif
}
