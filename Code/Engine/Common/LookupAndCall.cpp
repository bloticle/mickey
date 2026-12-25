// Look up an object and sub-object, pass an empty tag struct to each, and invoke CallSub.

extern "C" {
struct Tag {
    unsigned char empty;
};

void* GetObj(void* self, void* arg);
void* FindSub(const Tag& tag, void* obj, int zero);
void CallSub(const Tag& tag, void* sub, void* out);

bool LookupAndCall(void* self, void* arg, void* out)
{
    void* obj = GetObj(self, arg);
    if (obj != 0) {
        Tag t2;
        Tag t1;
        t1.empty = 0;
        void* sub = FindSub(t1, obj, 0);
        if (sub != 0) {
            t2.empty = 0;
            CallSub(t2, sub, out);
            return true;
        }
    }
    return false;
}
}
