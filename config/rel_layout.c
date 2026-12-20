// Temporary layout reservation for the stripped exception index.
// The retail entry point follows 601 12-byte records including the terminator.
// The linker supplies the terminator. No exception metadata is recovered here.
typedef struct { unsigned function, length, descriptor; } IndexSlot;
#pragma force_active on
#pragma section R ".reserved" ".reserved"
__declspec(section ".reserved") const IndexSlot missing_exception_index[600] = {0};
