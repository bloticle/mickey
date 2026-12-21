from pathlib import Path

shim = Path(__file__).resolve().parent.parent / "build/gb_shim"
shim.mkdir(parents=True, exist_ok=True)
stubs = {
    "cassert": "#pragma once\n#define assert(x) ((void)0)\n",
    "cfloat": "#pragma once\n#define FLT_MAX 3.402823466e+38F\n#define FLT_MIN 1.175494351e-38F\n#define FLT_EPSILON 1.192092896e-07F\n#define DBL_MAX 1.7976931348623158e+308\n",
    "climits": "#pragma once\n#define INT_MAX 2147483647\n#define INT_MIN (-2147483647-1)\n#define UINT_MAX 0xFFFFFFFFU\n#define SHRT_MAX 32767\n#define SHRT_MIN (-32768)\n#define USHRT_MAX 0xFFFF\n#define CHAR_BIT 8\n#define LONG_MAX 2147483647L\n#define ULONG_MAX 0xFFFFFFFFUL\n",
    "cmath": '#pragma once\nextern "C" { double fabs(double); double sqrt(double); double sin(double); double cos(double); double tan(double); double asin(double); double acos(double); double atan(double); double atan2(double,double); double pow(double,double); double exp(double); double log(double); double floor(double); double ceil(double); double fmod(double,double); float fabsf(float); float sqrtf(float); float sinf(float); float cosf(float); float tanf(float); float asinf(float); float acosf(float); float atanf(float); float atan2f(float,float); float powf(float,float); float expf(float); float logf(float); float floorf(float); float ceilf(float); float fmodf(float,float); }\n',
    "cstdarg": "#pragma once\ntypedef struct { char gpr, fpr, reserved[2]; char* input_arg_area; char* reg_save_area; } va_list[1];\n#define va_start(ap,p) ((void)0)\n#define va_end(ap) ((void)0)\n#define va_arg(ap,t) (*(t*)0)\n",
    "cstddef": "#pragma once\ntypedef unsigned long size_t;\ntypedef long ptrdiff_t;\n#ifndef NULL\n#define NULL 0\n#endif\n#define offsetof(s,m) ((size_t)&(((s*)0)->m))\n",
    "cstdio": '#pragma once\ntypedef unsigned long size_t;\ntypedef struct _FILE FILE;\n#ifndef NULL\n#define NULL 0\n#endif\nextern "C" { int sprintf(char*, const char*, ...); int vsprintf(char*, const char*, void*); int snprintf(char*, size_t, const char*, ...); int vsnprintf(char*, size_t, const char*, void*); int printf(const char*, ...); int sscanf(const char*, const char*, ...); }\n',
    "cstdlib": '#pragma once\ntypedef unsigned long size_t;\n#ifndef NULL\n#define NULL 0\n#endif\n#define RAND_MAX 0x7FFF\nextern "C" { void* malloc(size_t); void free(void*); void* calloc(size_t,size_t); void* realloc(void*,size_t); int abs(int); int atoi(const char*); double atof(const char*); long strtol(const char*, char**, int); unsigned long strtoul(const char*, char**, int); double strtod(const char*, char**); int rand(void); void srand(unsigned int); void qsort(void*,size_t,size_t,int(*)(const void*,const void*)); void abort(void); void exit(int); }\n',
    "cstring": '#pragma once\ntypedef unsigned long size_t;\n#ifndef NULL\n#define NULL 0\n#endif\nextern "C" { void* memcpy(void*,const void*,size_t); void* memmove(void*,const void*,size_t); void* memset(void*,int,size_t); int memcmp(const void*,const void*,size_t); size_t strlen(const char*); int strcmp(const char*,const char*); int strncmp(const char*,const char*,size_t); int stricmp(const char*,const char*); int strnicmp(const char*,const char*,size_t); char* strcpy(char*,const char*); char* strncpy(char*,const char*,size_t); char* strcat(char*,const char*); char* strncat(char*,const char*,size_t); char* strchr(const char*,int); char* strrchr(const char*,int); char* strstr(const char*,const char*); char* strtok(char*,const char*); }\n',
    "ctime": "#pragma once\ntypedef unsigned long time_t;\ntypedef unsigned long clock_t;\n",
    "new": "#pragma once\ntypedef unsigned long size_t;\ninline void* operator new(size_t, void* p) { return p; }\ninline void* operator new[](size_t, void* p) { return p; }\ninline void operator delete(void*, void*) {}\ninline void operator delete[](void*, void*) {}\n",
    "windows.h": "#pragma once\n#define WINAPI\n#define CALLBACK\n#define __stdcall\n#define __cdecl\n#define __forceinline inline\ntypedef void* HANDLE;\ntypedef void* HDC;\ntypedef void* HGLRC;\ntypedef void* HWND;\ntypedef void* HMODULE;\ntypedef void* HINSTANCE;\ntypedef void* HACCEL;\ntypedef void* HMENU;\ntypedef void* HICON;\ntypedef void* HCURSOR;\ntypedef void* HBRUSH;\ntypedef void* HPEN;\ntypedef void* HFONT;\ntypedef void* HBITMAP;\ntypedef void* HRGN;\ntypedef void* HGDIOBJ;\ntypedef struct { int dummy; } CRITICAL_SECTION;\n#define InitializeCriticalSection(p) ((void)0)\n#define DeleteCriticalSection(p) ((void)0)\n#define EnterCriticalSection(p) ((void)0)\n#define LeaveCriticalSection(p) ((void)0)\ntypedef unsigned long DWORD;\ntypedef unsigned short WORD;\ntypedef unsigned char BYTE;\ntypedef unsigned int UINT;\ntypedef int INT;\ntypedef int BOOL;\ntypedef long LONG;\ntypedef long long LONGLONG;\ntypedef unsigned long long ULONGLONG;\ntypedef unsigned int WPARAM;\ntypedef long LPARAM;\ntypedef long LRESULT;\ntypedef unsigned short ATOM;\ntypedef DWORD COLORREF;\ntypedef union { struct { DWORD LowPart; LONG HighPart; }; LONGLONG QuadPart; } LARGE_INTEGER;\ntypedef char* LPSTR;\ntypedef const char* LPCSTR;\ntypedef wchar_t* LPWSTR;\ntypedef const wchar_t* LPCWSTR;\ntypedef char TCHAR;\ntypedef char* LPTSTR;\ntypedef const char* LPCTSTR;\ntypedef struct { LONG x; LONG y; } POINT;\ntypedef struct { LONG left; LONG top; LONG right; LONG bottom; } RECT;\ntypedef struct { LONG cx; LONG cy; } SIZE;\ntypedef void* LPCREATESTRUCT;\n#define TRUE 1\n#define FALSE 0\n#define MAX_PATH 1024\n#define MEMORY_ALLOCATION_ALIGNMENT 16\n#define INFINITE 0xFFFFFFFFU\n#define InterlockedIncrement(p) (++(*(p)))\n#define InterlockedDecrement(p) (--(*(p)))\ninline void Sleep(DWORD) {}\ninline DWORD GetCurrentThreadId() { return 0; }\ninline HANDLE CreateSemaphore(void*, LONG, LONG, LPCSTR) { return (HANDLE)1; }\ninline BOOL ReleaseSemaphore(HANDLE, LONG, LONG*) { return 1; }\ninline DWORD WaitForSingleObject(HANDLE, DWORD) { return 0; }\ninline BOOL CloseHandle(HANDLE) { return 1; }\ninline DWORD TlsAlloc() { return 0; }\ninline BOOL TlsFree(DWORD) { return 1; }\ninline void* TlsGetValue(DWORD) { return 0; }\ninline BOOL TlsSetValue(DWORD, void*) { return 1; }\n",
    "NiWiiShim.h": "#pragma once\n#define _WII 1\n#define _MAX_PATH 1024\n#define NISHIPPING 1\n#define NDEBUG 1\n#define WIN32 1\n#define _WIN32 1\n#define _MSC_VER 1310\n#define __forceinline inline\n#define __declspec(x)\n#define __int8 char\n#define __int16 short\n#define __int32 int\n#define __int64 long long\n#define __cdecl\n#define __stdcall\n#define __debugbreak() ((void)0)\n#define _snprintf snprintf\n#define _vsnprintf vsnprintf\n#define _stricmp stricmp\n#define _strnicmp strnicmp\n#define NICRITICALSECTION_H 1\nclass NiCriticalSection {\npublic:\n    NiCriticalSection() {}\n    ~NiCriticalSection() {}\n    void Lock() {}\n    void Unlock() {}\n    unsigned int GetOwningThreadID() const { return 0; }\n    unsigned int GetCurrentLockCount() const { return 0; }\n};\nclass NiFastCriticalSection {\npublic:\n    NiFastCriticalSection() {}\n    ~NiFastCriticalSection() {}\n    void Lock() {}\n    void Unlock() {}\n};\n",
}
for k, v in stubs.items():
    (shim / k).write_text(v)
