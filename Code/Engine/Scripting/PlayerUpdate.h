#pragma once
#include "Name.h"

struct MovieValue;
extern "C" void ReleaseValue(void*, MovieValue*, void*);

struct MovieValue {
    enum Type { Boolean = 2, Number = 3, String = 4, Managed = 0x40 };
    void* owner;
    unsigned type;
    union {
        const char* text;
        double number;
        bool flag;
        void* data;
    };

    void Init() { owner = 0; type = 0; }
    void Clear() {
        if (type & Managed) {
            ReleaseValue(owner, this, data);
            owner = 0;
        }
    }
    void Set(const char* value) {
        Clear();
        type = String;
        text = value;
    }
    void Set(bool value) {
        Clear();
        type = Boolean;
        flag = value;
    }
    void Set(double value) {
        Clear();
        type = Number;
        number = value;
    }
};

struct PlayerUpdate {
    MovieValue fields[4];
};

extern "C" {
PlayerUpdate* InitUpdate(PlayerUpdate*);
void SetOperation(PlayerUpdate*, const Name&);
void SetPlayer(PlayerUpdate*, const Name&);
void SetAttribute(PlayerUpdate*, const Name&);
void SetTextValue(PlayerUpdate*, const Name&);
void SetValue(PlayerUpdate*, float);
void SendUpdate(PlayerUpdate*);
void DestroyUpdate(PlayerUpdate*, int);
}
