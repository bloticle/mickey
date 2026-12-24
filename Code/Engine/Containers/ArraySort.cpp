// Sort a slice of an array in place: quicksort with a median of three and an
// explicit stack, and insertion sort for slices of nine elements or fewer.
struct Element;
struct Array;

extern "C" {
Element* ElementAt(Array* array, int index);
void SwapElements(Element* first, Element* second);

void SortSlice(Array* array, int first, int last, int (*less)(const Element*, const Element*))
{
    if ((unsigned)(last - first) < 2)
        return;
    int stack[80];
    int* top = stack;
    int start = first;
    int end = last;
    for (;;) {
        int length = end - start;
        int i, j;
        if (length > 9) {
            SwapElements(ElementAt(array, start), ElementAt(array, start + length / 2));
            i = start + 1;
            j = end - 1;
            if (less(ElementAt(array, j), ElementAt(array, i)))
                SwapElements(ElementAt(array, j), ElementAt(array, i));
            if (less(ElementAt(array, start), ElementAt(array, i)))
                SwapElements(ElementAt(array, start), ElementAt(array, i));
            if (less(ElementAt(array, j), ElementAt(array, start)))
                SwapElements(ElementAt(array, j), ElementAt(array, start));
            for (;;) {
                do {
                    i++;
                } while (less(ElementAt(array, i), ElementAt(array, start)));
                do {
                    j--;
                } while (less(ElementAt(array, start), ElementAt(array, j)));
                if (i > j)
                    break;
                SwapElements(ElementAt(array, i), ElementAt(array, j));
            }
            SwapElements(ElementAt(array, start), ElementAt(array, j));
            if (j - start > end - i) {
                top[0] = start;
                top[1] = j;
                start = i;
            } else {
                top[0] = i;
                top[1] = end;
                end = j;
            }
            top += 2;
        } else {
            int next = start + 1;
            int current = start;
            for (; next < end; current = next, next++) {
                while (less(ElementAt(array, current + 1), ElementAt(array, current))) {
                    SwapElements(ElementAt(array, current + 1), ElementAt(array, current));
                    if (current == start)
                        break;
                    current--;
                }
            }
            if (top > stack) {
                top -= 2;
                start = top[0];
                end = top[1];
            } else {
                break;
            }
        }
    }
}
}
