// Deleting destructor calling MemberDtor(self + MEMBER_OFF, -1) and DeleteSelf(self).

extern "C" {
void MemberDtor(void* member, int flags);
void DeleteSelf(void* self);

void* DeleteMemberOffset(char* self, int flags)
{
    if (self != 0) {
        MemberDtor(self + MEMBER_OFF, -1);
        if (flags > 0) {
            DeleteSelf(self);
        }
    }
    return self;
}
}
