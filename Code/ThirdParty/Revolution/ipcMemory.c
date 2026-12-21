typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int enable);

#define MAX_HEAPS 8
#define MIN_ALIGN 32
#define BLOCK_FREE  0xBABE0000
#define BLOCK_USED  0xBABE0001
#define BLOCK_PAD   0xBABE0002

typedef struct Block {
    u32 status;
    u32 size;
    struct Block* prev;
    struct Block* next;
} Block;

typedef struct Heap {
    void* base;
    u32 id;
    u32 size;
    Block* free;
} Heap;

static Heap heaps[MAX_HEAPS];

s32 iosCreateHeap(void* ptr, u32 size) {
    s32 i;
    s32 ret = -4;
    int enabled;
    Heap* h;

    enabled = OSDisableInterrupts();
    if ((u32)ptr & 0x1F) {
        goto done;
    }

    for (i = 0; i < MAX_HEAPS; i++) {
        if (heaps[i].base == 0) {
            break;
        }
    }
    ret = i;
    if (ret == MAX_HEAPS) {
        ret = -5;
        goto done;
    }

    h = &heaps[ret];
    h->base = ptr;
    h->size = size;
    h->free = (Block*)ptr;
    *(u32*)ptr = BLOCK_FREE;
    h->free->size = size - sizeof(Block);
    h->free->prev = 0;
    h->free->next = 0;

done:
    OSRestoreInterrupts(enabled);
    return ret;
}

static void* _iosAlloc(s32 hid, u32 size, u32 align) {
    Heap* h;
    Block* cur;
    Block* best;
    u32 pad;
    void* ret = 0;
    int enabled;

    enabled = OSDisableInterrupts();
    if (size == 0 || align == 0 || (align & (align - 1)) != 0) {
        goto done;
    }
    if (align < MIN_ALIGN) {
        align = MIN_ALIGN;
    }
    size = (size + 0x1F) & ~0x1F;
    if ((hid < 0 || hid >= MAX_HEAPS) || (h = &heaps[hid])->base == 0) {
        ret = 0;
        goto done;
    }

    cur = h->free;
    best = 0;

    while (cur != 0) {
        pad = (align - (((u32)cur + sizeof(Block)) & (align - 1))) & (align - 1);
        if (cur->size == size && pad == 0) {
            best = cur;
            break;
        }
        if (cur->size >= size + pad) {
            if (best == 0 || cur->size < best->size) {
                best = cur;
            }
        }
        cur = cur->next;
    }

    if (best == 0) {
        goto done;
    }

    pad = (align - (((u32)best + sizeof(Block)) & (align - 1))) & (align - 1);
    if (best->size > (size + pad) + sizeof(Block)) {
        Block* rem = (Block*)((u8*)best + size + pad + sizeof(Block));
        rem->status = BLOCK_FREE;
        rem->size = best->size - size - pad - sizeof(Block);
        rem->next = best->next;
        if (rem->next != 0) {
            rem->next->prev = rem;
        }
        best->next = rem;
        best->size = size + pad;
    }

    best->status = BLOCK_USED;
    if (best->prev != 0) {
        best->prev->next = best->next;
    } else {
        h->free = best->next;
    }
    if (best->next != 0) {
        best->next->prev = best->prev;
    }
    best->next = 0;
    best->prev = 0;

    ret = (u8*)best + pad + sizeof(Block);
    if (pad != 0) {
        Block* hdr = (Block*)((u8*)ret - sizeof(Block));
        hdr->status = BLOCK_PAD;
        hdr->prev = best;
    }

done:
    OSRestoreInterrupts(enabled);
    return ret;
}

void* iosAllocAligned(s32 hid, u32 size, u32 align) {
    return _iosAlloc(hid, size, align);
}

s32 iosFree(s32 hid, void* ptr) {
    Heap* h;
    Block* block;
    Block* prev;
    s32 ret = -4;
    int enabled;

    enabled = OSDisableInterrupts();
    if (ptr == 0) {
        goto done;
    }
    if ((hid < 0 || hid >= MAX_HEAPS) || (h = &heaps[hid])->base == 0) {
        ret = -4;
        goto done;
    }

    if ((u8*)ptr < (u8*)h->base + sizeof(Block) || (u8*)ptr > (u8*)h->base + h->size) {
        goto done;
    }

    block = (Block*)((u8*)ptr - sizeof(Block));
    if (block->status == BLOCK_PAD) {
        block = block->prev;
    }
    if (block->status != BLOCK_USED) {
        goto done;
    }

    block->status = BLOCK_FREE;
    prev = h->free;
    while (prev != 0) {
        if (prev->next == 0 || prev->next > block) {
            break;
        }
        prev = prev->next;
    }
    if (prev != 0 && block > prev) {
        block->prev = prev;
        block->next = prev->next;
        prev->next = block;
        if (block->next != 0) {
            block->next->prev = block;
        }
    } else {
        block->next = h->free;
        h->free = block;
        block->prev = 0;
        if (block->next != 0) {
            block->next->prev = block;
        }
    }

    if (block != 0) {
        Block* next = block->next;
        if (next == (Block*)((u8*)block + block->size + sizeof(Block))) {
            block->next = next->next;
            if (block->next != 0) {
                block->next->prev = block;
            }
            block->size += next->size + sizeof(Block);
        }
    }
    if (block->prev != 0) {
        Block* b = block->prev;
        Block* next = b->next;
        if (next == (Block*)((u8*)b + b->size + sizeof(Block))) {
            b->next = next->next;
            if (b->next != 0) {
                b->next->prev = b;
            }
            b->size += next->size + sizeof(Block);
        }
    }

    ret = 0;

done:
    OSRestoreInterrupts(enabled);
    return ret;
}
