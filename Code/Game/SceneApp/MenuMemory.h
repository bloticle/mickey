#pragma once
struct PathString { void* data; };
struct SavedMemory {
    const void* dispatch;
    bool saved;
    char unknown05[3];
    char file[0x8C];
    PathString path;
    void* data;
    unsigned size;
};
