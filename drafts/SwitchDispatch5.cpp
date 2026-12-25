// Five-way switch dispatcher forwarding to five handlers with the same arguments.
// Matches retail 72-byte Scaleform/engine dispatch stubs.

extern "C" {
void Case0(void* self);
void Case1(void* self);
void Case2(void* self);
void Case3(void* self);
void Case4(void* self);

void Dispatch(void* self, int index)
{
    switch (index) {
        case 0: Case0(self); break;
        case 1: Case1(self); break;
        case 2: Case2(self); break;
        case 3: Case3(self); break;
        case 4: Case4(self); break;
    }
}
}
