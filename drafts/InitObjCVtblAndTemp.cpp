// Install vptr = &Vtbl, copy *arg to temp, call InitC(self + 0xC, &temp), return self.

extern "C" {
extern void* VtblSym;

void InitC(void* subC, const unsigned int* pVal);

char* InitObjCVtblAndTemp(char* self, const unsigned int* arg)
{
    *reinterpret_cast<void**>(self) = &VtblSym;
    unsigned int tmp = *arg;
    InitC(self + 0xC, &tmp);
    return self;
}
}
