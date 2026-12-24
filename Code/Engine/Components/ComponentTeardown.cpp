// Detach the components of an entity until its list is empty, giving up after
// 256 passes, then clear the list. One instance per component list type.
struct Component {
    int unknown;
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual int IsRemovable();
};

extern "C" {
int GetCount(void* list);
void ClearList(void* list);
Component* GetFirst(void* entity);
void Remove(void* entity, Component* component);
void Shutdown(Component** component);

void RemoveComponents(void* entity, void* list)
{
    if (GetCount(list) == 0) {
        for (int pass = 0; pass < 256; pass++) {
            if (!GetFirst(entity)->IsRemovable())
                break;
            Component* component = GetFirst(entity);
            Shutdown(&component);
            Remove(entity, component);
            if (GetCount(list) > 0)
                break;
        }
    }
    ClearList(list);
}
}