print(f"Wrote {len(stubs)} Gamebryo Wii shim headers to {shim}")

# Extra C headers used by Gamebryo 2.6 NiRTLib.h
(shim / "sys").mkdir(exist_ok=True)
extra_stubs = {
    "wchar.h": '#pragma once\ntypedef unsigned long size_t;\nextern "C" { size_t wcslen(const unsigned short*); unsigned short* wcscpy(unsigned short*, const unsigned short*); unsigned short* wcsncpy(unsigned short*, const unsigned short*, size_t); unsigned short* wcscat(unsigned short*, const unsigned short*); unsigned short* wcsncat(unsigned short*, const unsigned short*, size_t); int wcscmp(const unsigned short*, const unsigned short*); int wcsncmp(const unsigned short*, const unsigned short*, size_t); int _wcsicmp(const unsigned short*, const unsigned short*); int _wcsnicmp(const unsigned short*, const unsigned short*, size_t); unsigned short* wcstok(unsigned short*, const unsigned short*); int swprintf(unsigned short*, const unsigned short*, ...); int vswprintf(unsigned short*, size_t, const unsigned short*, void*); int _snwprintf(unsigned short*, size_t, const unsigned short*, ...); int _vsnwprintf(unsigned short*, size_t, const unsigned short*, void*); }\n',
    "stddef.h": "#pragma once\n#include <cstddef>\n",
    "stdarg.h": "#pragma once\n#include <cstdarg>\n",
    "stdio.h": "#pragma once\n#include <cstdio>\n",
    "stdlib.h": "#pragma once\n#include <cstdlib>\n",
    "string.h": "#pragma once\n#include <cstring>\n",
    "math.h": "#pragma once\n#include <cmath>\n",
    "float.h": "#pragma once\n#include <cfloat>\n",
    "limits.h": "#pragma once\n#include <climits>\n",
    "malloc.h": "#pragma once\n#include <cstdlib>\n",
    "alloca.h": "#pragma once\n#define alloca(x) ((void*)0)\n",
    "pool_alloc.h": "#pragma once\n",
    "NiWiiRemoteFile.h": "#pragma once\n",
    "NiCriticalSection.h": "#pragma once\n",
    "io.h": "#pragma once\n",
    "direct.h": "#pragma once\n",
    "crtdbg.h": "#pragma once\n",
    "sys/stat.h": "#pragma once\nstruct stat { unsigned long st_size; };\n",
}
for k, v in extra_stubs.items():
    p = shim / k
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(v)
print(f"Added {len(extra_stubs)} extra C shim headers")

