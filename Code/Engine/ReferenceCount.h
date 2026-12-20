#pragma once

extern "C" {
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
}

// Only the counter update is protected. Each owner handles its own last reference.
inline void IncrementReference(unsigned& refs) {
    bool enabled = OSDisableInterrupts() != 0;
    ++refs;
    OSRestoreInterrupts(enabled);
}

inline unsigned DecrementReference(unsigned& refs) {
    bool enabled = OSDisableInterrupts() != 0;
    unsigned remaining = --refs;
    OSRestoreInterrupts(enabled);
    return remaining;
}

// Only the first two words are needed when retaining an object.
struct ReferenceTarget {
    const void* dispatch;
    unsigned references;
};
struct ReferenceSlot {
    ReferenceTarget* target;
};
