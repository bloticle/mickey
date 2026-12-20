#pragma once
#include "Scripting/ScriptRegistry.h"
#include "Entities/EntityLookup.h"
#include "Name.h"

extern "C" {
struct ScriptArgs { ScriptState* state; };
struct Message {
    char unknown[0x22];
    bool full;
    char padding;
    char text[1024];
};
int Count(ScriptArgs*);
void InitMessage(Message*, char*, unsigned, const char*);
void AppendString(Message*, const char*);
void AppendUnsigned(Message*, unsigned);
void AppendInt(Message*, int);
const char* GetMessage(Message*);
void ScriptError(ScriptArgs*, const char*);
void ReleaseMessage(Message*, int);
void PopHandle(ScriptArgs*, Handle&);
void PopBool(ScriptArgs*, bool&);
void PopFloat(ScriptArgs*, float&);
void ReleaseArgs(ScriptArgs*, int);
void PopInt(ScriptArgs*, int&);
void PopEntityPointer(ScriptArgs*, EntityView*&);
void PopName(ScriptArgs*, Name&);
void PushBool(ScriptArgs*, bool);
void PushInt(ScriptArgs*, int);
void PushHandle(ScriptArgs*, const Handle&);

inline Message& AddName(Message& message, const char* name) {
    if (message.full)
        return message;
    AppendString(&message, name);
    return message;
}

inline Message& AddNumber(Message& message, const int& value) {
    if (message.full)
        return message;
    AppendInt(&message, value);
    return message;
}

inline Message& AddUnsigned(Message& message, unsigned value) {
    if (message.full) return message;
    AppendUnsigned(&message, value);
    return message;
}

inline void CheckMinimum(ScriptArgs& args, unsigned minimum, const char* name,
                         const int& expected, const char* format) {
    unsigned supplied = Count(&args);
    if (supplied < minimum) {
        Message message;
        InitMessage(&message, message.text, sizeof(message.text), format);
        Message& named = AddName(message, name);
        Message& actual = AddUnsigned(named, supplied);
        Message& complete = AddNumber(actual, expected);
        ScriptError(&args, GetMessage(&complete));
        ReleaseMessage(&message, 0);
    }
}

inline void CheckCount(ScriptArgs& args, int count, const char* name, const int& expected,
                       const char* format = "Wrong number of arguments passed to %s - got %d, expected %d") {
    if (Count(&args) != count) {
        Message message;
        const char* diagnosticFormat = format;
        InitMessage(&message, message.text, sizeof(message.text), diagnosticFormat);
        Message& named = AddName(message, name);
        Message& actual = AddNumber(named, Count(&args));
        Message& complete = AddNumber(actual, expected);
        ScriptError(&args, GetMessage(&complete));
        ReleaseMessage(&message, 0);
    }
}
}
