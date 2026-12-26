// src: imp:KERNEL32.dll!LoadLibraryExW, GetLastError, FreeLibrary; str `L"api-ms-"`;
//      host.dll:0x1ee120, server.dll:0x993250, client.dll:0x8d8eb0 (283B, 3-DLL shared).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include <intrin.h>
#include "source2/tier1/tier1_ordered_constructor.h"

static const wchar_t* const s_WinApiModuleNames[] = {
    L"api-ms-win-core-synch-l1-2-0.dll",
    L"kernel32.dll",
};
// volatile: atomic interlocked cached HMODULE table (lock cmpxchg / xchg in host.dll:0x1ee120)
static void* volatile s_WinApiModuleHandles[2] = {};
static const uint32_t s_InitCSExModuleIds[2] = { 0, 1 };

void* TryGetFirstAvailableModule(const uint32_t* pUnused, const uint32_t* pLast) {
    (void)pUnused;
    for (const uint32_t* it = s_InitCSExModuleIds; it != pLast; ++it) {
        uint32_t idx = *it;
        void* hMod = _InterlockedCompareExchangePointer(&s_WinApiModuleHandles[idx], nullptr, nullptr);
        if (hMod != nullptr) {
            if (hMod != reinterpret_cast<void*>(static_cast<intptr_t>(-1))) {
                goto found;
            }
            continue;
        }
        const wchar_t* pszName = s_WinApiModuleNames[idx];
        hMod = LoadLibraryExW(pszName, nullptr, 0x800);
        if (!hMod) {
            if (GetLastError() == 0x57 && wcsncmp(pszName, L"api-ms-", 7) != 0) {
                hMod = LoadLibraryExW(pszName, nullptr, 0);
            }
        }
        if (hMod) {
            if (_InterlockedExchangePointer(&s_WinApiModuleHandles[idx], hMod) != nullptr) {
                FreeLibrary(hMod);
            }
        found:
            return hMod;
        }
        _InterlockedExchangePointer(&s_WinApiModuleHandles[idx], reinterpret_cast<void*>(static_cast<intptr_t>(-1)));
    }
    return nullptr;
}
