extern "C" {
void fn_1_45FEF0(void*, const char*, void* (*)(), void*);
void __register_global_object(void*, void*, void*);
void* fn_1_417500(void*, int);
void* fn_1_4183D4(void);
extern char lbl_1_data_40DD0[];
extern unsigned char lbl_1_bss_36100[];
extern unsigned char lbl_1_bss_3610C[];

struct OutlineEntry {
    unsigned char pad[0x10];
    unsigned char flag;
    unsigned char pad2[3];
};

struct OutlineInner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
};

struct OutlineWrap {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    unsigned int pad;
    OutlineEntry* entries;
    unsigned int count;
    int state;
};

struct OutlineHolder {
    unsigned int pad0;
    unsigned int pad1;
    OutlineInner* obj;
};

void fn_1_418CC0(OutlineWrap* self) {
    self->state = (self->state == 0) ? self->v4() : 0;
    unsigned int i = 0;
    do {
        self->entries[i].flag = 1;
        i++;
    } while (i < self->count);
}

OutlineInner* fn_1_418D3C(OutlineHolder* self) {
    self->obj->v1();
    return self->obj;
}

void fn_1_418D7C(OutlineHolder* self) {
    self->obj->v2();
}

void fn_1_418D90(void) {
    fn_1_45FEF0(lbl_1_bss_3610C, lbl_1_data_40DD0, fn_1_4183D4, 0);
    __register_global_object(lbl_1_bss_3610C, (void*)fn_1_417500, lbl_1_bss_36100);
}
}
