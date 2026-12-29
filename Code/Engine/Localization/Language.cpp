struct TextEntry {
    unsigned key;
    const char* text;
    unsigned unknown08;
};
struct TextTable {
    char unknown00[8];
    unsigned seed;
    TextEntry* entries;
    int capacity, mode;
};
struct Localization {
    int language, supported, fallback;
    const char* region;
    TextTable* table;
    void* translator;
    char languageCode[8];
    char regionCode[4];
};

extern "C" {
extern const char* languageNames[];
extern const char* regionNames[];
extern bool showKeys;
void InitLocaleBase(Localization*);
void SetupLocale(Localization*);
int Compare(const char*, const char*);
int FindLanguage(Localization*, const char*);
const char* FindText(TextTable*, unsigned);
int NormalizeKey(int, const char*, char*);
unsigned HashKey(const char*, int, unsigned);

#ifdef RANGE_WiiSwapField
void SwapField(unsigned char* data, int size) {
    switch (size) {
    case 2: {
        unsigned char first = data[0];
        data[0] = data[1];
        data[1] = first;
        break;
    }
    case 4: {
        unsigned char second, first;
        first = data[0];
        second = data[1];
        data[0] = data[3];
        data[3] = first;
        data[1] = data[2];
        data[2] = second;
        break;
    }
    }
}
#endif

#ifdef RANGE_WiiInitLocale
Localization* InitLocale(Localization* self) {
    InitLocaleBase(self);
    self->language = 0;
    self->supported = 0;
    self->fallback = 0;
    self->table = 0;
    self->translator = 0;
    SetupLocale(self);
    return self;
}
#endif

#ifdef RANGE_WiiSetRegion
bool SetRegion(Localization* self, const char* name) {
    for (int i = 0; regionNames[i]; ++i) {
        if (!Compare(name, regionNames[i])) {
            self->region = regionNames[i];
            return true;
        }
    }
    return false;
}
#endif

#ifdef RANGE_WiiChooseLanguage
bool ChooseLanguage(Localization* self, int language) {
    if ((1 << language) & self->supported) self->language = language;
    else self->language = self->fallback;
    return true;
}
#endif

#ifdef RANGE_WiiSetDefaultLanguage
bool SetDefaultLanguage(Localization* self, const char* name) {
    int index = FindLanguage(self, name);
    if (index == 19) return false;
    self->fallback = index;
    return true;
}
#endif

#ifdef RANGE_WiiFindLanguage
int FindLanguage(Localization*, const char* name) {
    for (int i = 0; i < 19; ++i)
        if (!Compare(name, languageNames[i])) return i;
    return 19;
}
#endif

#ifdef RANGE_WiiTranslate
const char* Translate(Localization* self, const char* key, bool fallback) {
    if (key && *key && self->table) {
        char normalized[2048];
        int length = NormalizeKey(self->table->mode, key, normalized);
        unsigned hash = HashKey(normalized, length, self->table->seed);
        const char* text = FindText(self->table, hash);
        if (text) return text;
    }
    if (showKeys || fallback) return key;
    return 0;
}
#endif
}
