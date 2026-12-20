typedef void (*Destructor)(void*, int);
typedef struct Registration {
    struct Registration* next;
    Destructor destroy;
    void* object;
} Registration;

extern Registration* __global_destructor_chain;

void* __register_global_object(void* object, Destructor destroy, Registration* entry) {
    entry->next = __global_destructor_chain;
    entry->destroy = destroy;
    entry->object = object;
    __global_destructor_chain = entry;
    return object;
}

void __destroy_global_chain(void) {
    Registration* head;
    while ((head = __global_destructor_chain) != 0) {
        __global_destructor_chain = head->next;
        head->destroy(head->object, -1);
    }
}
__declspec(section ".dtors") void (*__destroy_global_chain_reference)(void) = __destroy_global_chain;