# Portable NiMath.inl (replaces x86 __asm fsincos in Win32 NiMath.inl)
ni_math_inl = Path(r"D:\Emergent\Gamebryo-2.6-Source\sdk\Win32\Include\NiMath.inl")
if ni_math_inl.exists():
    txt = ni_math_inl.read_text()
    txt = txt.replace(
        "    float s, c;\n    __asm fld fRadians\n    __asm fsincos\n    __asm fstp c\n    __asm fstp s\n\n    fSin = s;\n    fCos = c;",
        "    fSin = float(sin(fRadians));\n    fCos = float(cos(fRadians));",
    )
    txt = txt.replace(
        "    float s, c;\r\n    __asm fld fRadians\r\n    __asm fsincos\r\n    __asm fstp c\r\n    __asm fstp s\r\n\r\n    fSin = s;\r\n    fCos = c;",
        "    fSin = float(sin(fRadians));\n    fCos = float(cos(fRadians));",
    )
    (shim / "NiMath.inl").write_text(txt)
    print("Wrote portable NiMath.inl")

# Portable NiSystem.inl (replaces x86 __asm / _asm blocks in Win32 NiSystem.inl)
ni_sys_inl = Path(r"D:\Emergent\Gamebryo-2.6-Source\sdk\Win32\Include\NiSystem.inl")
if ni_sys_inl.exists():
    import re
    txt = ni_sys_inl.read_text()
    txt = re.sub(r"__?asm\s*\{[^}]*\}", "memcpy(pDst, pSrc, 0);", txt)
    txt = txt.replace("inline void NiMemcpyFloatArraySSE(float* pDst, const float* pSrc, int SizeInFloats)\n{", "inline void NiMemcpyFloatArraySSE(float* pDst, const float* pSrc, int SizeInFloats)\n{\n    memcpy(pDst, pSrc, SizeInFloats * sizeof(float)); return;")
    txt = txt.replace("inline void NiMemcpyFloatArray(float* pDst, const float* pSrc, int SizeInFloats)\n{", "inline void NiMemcpyFloatArray(float* pDst, const float* pSrc, int SizeInFloats)\n{\n    memcpy(pDst, pSrc, SizeInFloats * sizeof(float)); return;")
    txt = txt.replace("inline int NiMemcpyBytes(long* pDst,const long* pSrc, unsigned long SizeInBytes)\n{", "inline int NiMemcpyBytes(long* pDst,const long* pSrc, unsigned long SizeInBytes)\n{\n    memcpy(pDst, pSrc, SizeInBytes); return 0;")
    (shim / "NiSystem.inl").write_text(txt)
    print("Wrote portable NiSystem.inl")
