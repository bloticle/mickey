// Deleting destructors of classes whose own destructor bodies are empty.
// DESTRUCTOR_LAYERS counts the inlined empty destructors between the class and
// the first base that does real work. The class names are not known yet.
extern "C" {
void* DestroyBase(void* object, int release);
void FreeObject(void* object);
}

template <int Layers> struct Layer {
    static inline void Destroy(void* object)
    {
        if (object)
            Layer<Layers - 1>::Destroy(object);
    }
};
template <> struct Layer<0> {
    static inline void Destroy(void* object) { DestroyBase(object, 0); }
};

#ifndef DESTRUCTOR_LAYERS
#define DESTRUCTOR_LAYERS 0
#endif

extern "C" void* DestroyDerived(void* object, int release)
{
    if (object) {
        Layer<DESTRUCTOR_LAYERS>::Destroy(object);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
