// Return 1 if all `count` 8-byte entries share the same float at +4.

extern "C" {
struct Entry8F {
    unsigned int w0;
    float f4;
};

int AllEntry8FloatsEqual(const Entry8F* arr, unsigned int count)
{
    if (count > 1) {
        float first = arr[0].f4;
        for (unsigned int i = 1; i < count; ++i) {
            if (first != arr[i].f4) {
                return 0;
            }
        }
    }
    return 1;
}
}
