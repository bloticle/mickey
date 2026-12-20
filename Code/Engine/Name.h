#pragma once

struct Name {
    const char* text;
    const char* GetText() const { return text; }
};

extern "C" {
extern const char* emptyName;
const char* Intern(const char*);
void ReleaseName(Name*);
int CompareNames(const char*, const char*);
}
