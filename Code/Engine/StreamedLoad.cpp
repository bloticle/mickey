// Ask the global provider for a source, build an object from it, and hand both to
// the owner's virtual receiver. The provider's class is not identified yet.
struct Source;
struct Provider {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual Source* Open();
};
struct Receiver {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Receive(void* object, Source* source);
};

extern "C" {
extern Provider* provider;
void* FindObject(Source* source);
void* ConvertObject(void* object);

void LoadFromProvider(Receiver* receiver)
{
    Source* source = provider->Open();
    receiver->Receive(ConvertObject(FindObject(source)), source);
}
}
