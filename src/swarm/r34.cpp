// Provisional identity; EM1 REL .text 0x391DA4, retail instruction evidence.
struct R34Object { unsigned char unknown[0x4c]; unsigned int value; };
extern "C" void fn_1_391DA4(R34Object* self, const unsigned int* value) {
    self->value = *value;
}
