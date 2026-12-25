// Look up obj via Find(self); if non-null, call ActionA(obj) and ActionB(obj).

extern "C" {
void* FindObj(void* self);
void ActionA(void* obj);
void ActionB(void* obj);

void FindAndCallTwo(void* self)
{
    void* obj = FindObj(self);
    if (obj != 0) {
        ActionA(obj);
        ActionB(obj);
    }
}
}
