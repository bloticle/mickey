#pragma once
#include "Entities/EntityLookup.h"
#include "Components/Dispatch.h"
#include "Name.h"

namespace Dialogue {
template<class T> struct Array {
    T* data;
    unsigned short count, capacity;
    T& operator[](unsigned short index) { return data[index]; }
};
struct Sequence;
struct Conversation;
struct Condition : Unresolved<8,0x10> {
    virtual bool Test(const Handle&) = 0;
};
struct Step : Unresolved<8,0xc> {
    virtual int Type() = 0;
    virtual void Start() = 0;
    virtual bool Skip() = 0;
    virtual int Unknown18() = 0;
    virtual void Unknown1C() = 0;
    virtual void Run(Conversation*, float) = 0;
    virtual bool Load(void*, void*, void*) = 0;
    virtual bool Unload() = 0;
};
struct Branch : Step { Name name; Array<Sequence*> options; };
struct Sequence {
    char unknown00[0xc];
    Name key;
    Array<Step*> steps;
    Condition* condition;
    unsigned short bindings, flags;
};
struct Frame {
    Sequence* sequence;
    int resumeAt;
};
struct Stack {
    Frame* frames;
    unsigned short count, capacity;
};
struct Conversation : Stack {
    Handle actor;
    Handle speaker;
    Sequence* sequence;
    void (*onFinish)(Conversation*, bool);
    int index;
    int jumpTo;
    bool waiting;
    int state;
    bool flag28, flag29, flag2A, fade, flag2C, flag2D, flag2E;
};
struct Entry { Handle actor; Name name; };
struct LookupTable { char unknown[0x20]; };
struct SequenceManager {
    char unknown00[8];
    LookupTable sequences, names, roles;
    Array<Conversation*> playing;
    Array<Entry> queue;
    char unknown78[0x16c];
    unsigned char flags;
};
}
