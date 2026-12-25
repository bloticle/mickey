// Five-deep null-checked base destructor with conditional delete.

extern "C" {
void BaseDtor(void* self, int flags);
void DeleteSelf(void* self);

void* DeleteDerived5(char* self, int flags)
{
    if (self != 0) {
        if (self != 0) {
            if (self != 0) {
                if (self != 0) {
                    if (self != 0) {
                        BaseDtor(self, 0);
                    }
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
