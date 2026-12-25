// Return (*valPtr) % self->divisor.

extern "C" {
struct ModuloHolder {
    unsigned int pad00;
    unsigned int divisor;
};

unsigned int DerefModulo(const ModuloHolder* self, const unsigned int* valPtr)
{
    return *valPtr % self->divisor;
}
}
