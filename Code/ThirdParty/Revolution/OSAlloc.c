typedef unsigned long u32;
typedef signed long s32;
typedef int OSHeapHandle;

#define NULL 0

#define ALIGNMENT 32
#define MINOBJSIZE 64
#define OSRoundUp32B(x) (((u32)(x) + 31) & ~31)

typedef struct Cell {
    struct Cell* prev; // 0x00
    struct Cell* next; // 0x04
    long size;         // 0x08
} Cell;

typedef struct HeapDesc {
    long size;       // 0x00
    Cell* free;      // 0x04
    Cell* allocated; // 0x08
} HeapDesc;

static HeapDesc* HeapArray;

static Cell* DLInsert(Cell* list, Cell* cell) {
    Cell* prev;
    Cell* next;

    for (next = list, prev = NULL; next; prev = next, next = next->next) {
        if (cell <= next) {
            break;
        }
    }

    cell->next = next;
    cell->prev = prev;
    if (next) {
        next->prev = cell;
        if ((char*)cell + cell->size == (char*)next) {
            cell->size += next->size;
            cell->next = next = next->next;
            if (next) {
                next->prev = cell;
            }
        }
    }

    if (prev) {
        prev->next = cell;
        if ((char*)prev + prev->size == (char*)cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next) {
                next->prev = prev;
            }
        }
        return list;
    } else {
        return cell;
    }
}

static inline Cell* DLAddFront(Cell* list, Cell* cell) {
    cell->next = list;
    cell->prev = NULL;
    if (list) {
        list->prev = cell;
    }
    return cell;
}

static inline Cell* DLExtract(Cell* list, Cell* cell) {
    if (cell->next) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == NULL) {
        return cell->next;
    } else {
        cell->prev->next = cell->next;
        return list;
    }
}

void* OSAllocFromHeap(OSHeapHandle heap, u32 size) {
    HeapDesc* hd;
    Cell* cell;
    Cell* newCell;
    unsigned long leftoverSize;

    hd = &HeapArray[heap];
    size += 0x20;
    size = OSRoundUp32B(size);

    for (cell = hd->free; cell != NULL; cell = cell->next) {
        if ((long)size <= cell->size) {
            break;
        }
    }

    if (cell == NULL) {
        return NULL;
    }

    leftoverSize = (unsigned long)(cell->size - (long)size);
    if (leftoverSize < MINOBJSIZE) {
        hd->free = DLExtract(hd->free, cell);
    } else {
        cell->size = (long)size;
        newCell = (Cell*)((char*)cell + size);
        newCell->size = leftoverSize;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next != NULL) {
            newCell->next->prev = newCell;
        }
        if (newCell->prev != NULL) {
            newCell->prev->next = newCell;
        } else {
            hd->free = newCell;
        }
    }

    hd->allocated = DLAddFront(hd->allocated, cell);

    return (char*)cell + 0x20;
}

void OSFreeToHeap(OSHeapHandle heap, void* ptr) {
    HeapDesc* hd;
    Cell* cell;

    cell = (Cell*)((char*)ptr - 0x20);
    hd = &HeapArray[heap];

    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
}
