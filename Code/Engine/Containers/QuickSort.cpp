// Recursive quicksort of pointers with a comparison callback that returns a one-byte boolean
// object. The right-hand partition is handled by looping instead of recursing.
struct ByteBool {
    char value;
    operator bool() const { return value != 0; }
};

typedef ByteBool (*Less)(const void* a, const void* b);

extern "C" void SortRange(const void** items, int low, int high, Less less)
{
restart:
    int right = high;
    int left = low;
    const void* pivot = items[(low + high) >> 1];
    do {
        while (less(items[left], pivot))
            left++;
        while (less(pivot, items[right]))
            right--;
        if (right >= left) {
            if (right != left) {
                const void* swap = items[right];
                items[right] = items[left];
                items[left] = swap;
            }
            right--;
            left++;
        }
    } while (left <= right);

    if (low < right)
        SortRange(items, low, right, less);
    if (left < high) {
        low = left;
        goto restart;
    }
}
