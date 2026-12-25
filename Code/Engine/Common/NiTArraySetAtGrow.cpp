// Gamebryo-style NiTArray::SetAtGrow with inlined SetSize (u16 counts, pointer elements).

extern "C" {
void* NiAlloc(unsigned int size, int* tag);
void NiFree(void* ptr);
}

struct NiTArrayU16 {
    void* vtbl;
    void** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetSize(unsigned int uiSize);
    unsigned int SetAtGrow(unsigned int uiIndex, void* const& element);
};

inline void NiTArrayU16::SetSize(unsigned int uiSize)
{
    unsigned short usNewSize = (unsigned short)uiSize;
    if (usNewSize == m_usMaxSize)
        return;

    unsigned short i;
    if (usNewSize < m_usSize) {
        for (i = usNewSize; i < m_usSize; i++) {
            if (m_pBase[i]) {
                m_pBase[i] = 0;
                m_usESize--;
            }
        }
        m_usSize = usNewSize;
    }

    m_usMaxSize = usNewSize;
    void** pSaveBase = m_pBase;
    if (usNewSize > 0) {
        int tag = 0;
        m_pBase = (void**)NiAlloc((unsigned int)(m_usMaxSize * 4), &tag);
        for (i = 0; i < m_usSize; i++)
            m_pBase[i] = pSaveBase[i];
        for (i = m_usSize; i < m_usMaxSize; i++)
            m_pBase[i] = 0;
    } else {
        m_pBase = 0;
    }
    NiFree(pSaveBase);
}

extern "C" unsigned int NiTArraySetAtGrow(NiTArrayU16* self, unsigned int uiIndex, void* const& element)
{
    unsigned short usIndex = (unsigned short)uiIndex;
    if (usIndex >= self->m_usMaxSize) {
        self->SetSize(usIndex + self->m_usGrowBy);
    }

    if (usIndex >= self->m_usSize) {
        self->m_usSize = (unsigned short)(usIndex + 1);
        if (element != 0)
            self->m_usESize++;
    } else {
        if (element != 0) {
            if (self->m_pBase[usIndex] == 0)
                self->m_usESize++;
        } else {
            if (self->m_pBase[usIndex] != 0)
                self->m_usESize--;
        }
    }

    self->m_pBase[usIndex] = element;
    return usIndex;
}
