// src: str `"InitializeCriticalSectionEx"`; imp:KERNEL32.dll!GetProcAddress, InitializeCriticalSectionAndSpinCount;
//      host.dll:0x1ee280, server.dll:0x9933b0, client.dll:0x8d9010 (165B, 3-DLL shared).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include <intrin.h>
#include "source2/tier1/tier1_ordered_constructor.h"

typedef int (__stdcall *InitCSExFn_t)(void*, uint32_t, uint32_t);
// volatile: atomic interlocked cached function pointer (lock cmpxchg / xchg in host.dll:0x1ee280)
static void* volatile s_pfnInitCSEx = nullptr;
static const uint32_t s_InitCSExModules[2] = { 0, 1 };

int LazyInitializeCriticalSectionEx(void* lpCS, uint32_t dwSpinCount, uint32_t dwFlags) {
    void* p = _InterlockedCompareExchangePointer(&s_pfnInitCSEx, nullptr, nullptr);
    if (p != reinterpret_cast<void*>(static_cast<intptr_t>(-1))) {
        if (!p) {
            void* hMod = TryGetFirstAvailableModule(nullptr, s_InitCSExModules + 2);
            if (!hMod || !(p = GetProcAddress(hMod, "InitializeCriticalSectionEx"))) {
                _InterlockedExchangePointer(&s_pfnInitCSEx, reinterpret_cast<void*>(static_cast<intptr_t>(-1)));
                goto fallback;
            }
            _InterlockedExchangePointer(&s_pfnInitCSEx, p);
        }
        return reinterpret_cast<InitCSExFn_t>(p)(lpCS, dwSpinCount, dwFlags);
    }
fallback:
    return InitializeCriticalSectionAndSpinCount(lpCS, dwSpinCount);
}
