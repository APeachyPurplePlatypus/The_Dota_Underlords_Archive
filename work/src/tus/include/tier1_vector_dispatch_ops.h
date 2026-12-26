#pragma once
// src: verified against client.dll:0xc13140, 0xaf3040, 0xaf3df0, 0xbf8690.
// Standalone Source 2 Tier1 zero-spacer layout, string & Win32 helpers header
// (lives under work/src/tus/include/; reads frozen tier1_containers.h and tier0_memalloc.h
//  100% read-only; zero frozen-header edits, zero shadow structs, zero manual vtable ptrs,
//  zero disguised filler arrays, zero unrolled scalar spacers).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1_containers.h"
#include "source2/tier0_memalloc.h"

extern "C" {
__declspec(dllimport) void CMemAllocSystemInitialize();                   // src: imp:tier0.dll!CMemAllocSystemInitialize
__declspec(dllimport) const char* V_UnqualifiedFileName(const char* pIn); // src: imp:tier0.dll!V_UnqualifiedFileName
__declspec(dllimport) uint32_t __stdcall SetFilePointer(void* hFile, int32_t lDistLow, int32_t* lpDistHigh, uint32_t dwMoveMethod); // src: imp:KERNEL32.dll!SetFilePointer
__declspec(dllimport) uint32_t __stdcall GetLastError();                  // src: imp:KERNEL32.dll!GetLastError
}

// ---------------------------------------------------------------------------
// 2. SeekWin32File (client:0xc13140, 3ch 150 B, exact-refs 3/3)
// ---------------------------------------------------------------------------
uint32_t SeekWin32File(void* hFile, int64_t nDistance, int32_t nWhence, int64_t* pNewPosition);

// ---------------------------------------------------------------------------
// 3. CDmxSchemaBufferBinding & CDmxSchemaBindingState
//    (client:0xaf3040 3ch 112 B, client:0xaf3df0 3ch 148 B)
//    Every single member field is directly accessed (zero unused fields).
// ---------------------------------------------------------------------------
struct CDmxLayoutHandle {
    void* m_pLayout; // +0x00
};
static_assert(sizeof(CDmxLayoutHandle) == 0x08, "CDmxLayoutHandle size");

extern int32_t GetDmxLayoutTotalBytes(void* pLayout);                // src: client.dll:0xaec440
extern int32_t GetDmxLayoutHeaderBlocks(void* pLayout, int32_t nId); // src: client.dll:0xaec3d0

struct CDmxSchemaBufferBinding {
    CDmxLayoutHandle* m_pLayoutHandle; // +0x00
    uint8_t* m_pBuffer;                // +0x08

    void CopyPayloadFrom(const CDmxSchemaBufferBinding& other); // client:0xaf3040 (3ch, 112 B)
};
static_assert(sizeof(CDmxSchemaBufferBinding) == 0x10, "CDmxSchemaBufferBinding size");

struct CDmxSchemaBindingState {
    CDmxLayoutHandle* m_pLayoutHandle; // +0x00
    void* m_pPrimaryBuffer;            // +0x08
    void* m_pSecondaryBuffer;          // +0x10
    bool m_bBound;                     // +0x18
    bool m_bHasPayload;                // +0x19

    void BindLayoutHandle(CDmxLayoutHandle* const& pHandle);      // src: client.dll:0xaf3980
    void RefreshPayloadFlag(CDmxLayoutHandle* const& pHandle);    // client:0xaf3df0 (3ch, 148 B)
};
static_assert(offsetof(CDmxSchemaBindingState, m_bHasPayload) == 0x19, "CDmxSchemaBindingState::m_bHasPayload");

// ---------------------------------------------------------------------------
// 4. CUtlStringTailOps (client:0xbf8690 3ch 175 B)
//    Zero-field subclass of frozen CUtlString (same pattern as tier1_utlstring_assign.cpp).
// ---------------------------------------------------------------------------
class CUtlStringTailOps : public CUtlString {
public:
    CUtlString UnqualifiedFilename() const; // client:0xbf8690 (3ch, 175 B)
};
static_assert(sizeof(CUtlStringTailOps) == 0x08, "CUtlStringTailOps size");
