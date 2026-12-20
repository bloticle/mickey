// Retail EM1 REL .text 0x37b210..0x37b220. Provisional accessor names.
// Evidence: adjacent lfs f1,0x80(r3) and lfs f1,0x7c(r3), each followed by blr.
struct ProvisionalFloatFields31 {
    unsigned char unknown[0x7c];
    float field7c;
    float field80;
};
extern "C" float fn_1_37B210(const ProvisionalFloatFields31* self) { return self->field80; }
extern "C" float fn_1_37B218(const ProvisionalFloatFields31* self) { return self->field7c; }
