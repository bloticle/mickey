// EM1 retail REL .text 0x3F82C4; provisional identity and record layout.
struct Record47 { int key; unsigned value; };
extern "C" int fn_1_3F82C4(const Record47* records) {
    int count = 0;
    while (records->key != 0) { ++count; ++records; }
    return count;
}
