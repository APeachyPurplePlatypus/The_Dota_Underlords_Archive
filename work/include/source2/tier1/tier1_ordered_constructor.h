#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\ordered_constructor.h` (line 0x532,
//      "Ordered constructor wrapped type has no default constructor...",
//      "Intentionally vague touch behavior for %p\n", "Release", "host", "InitializeCriticalSectionEx");
//      imp:tier0.dll!Plat_DebugPrint, KERNEL32.dll!GetProcAddress/LoadLibraryExW/GetLastError/FreeLibrary/InitializeCriticalSectionAndSpinCount;
//      host.dll:0x1edc80 (312B), 0x1edea0 (62B), 0x1edee0 (574B), 0x1ee120 (283B), 0x1ee280 (165B)
//      (3-DLL shared across host.dll, server.dll, client.dll).

#include <stdint.h>
#include <stddef.h>

#include "utlmemory.h"

extern "C" {
__declspec(dllimport) void Plat_DebugPrint(const char* pszFmt, ...); // src: imp:tier0.dll!Plat_DebugPrint
__declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* lpProcName); // src: imp:KERNEL32.dll!GetProcAddress
__declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void* lpCS, uint32_t dwSpinCount); // src: imp:KERNEL32.dll!InitializeCriticalSectionAndSpinCount
__declspec(dllimport) void* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, uint32_t dwFlags); // src: imp:KERNEL32.dll!LoadLibraryExW
__declspec(dllimport) uint32_t __stdcall GetLastError(); // src: imp:KERNEL32.dll!GetLastError
__declspec(dllimport) int __stdcall FreeLibrary(void* hLibModule); // src: imp:KERNEL32.dll!FreeLibrary
int wcsncmp(const wchar_t* s1, const wchar_t* s2, size_t n);
}

typedef void (*OrderedPurecallHandler_t)();
typedef void (*OrderedInvalidParamHandler_t)(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t);
extern "C" {
OrderedPurecallHandler_t _set_purecall_handler(OrderedPurecallHandler_t pHandler);
OrderedInvalidParamHandler_t _set_invalid_parameter_handler(OrderedInvalidParamHandler_t pHandler);
}

struct COrderedDestructorNode {
    void* m_pObj;
    void (*m_pfnDtor)(void*);
    COrderedDestructorNode* m_pNext;
};

struct COrderedDestructorList {
    COrderedDestructorNode* m_pHead;
    COrderedDestructorNode* m_pTail;
};

struct COrderedConstructorState {
    COrderedDestructorList m_List; // +0x00..+0x0f
    // volatile: interlocked atomic state (lock or/and/xadd/cmpxchg in ordered_constructor.h)
    volatile long m_nFlags;        // +0x10
};
static_assert(offsetof(COrderedConstructorState, m_nFlags) == 0x10, "COrderedConstructorState::m_nFlags offset");

struct ModuleBuildPropertyValue {
    union {
        const char* m_pszVal;
        uint64_t m_nVal;
    };
    int32_t m_nType;
};

void OrderedConstructor_PurecallHandler();
void OrderedConstructor_InvalidParamHandler(const wchar_t* pszExpr, const wchar_t* pszFunc, const wchar_t* pszFile, unsigned int nLine, uintptr_t nReserved);
void OrderedConstructor_InstallCrtHandlers(COrderedConstructorState* pState);
void OrderedConstructor_RunShutdownHook();
void OrderedConstructor_AddRef();
struct HostModuleBuildTag {
    static const char* Name() { return "host"; }
};

struct ServerModuleBuildTag {
    static const char* Name() { return "server"; }
};

struct ClientModuleBuildTag {
    static const char* Name() { return "client"; }
};

template <typename TModuleTag>
int QueryModuleBuildProperty(int nProp, ModuleBuildPropertyValue* pOut);

void* TryGetFirstAvailableModule(const uint32_t* pUnused, const uint32_t* pLast);
int LazyInitializeCriticalSectionEx(void* lpCS, uint32_t dwSpinCount, uint32_t dwFlags);
