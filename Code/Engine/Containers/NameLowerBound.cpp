// Lower bound by name in a sorted array of {name, value} pairs.
struct NamedValue {
    const char* name;
    void* value;
};
extern "C" {
int strcmp(const char* a, const char* b);

NamedValue* LowerBound(NamedValue* first, NamedValue* last, const char* const& name)
{
    int count = last - first;
    while (count > 0) {
        NamedValue* middle;
        int half = count / 2;
        middle = first + half;
        bool less = strcmp(middle->name, name) < 0;
        if (less) {
            first = middle + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
}
