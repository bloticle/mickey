#pragma once

// Retail scalar allocation sets bit 10 in the caller's tag.
extern "C" {
void* NiNewObject(unsigned size, unsigned* flags);
void* NiNewArray(unsigned size, unsigned* flags);
void NiDeleteObject(void* storage, unsigned size);
void NiDeleteArray(void* storage);
}
