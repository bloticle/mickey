// Four-call cleanup/reset helper operating on an object with pointer members at +0x04 and +0x18.
// Matches retail 68-byte DOL functions.

struct ResetObject {
    unsigned int field00;
    void* field04;
    unsigned int pad[4];
    void* field18;
};

extern "C" {
void* Step1(ResetObject* object, int zero);
void Step2(void* ctx, void* field18);
void Step3();
void Step4(void* field04);

void Reset(ResetObject* object)
{
    Step2(Step1(object, 0), object->field18);
    Step3();
    Step4(object->field04);
}
}
