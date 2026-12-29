// MouseTrap typed array Insert(unsigned short index, const Elem& val) pattern (REL, 224 B).
struct AllocTag {};
struct TypedArray;

extern "C" {
void Reserve(TypedArray* arr, int needed);
void ConstructRange(const AllocTag& tag, char* ptr, unsigned int count);
void DestroyRange(const AllocTag& tag, char* ptr, unsigned int count);
void AssignElem(char* dst, const char* src);
}

struct TypedArray {
    char* data;
    unsigned short count;
    unsigned short cap;

    void SetCount(int requested) {
        Reserve(this, requested);
        unsigned short target = (unsigned short)requested;
        if (target >= count) {
            ConstructRange(AllocTag(), data + count * ELEM_SIZE, target - count);
        } else {
            DestroyRange(AllocTag(), data + target * ELEM_SIZE, count - target);
        }
        count = target;
    }
};

extern "C" void Entry(TypedArray* arr, unsigned int position, const char* val) {
    unsigned short idx = position;
    unsigned short last = arr->count;
    arr->SetCount(last + 1);
    for (unsigned short i = last; i > idx; --i) {
        AssignElem(arr->data + i * ELEM_SIZE, arr->data + (i - 1) * ELEM_SIZE);
    }
    AssignElem(arr->data + idx * ELEM_SIZE, val);
}
