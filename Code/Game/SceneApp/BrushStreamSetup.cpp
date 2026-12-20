// SEME4Q REL 1 0xAA8CC..0xAA9E8. List and handle layouts are partial.
#pragma use_lmw_stmw on
struct Brush;
struct StreamName { const char* text; };
struct EntityBase { char unknown[8]; };
struct Interface { unsigned int tag; };
struct Entity : EntityBase, Interface {};
struct EntityManager { char unknown[0x8c]; unsigned int field8C; };
struct Handle {
    unsigned int value;
    Handle() : value(0) {}
    Handle(const Handle& h) : value(h.value) {}
};
struct Node { Handle handle; Node* next; Node* prev; };
struct StreamList { Node* head; Node* tail; };
struct Allocator {};
extern "C" {
extern EntityManager* streamHandleManager;
extern const char streamDefaults[];
void* FindStreamTemplate(EntityManager*, const char*);
Entity* CloneStream(Brush*, void*, const void*, int, int);
Handle MakeHandle(EntityManager*, Interface*);
void AppendFirst(StreamList*, const Handle*);
Node* AllocateNode(Allocator*, unsigned int, unsigned int*);

inline void Append(StreamList* list, const Handle& handle) {
    if (!list->head) {
        AppendFirst(list, &handle);
    } else {
        unsigned int hint = 0;
        Allocator allocator = {};
        Node* node = AllocateNode(&allocator, sizeof(Node), &hint);
        if (node) {
            node->handle = handle;
            node->next = 0;
            node->prev = 0;
        }
        list->tail->next = node;
        list->tail->next->prev = list->tail;
        list->tail = list->tail->next;
    }
}

inline Handle GetHandle(EntityManager* manager, Interface* stream) {
    if (!stream) return Handle();
    return MakeHandle(manager, stream);
}

void Brush_SetupStreamList(Brush* brush, const StreamName* name, StreamList* list) {
    void* source = FindStreamTemplate(streamHandleManager, name->text);
    for (int i = 0; i < 8; ++i) {
        Interface* stream = CloneStream(brush, source, streamDefaults, 0,
                                       streamHandleManager->field8C == 0);
        EntityManager* manager = streamHandleManager;
        Append(list, GetHandle(manager, stream));
    }
}
}
