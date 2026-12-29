// Gamebryo NiImplementRTTI static initializer patterns.
extern "C" {
extern char rttiObj[];
extern const char rttiBase[];
extern const char namePool[];
void NiRTTI_Ctor(void* rtti, const char* name, const void* base);
#ifdef HELPER_INIT
extern char helperObj[];
void HelperInit(void* obj);
#endif

#ifdef VARIANT_RTTI_ONLY
void Entry() {
    NiRTTI_Ctor(rttiObj, namePool + NAME_OFF, rttiBase);
}
#endif

#ifdef VARIANT_HELPER_AND_RTTI
void Entry() {
    HelperInit(helperObj);
    NiRTTI_Ctor(rttiObj, namePool + NAME_OFF, rttiBase);
}
#endif
}
