// Prepare obj with arg, query an integer value from obj, and forward to Finish.

extern "C" {
void Prep(void* obj, void* arg);
int GetVal(void* obj);
void Finish(void* self, void* obj, int val);

void ForwardAfterPrep(void* self, void* obj, void* arg)
{
    Prep(obj, arg);
    int val = GetVal(obj);
    Finish(self, obj, val);
}
}
