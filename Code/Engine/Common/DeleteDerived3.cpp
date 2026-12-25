// Derived destructor with two member subobjects, empty base chain, and conditional delete.

extern "C" {
void MemberCDtor(void* member, int flags);
void Member8Dtor(void* member, int flags);
void BaseDtor(void* self, int flags);
void DeleteSelf(void* self);

void* DeleteDerived(char* self, int flags)
{
    if (self != 0) {
        MemberCDtor(self + 0xC, -1);
        Member8Dtor(self + 0x8, -1);
        if (self != 0) {
            if (self != 0) {
                if (self != 0) {
                    BaseDtor(self, 0);
                }
            }
        }
        if (flags > 0) {
            DeleteSelf(self);
        }
    }
    return self;
}
}
