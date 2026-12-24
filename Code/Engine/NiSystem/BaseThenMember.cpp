// Small overrides that run a base operation and then one on a member.
// The classes are unknown; MEMBER_AT is the established member offset.
struct Object {
    char base[MEMBER_AT];
    int member;
};

extern "C" {
void BaseOperation(Object* object, void* argument);
#ifdef MEMBER_FIRST
void MemberOperation(int* member, void* argument);
#else
void MemberOperation(void* argument, int* member);
#endif

void ApplyToBaseAndMember(Object* object, void* argument)
{
    BaseOperation(object, argument);
#ifdef MEMBER_FIRST
    MemberOperation(&object->member, argument);
#else
    MemberOperation(argument, &object->member);
#endif
}
}
