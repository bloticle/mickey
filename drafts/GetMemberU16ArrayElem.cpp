// Return the address of an element in a member pointer array indexed by an unsigned 16-bit index.

struct Container {
    void** items;
};

void** GetMemberU16ArrayElem(Container* obj, unsigned short index)
{
    return &obj->items[index];
}