# Mirror sdk/Win32/Include into build/gb_inc (without touching D:\Emergent)
# so quoted #include "NiSystem.inl" / "NiMath.inl" pick up portable Wii versions.
import shutil
gb_inc = Path(__file__).resolve().parent.parent / "build/gb_inc"
src_inc = Path(r"D:\Emergent\Gamebryo-2.6-Source\sdk\Win32\Include")
if not gb_inc.exists() and src_inc.exists():
    shutil.copytree(src_inc, gb_inc)
if gb_inc.exists():
    import os, stat
    for name in ("NiMath.inl", "NiSystem.inl"):
        if (shim / name).exists():
            dst = gb_inc / name
            if dst.exists():
                os.chmod(dst, stat.S_IWRITE | stat.S_IREAD)
            dst.write_text((shim / name).read_text())
    sem_inl = gb_inc / "NiSemaphore.inl"
    if sem_inl.exists():
        os.chmod(sem_inl, stat.S_IWRITE | stat.S_IREAD)
        sem_inl.write_text(sem_inl.read_text().replace("NiAtomicIncrement((int)m_iCount)", "NiAtomicIncrement((int&)m_iCount)").replace("NiAtomicDecrement((int)m_iCount)", "NiAtomicDecrement((int&)m_iCount)"))
    sysdesc_inl = gb_inc / "NiSystemDesc.inl"
    if sysdesc_inl.exists():
        os.chmod(sysdesc_inl, stat.S_IWRITE | stat.S_IREAD)
        txt = sysdesc_inl.read_text()
        txt = txt.replace("inline bool NiSystemDesc::IsLittleEndian() const\n{\n    return true;\n}", "inline bool NiSystemDesc::IsLittleEndian() const\n{\n    return false;\n}")
        txt = txt.replace("inline bool NiSystemDesc::IsLittleEndian() const\r\n{\r\n    return true;\r\n}", "inline bool NiSystemDesc::IsLittleEndian() const\n{\n    return false;\n}")
        sysdesc_inl.write_text(txt)
    print(f"Synced portable NiMath.inl / NiSystem.inl / NiSemaphore.inl / NiSystemDesc.inl into {gb_inc}")
