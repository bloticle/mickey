// Provisional identity: indexed 32-bit array accessor.
// Retail REL .text 0x2E9710; evidence: load base, scale index by four, add.
extern "C" unsigned int* fn_1_2E9710(unsigned int** array, unsigned int index) {
    return *array + index;
}
