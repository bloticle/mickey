// Fill one [content][key type] slot in each table of animation key callbacks.
// The callback roles follow table order and are not named in retail data.
typedef void (*KeyFunction)();

extern "C" {
extern KeyFunction lbl_80717260[];
extern KeyFunction lbl_807172F0[];
extern KeyFunction lbl_80717380[];
extern KeyFunction lbl_80717410[];
extern KeyFunction lbl_807174A0[];
extern KeyFunction lbl_80717770[];
extern KeyFunction lbl_80717800[];
extern KeyFunction lbl_80717890[];
extern KeyFunction lbl_80717920[];

void Function1();
void Function4();
void Function5();
void Function6();
void Function7();
void Function8();

void RegisterKeyFunctions(int content, int type)
{
    int slot = content * 6 + type;
    lbl_80717260[slot] = 0;
    lbl_807172F0[slot] = Function1;
    lbl_80717380[slot] = 0;
    lbl_80717410[slot] = 0;
    lbl_807174A0[slot] = Function4;
    lbl_80717800[slot] = Function5;
    lbl_80717770[slot] = Function6;
    lbl_80717890[slot] = Function7;
    lbl_80717920[slot] = Function8;
}
}
