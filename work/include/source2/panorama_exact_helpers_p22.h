#pragma once
// src: RTTI (.?AV?$CUIEvent1@AEBV?$function@$$A6AXXZ@std@@@panorama@@ in client.dll);
//      imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!CMemAllocSystemInitialize,
//          imp:tier0.dll!KeyValuesSystem, imp:kernel32.dll!ReadFile,
//          imp:kernel32.dll!GetLastError, imp:kernel32.dll!SetLastError;
//      verified against client.dll:0xaf4f40, 0xbf69b0, 0xbf7d00, 0xbfd9e0, 0xc130c0.
// Standalone Source 2 client.dll >= 0xa44650 Panorama & Tier1 exact-refs helpers header
// (reads frozen panorama_event.h, tier1/tier1_keyvalues_ops.h,
//  tier1_containers.h 100% read-only; zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <functional>

#include "source2/panorama_event.h"
#include "source2/tier1/tier1_keyvalues_ops.h"

extern "C" {
__declspec(dllimport) void CMemAllocSystemInitialize(); // src: imp:tier0.dll!CMemAllocSystemInitialize
__declspec(dllimport) int __stdcall ReadFile(void* hFile, void* lpBuffer, uint32_t nNumberOfBytesToRead, uint32_t* lpNumberOfBytesRead, void* lpOverlapped); // src: imp:kernel32.dll!ReadFile
__declspec(dllimport) uint32_t __stdcall GetLastError(); // src: imp:kernel32.dll!GetLastError
__declspec(dllimport) void __stdcall SetLastError(uint32_t dwErrCode); // src: imp:kernel32.dll!SetLastError
}

namespace panorama {

// ---------------------------------------------------------------------------
// 1. CUIEvent1<const std::function<void()>&> (inherits frozen CUIEventBase; client.dll:0xaf4f40, 111 B, exact-refs)
// ---------------------------------------------------------------------------
template <>
struct CUIEventArgTraits<const std::function<void()>&> {
    using StorageType = std::function<void()>;
    static const std::function<void()>& ToArg(const std::function<void()>& f) { return f; }
    static const std::function<void()>& ToInit(const std::function<void()>& f) { return f; }
    static void Clear(std::function<void()>&) {}
};
static_assert(sizeof(CUIEvent1<const std::function<void()>&>) == 0x58, "CUIEvent1<const std::function<void()>&> size");

IUIEvent* MakeCallbackUIEvent(CUIEventType eventType, const IUIPanel* pTarget, const std::function<void()>& fn);

} // namespace panorama

// ---------------------------------------------------------------------------
// 2. CUtlStringDirect (inherits frozen CUtlString read-only; client.dll:0xbf69b0, 0xbf7d00, exact-refs)
// ---------------------------------------------------------------------------
class CUtlStringDirect : public CUtlString {
public:
    CUtlStringDirect& AppendChar(char ch);          // src: client.dll:0xbf69b0 (150 B, exact-refs)
    void SetDirect(const char* pValue, int nChars); // src: client.dll:0xbf7d00 (169 B, exact-refs)
};
static_assert(sizeof(CUtlStringDirect) == sizeof(CUtlString), "CUtlStringDirect size");

// ---------------------------------------------------------------------------
// 3. CKeyValuesClientExt (inherits frozen CKeyValuesOps read-only; client.dll:0xbfd9e0, exact-refs)
// ---------------------------------------------------------------------------
#pragma pack(push, 4)
class CKeyValuesClientExt : public CKeyValuesOps {
public:
    HKeySymbolTier1 GetNameSymbolCaseSensitive() const; // src: client.dll:0xbfd9e0 (123 B, exact-refs)
};
#pragma pack(pop)
static_assert(sizeof(CKeyValuesClientExt) == sizeof(CKeyValuesOps), "CKeyValuesClientExt size");

// ---------------------------------------------------------------------------
// 4. Win32 ReadExactFileBytes (client.dll:0xc130c0, 120 B, exact-refs)
// ---------------------------------------------------------------------------
uint32_t ReadExactFileBytes(void* hFile, void* pBuf, uint32_t nBytes, uint32_t* pnBytesRead);
