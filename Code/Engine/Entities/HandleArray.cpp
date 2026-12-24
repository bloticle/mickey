// Walk an array of entity handles and act on those that still resolve.
struct HandleArray {
    void** items;
    unsigned short count;
};

extern "C" {
int IsAlive(void* item);
void Act(void* item);

#ifdef FOR_EACH_ALIVE
void ForEachAlive(HandleArray* array)
{
    int i = 0;
    int count = array->count;
    for (; i < count; i++) {
        if (IsAlive(array->items[(unsigned short)i]))
            Act(array->items[(unsigned short)i]);
    }
}
#endif

#ifdef COUNT_DEAD
int CountDead(HandleArray* array)
{
    int dead = 0;
    int i = 0;
    int count = array->count;
    for (; i < count; i++) {
        if (!IsAlive(array->items[(unsigned short)i]))
            dead++;
    }
    return dead;
}
#endif
}
