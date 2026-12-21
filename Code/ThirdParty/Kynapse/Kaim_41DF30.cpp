extern "C" {
struct WrapObj { void* vtbl; unsigned char pad[0x10]; void* m_14; };
struct WrapPtr { void* vtbl; WrapObj* m_4; };
void* fn_1_41DF30(WrapPtr* self) { return self->m_4->m_14; }
}
