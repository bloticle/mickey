// Start-up and shutdown of a block of static interned strings. Each entry holds
// the record used to run its destructor at exit, followed by the string.
#include "Name.h"

struct StaticName {
    void* destructorChain[3];
    Name name;
};

extern "C" {
extern StaticName staticNames[];
const char* fn_8046F6C0(const char* text);
void fn_80009214(Name* name);
void DestroyName(void* name, int release);
void* __register_global_object(void* object, void (*destroy)(void*, int), void* chain);
}

inline void ClearName(Name& name)
{
    if (name.text) {
        Name previous;
        previous.text = name.text;
        name.text = fn_8046F6C0(0);
        fn_80009214(&previous);
    }
}

inline void ConstructName(StaticName& entry)
{
    entry.name.text = emptyName;
    __register_global_object(&entry.name, DestroyName, entry.destructorChain);
}

#define FOR_EACH_NAME(ACTION) \
    ACTION(0) ACTION(1) ACTION(2) ACTION(3) ACTION(4) ACTION(5) ACTION(6) ACTION(7) \
    ACTION(8) ACTION(9) ACTION(10) ACTION(11) ACTION(12) ACTION(13) ACTION(14) ACTION(15) \
    ACTION(16) ACTION(17) ACTION(18) ACTION(19) ACTION(20) ACTION(21) ACTION(22) ACTION(23) \
    ACTION(24) ACTION(25) ACTION(26) ACTION(27) ACTION(28)

#ifdef CLEAR_NAMES
#define CLEAR(index) ClearName(names[index].name);
extern "C" void ClearStaticNames()
{
    StaticName* names = staticNames;
    FOR_EACH_NAME(CLEAR)
}
#endif
