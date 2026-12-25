// Swap-remove element referenced by iter->cur from a u16-sized pointer array, returning 1.

extern "C" {
struct PtrArrU16 {
    void** data;
    unsigned short count;
};

struct ArrIter {
    void** cur;
    PtrArrU16* arr;
};

int SwapRemoveIterU16(ArrIter* iter)
{
    PtrArrU16* arr = iter->arr;
    unsigned short idx = static_cast<unsigned short>(iter->cur - arr->data);
    arr->count--;
    unsigned short newCount = arr->count;
    if (idx != newCount) {
        arr->data[idx] = arr->data[newCount];
    }
    return 1;
}
}
