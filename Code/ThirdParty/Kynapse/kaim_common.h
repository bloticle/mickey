#ifndef KAIM_COMMON_H
#define KAIM_COMMON_H

/* Shared Kynogon / Kynapse (Kaim::) base types and helpers for REL decomp. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

struct KaimListBase {
    u32 count;
    void** items;
    void PushBack(void* p) {
        items[count++] = p;
    }
};

struct KaimMetaClass {
    const char* name;
    void* (*create)();
    void* next;
};

extern "C" {
    void __register_global_object(void* obj, void* dtor, void* node);
    void fn_1_455DEC(void* meta); /* Kaim::CAction* registration */
    void fn_1_45FEF0(void* meta); /* Kaim::CEntity* registration */
    int  fn_1_190BF4(int code);   /* Kaim assert handler */
}

#endif /* KAIM_COMMON_H */
