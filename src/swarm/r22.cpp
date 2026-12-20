// Provisional accessor identities; EM1 retail REL .text 0x331264..0x3312B4.
// Inferred solely from corresponding instructions in auto_00_002D2F9C_text.s.
struct Vector3 { float x, y, z; };
extern "C" {
void* fn_1_331264(char* self) { return self + 4; }
void* fn_1_33126C(char* self) { return self + 4; }
void fn_1_331274(unsigned* self, const unsigned* value) { self[1] = *value; }
void* fn_1_331280(char* self) { return self + 4; }
void fn_1_331288(char* self, const Vector3* value) { *(Vector3*)(self + 4) = *value; }
void* fn_1_3312A4(char* self) { return self + 4; }
void* fn_1_3312AC(char* self) { return self + 4; }
}
