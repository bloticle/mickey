#include "Components/ComponentProperties.h"

struct ValueReader;
struct AllocationTag { unsigned id; };
extern "C" {
extern const float zero;
void* AllocateValue(unsigned,unsigned,const AllocationTag&);
int ReadFloat(ValueReader*,float*,unsigned);
int ReadBool(ValueReader*,bool*,unsigned);
int ReadInt(ValueReader*,int*,unsigned);
int ReadUnsigned(ValueReader*,unsigned*,unsigned);
int ReadShort(ValueReader*,short*,unsigned);
int ReadUShort(ValueReader*,unsigned short*,unsigned);
}

template<class T>
inline T* NewScalar(T** out,T initial) {
    AllocationTag tag;
    tag.id = 17;
    T* value = static_cast<T*>(AllocateValue(4,4,tag));
    if (value)
        *value = initial;
    *out = value;
    return value;
}

#ifdef RANGE_LoadFloat
extern "C" int LoadFloat(float** out,ValueReader* reader,int index) {
    return ReadFloat(reader,NewScalar(out,zero),index * 4);
}
#endif

#ifdef RANGE_LoadBool
extern "C" int LoadBool(bool** out,ValueReader* reader,int index) {
    return ReadBool(reader,NewScalar(out,false),index * 4);
}
#endif

#ifdef RANGE_LoadInt
extern "C" int LoadInt(int** out,ValueReader* reader,int index) {
    return ReadInt(reader,NewScalar(out,0),index * 4);
}
#endif

#ifdef RANGE_LoadUnsigned
extern "C" int LoadUnsigned(unsigned** out,ValueReader* reader,int index) {
    return ReadUnsigned(reader,NewScalar(out,0U),index * 4);
}
#endif

#ifdef RANGE_LoadShort
extern "C" int LoadShort(short** out,ValueReader* reader,int index) {
    return ReadShort(reader,NewScalar(out,short(0)),index * 4);
}
#endif

#ifdef RANGE_LoadUShort
extern "C" int LoadUShort(unsigned short** out,ValueReader* reader,int index) {
    return ReadUShort(reader,NewScalar(out,(unsigned short)0),index * 4);
}
#endif
