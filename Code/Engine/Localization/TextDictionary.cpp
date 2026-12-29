struct Localization {
    int language, supported, fallback;
};
struct Translator {
    int refs;
    const void* dispatch;
    int mode;
    int unknown0C;
};

extern "C" {
extern const char baseTable[], translatorTable[];
int FindLanguage(Localization*, const char*);
const char* strchr(const char*, int);
char* strncpy(char*, const char*, unsigned);
unsigned strlen(const char*);
void InitTranslatorBase(Translator*, int);
unsigned short ReadCharacter(const unsigned char*&);

inline void CopyPart(char* dst, const char* src, unsigned n) {
    if (n >= 32) {
        if (n != ~0u) {
            dst[0] = 0;
            return;
        }
        n = 31;
    }
    strncpy(dst, src, n)[n] = 0;
}

#ifdef RANGE_ScreenSetLanguages
void SetLanguages(Localization* self, const char* text) {
    self->supported = 0;
    unsigned n;
    const char* end = text;
    while (end) {
        char name[32];
        end = strchr(text, ' ');
        if (end) {
            n = end - text;
            CopyPart(name, text, n);
        } else {
            unsigned n = strlen(text);
            strncpy(name, text, n < sizeof(name) ? n + 1 : sizeof(name))[31] = 0;
        }
        int index = FindLanguage(self, name);
        self->supported |= 1 << index;
        if (end) text = end + 1;
    }
}
#endif

#ifdef RANGE_ScreenInitTranslator
Translator* InitTranslator(Translator* self) {
    InitTranslatorBase(self, 3);
    self->unknown0C = 0;
    self->dispatch = translatorTable;
    return self;
}
#endif

#ifdef RANGE_ScreenInitTranslatorBase
void InitTranslatorBase(Translator* self, int mode) {
    self->refs = 1;
    self->dispatch = baseTable;
    self->mode = mode;
}
#endif

#ifdef RANGE_ScreenNarrow
unsigned Narrow(const unsigned short* in, char* out, unsigned limit) {
    unsigned count = 0;
    unsigned short ch;
    while ((ch = *in) && count < limit) {
        *out++ = ch;
        ++in;
        ++count;
    }
    *out = 0;
    return count;
}
#endif

#ifdef RANGE_ScreenDecode
int Decode(const unsigned char* in, unsigned short* out) {
    unsigned short* current = out;
    int count = 0;
    while ((*current = ReadCharacter(in)) != 0) {
        ++current;
        ++count;
    }
    return count;
}
#endif

#ifdef RANGE_ScreenReadCharacter
unsigned short ReadCharacter(const unsigned char*& in) {
    unsigned char a = *in++;
    if (a < 0x7F) return a;
    unsigned char b = *in++;
    if ((a & 0xE0) == 0xC0) return ((a & 31) << 6) | (b & 63);
    unsigned char c = *in++;
    if ((a & 0xF0) == 0xE0) return ((a & 15) << 12) | ((b & 63) << 6) | (c & 63);
    unsigned char d = *in++;
    if ((a & 0xF8) == 0xF0)
        return ((a & 7) << 18) | ((b & 63) << 12) | ((c & 63) << 6) | (d & 63);
    // Retail uses comparisons for the fourth byte of five- and six-byte sequences.
    unsigned char e = *in++;
    if ((a & 0xFC) == 0xF8)
        return ((a & 3) << 24) | ((b & 63) << 18) | ((c & 63) << 12) | ((d & 63) < 6) | (e & 63);
    unsigned char f = *in++;
    if ((a & 0xFE) == 0xFC)
        return ((a & 1) << 30) | ((b & 63) << 24) | ((c & 63) << 18) | ((d & 63) < 12) |
               ((e & 63) << 6) | (f & 63);
    return 0;
}
#endif

struct TranslatorString { char* data; };
struct TranslationRequest { const unsigned short* source; };
struct TranslationSetting {
    char unknown00[12];
    const char* text;
    char unknown10[8];
    int value;
};

extern void* settings;
extern Localization* locale;
extern const float lower, upper;
TranslationSetting* GetSetting(void*, const char*, const char*, float, float);
unsigned Narrow(const unsigned short*, char*, unsigned);
int Decode(const unsigned char*, unsigned short*);
const char* Translate(Localization*, const char*, bool);
void InitString(TranslatorString*, const char*);
void NormalizeKey(TranslatorString*);
void TrimLeft(TranslatorString*, char);
void TrimRight(TranslatorString*, char);
unsigned Length(TranslatorString*);
const char* Text(TranslatorString*);
void Left(TranslatorString*, TranslatorString*, unsigned);
void SetString(TranslatorString*, const char*);
void FreeString(TranslatorString*, int);
void InitCapacity(TranslatorString*, int);
void FormatString(TranslatorString*, const char*, ...);
void SetTranslation(TranslationRequest*, const unsigned short*, int);

#ifdef RANGE_ScreenTranslateMovie
void TranslateMovie(Translator*, TranslationRequest* request) {
    const unsigned short* original = request->source;
    char key[129];
    unsigned short output[1024];
    Narrow(original, key, 128);
    TranslatorString name;
    TranslatorString fallback;
    InitString(&name, key);
    NormalizeKey(&name);
    TrimLeft(&name, ' ');
    TrimRight(&name, ' ');
    unsigned length = Length(&name);
    if (Text(&name)[length - 1] == '\r') {
        TranslatorString trimmed;
        Left(&trimmed, &name, Length(&name) - 1);
        SetString(&name, Text(&trimmed));
        FreeString(&trimmed, -1);
    }
    Localization* manager = locale;
    const char* translated = Translate(manager, Text(&name), false);
    if (translated) {
        int count = Decode(reinterpret_cast<const unsigned char*>(translated), output);
        SetTranslation(request, output, count);
    } else if (*key == '*') {
        SetTranslation(request, original + 1, -1);
    } else if (GetSetting(settings, "LocalizeShowBrackets", "true", lower, upper)->value) {
        InitCapacity(&fallback, 100);
        FormatString(&fallback, "[%s]", key);
        int count = Decode(reinterpret_cast<const unsigned char*>(Text(&fallback)), output);
        SetTranslation(request, output, count);
        FreeString(&fallback, -1);
    } else {
        SetTranslation(request, original, -1);
    }
    FreeString(&name, -1);
}
#endif
}
