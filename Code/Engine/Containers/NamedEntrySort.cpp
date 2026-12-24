// Quicksort of name/value pairs ordered by name, with its small-range and
// pivot helpers. Each value type has its own copy; the pair payload is
// provisional and only known to be one word.
extern "C" int strcmp(const char*, const char*) __attribute__((pure));

struct NamedEntry {
    const char* name;
    void* value;
};

struct NameLess {
    bool operator()(const NamedEntry& a, const NamedEntry& b) const { return strcmp(a.name, b.name) < 0; }
};

template <class T>
inline void Swap(T& a, T& b)
{
    T saved = a;
    a = b;
    b = saved;
}

inline void Swap(NamedEntry& a, NamedEntry& b)
{
    Swap(a.name, b.name);
    Swap(a.value, b.value);
}

extern "C" {
extern int pivotSeed;
void SelectionSort(NamedEntry* first, NamedEntry* last, NameLess& less);
void PlacePivot(NamedEntry* a, NamedEntry* b, NamedEntry* pivot, NameLess& less);
void SortRest(NamedEntry* first, NamedEntry* last, NameLess& less);

#if defined(SELECTION_SORT)
void SelectionSort(NamedEntry* first, NamedEntry* last, NameLess& less)
{
    if (first == last)
        return;
    NamedEntry* end = last - 1;
    for (; first != end; ++first) {
        NamedEntry* i;
        NamedEntry* smallest = first;
        if (first != last) {
            for (i = first + 1; i != last; ++i) {
                if (less(*i, *smallest))
                    smallest = i;
            }
        }
        if (smallest != first)
            Swap(*smallest, *first);
    }
}
#elif defined(PLACE_PIVOT)
// Leave the median of three entries in the pivot slot.
void PlacePivot(NamedEntry* a, NamedEntry* b, NamedEntry* pivot, NameLess& less)
{
    bool aFirst = !less(*pivot, *a);
    bool pivotFirst = !less(*b, *pivot);
    if (aFirst && pivotFirst)
        return;
    if (!aFirst && !pivotFirst) {
        Swap(*a, *b);
        return;
    }
    if (less(*b, *a))
        Swap(*a, *b);
    if (aFirst)
        Swap(*b, *pivot);
    else
        Swap(*a, *pivot);
}
#else
void Sort(NamedEntry* first, NamedEntry* last, NameLess& less)
{
    while (true) {
        NamedEntry* i;
        NamedEntry* j;
        int count = last - first;
        if (count <= 1)
            return;
        if (count <= 20) {
            SelectionSort(first, last, less);
            return;
        }
        NamedEntry* a = first + (count / 4 + pivotSeed % 5);
        if (++pivotSeed >= 5)
            pivotSeed = -4;
        int threeQuarters = count * 3 / 4;
        NamedEntry* b = first + (threeQuarters + pivotSeed % 5);
        if (++pivotSeed >= 5)
            pivotSeed = -4;
        NamedEntry* pivot = last - 1;
        PlacePivot(a, b, pivot, less);
        i = first;
        j = pivot;
        while (less(*i, *pivot))
            ++i;
        while (i != --j && !less(*j, *pivot))
            ;
        if (i < j) {
            Swap(*i, *j);
            ++i;
            while (true) {
                while (less(*i, *pivot))
                    ++i;
                while (!less(*--j, *pivot))
                    ;
                if (i >= j)
                    break;
                Swap(*i, *j);
                ++i;
            }
        }
        if (i == first) {
            // Nothing sorts below the pivot, so split off the entries equal to it.
            Swap(*i, *pivot);
            ++i;
            NamedEntry* back = last - 1;
            if (!less(*first, *back)) {
                while (i != last && !less(*first, *i))
                    ++i;
                if (i < back)
                    Swap(*i, *back);
            }
            if (i < back) {
                while (true) {
                    while (!less(*first, *i))
                        ++i;
                    while (less(*first, *--back))
                        ;
                    if (i >= back)
                        break;
                    Swap(*i, *back);
                    ++i;
                }
            }
            first = i;
        } else if (i - first < last - i) {
            SortRest(first, i, less);
            first = i;
        } else {
            SortRest(i, last, less);
            last = i;
        }
    }
}
#endif
}
