// Destruction of heap arrays that store a pointer and an element count.
// One body per retail template instance; the element types are unknown.
struct Element;

struct ElementList {
    Element* items;
    unsigned count;
};

extern "C" {
void DestroyElements(Element* items, unsigned count);
void FreeItems(Element* items);
void FreeList(ElementList* list);
void DestroyElement(void* element, int release);

#ifdef DESTROY_LIST
ElementList* DestroyList(ElementList* list, int release)
{
    if (list != 0) {
        DestroyElements(list->items, list->count);
        FreeItems(list->items);
        if (release > 0)
            FreeList(list);
    }
    return list;
}
#endif

}
