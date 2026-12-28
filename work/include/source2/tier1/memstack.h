#pragma once
// src: str `"unknown"`, `"%p::%p:%d"`, `"CSaveMemory"`;
//      imp:tier0.dll!Plat_VirtualAlloc, imp:tier0.dll!Plat_VirtualFree, imp:tier0.dll!Plat_DebugString,
//      imp:tier0.dll!V_snprintf, imp:KERNEL32.dll!GetSystemInfo, imp:KERNEL32.dll!GetLastError
//
// Shared Source 2 tier1 CMemoryStack header (public/tier1/memstack.h).
// Layout verified against server.dll:0xbf86e0..0xbf8d27 and client.dll:0xc1c650..0xc1cc97.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "../tier0_memalloc.h"
#include "../tier0_fastmutex.h"

// ---- Platform virtual-memory & debug imports ----
struct MemStackSystemInfo_t { // src: Win32 SYSTEM_INFO (KERNEL32.dll!GetSystemInfo, server.dll:0xbf8b99)
    uint32_t dwOemId;
    uint32_t dwPageSize;                  // +0x04 src: server.dll:0xbf8ba8
    void* lpMinimumApplicationAddress;    // +0x08
    void* lpMaximumApplicationAddress;    // +0x10
    uintptr_t dwActiveProcessorMask;      // +0x18
    uint32_t dwNumberOfProcessors;        // +0x20
    uint32_t dwProcessorType;             // +0x24
    uint32_t dwAllocationGranularity;     // +0x28 src: server.dll:0xbf8b9f
    uint16_t wProcessorLevel;             // +0x2c
    uint16_t wProcessorRevision;          // +0x2e
};
static_assert(offsetof(MemStackSystemInfo_t, dwPageSize) == 0x04, "dwPageSize offset");
static_assert(offsetof(MemStackSystemInfo_t, dwAllocationGranularity) == 0x28, "dwAllocationGranularity offset");
static_assert(sizeof(MemStackSystemInfo_t) == 0x30, "SYSTEM_INFO size");

extern "C" {
__declspec(dllimport) void* Plat_VirtualAlloc(void* pAddr, size_t nSize, uint32_t nAllocType, uint32_t nProtect, const char* pTag); // src: imp:tier0.dll!Plat_VirtualAlloc
__declspec(dllimport) void Plat_VirtualFree(void* pAddr, size_t nSize, uint32_t nFreeType);                                           // src: imp:tier0.dll!Plat_VirtualFree
__declspec(dllimport) void Plat_DebugString(const char* pMsg);                                                                        // src: imp:tier0.dll!Plat_DebugString
__declspec(dllimport) void Warning(const char* pMsg, ...);                                                                              // src: imp:tier0.dll!Warning
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);                                             // src: imp:tier0.dll!V_snprintf
__declspec(dllimport) void __stdcall GetSystemInfo(MemStackSystemInfo_t* lpSystemInfo);                                               // src: imp:KERNEL32.dll!GetSystemInfo
__declspec(dllimport) uint32_t __stdcall GetLastError();                                                                              // src: imp:KERNEL32.dll!GetLastError
}

// ---- Extended IMemAlloc tracking slots used by CMemoryStack ----
// src: server.dll:0xbf877f (vfn+0x100), 0xbf87aa (vfn+0x108), 0xbf8c0b (vfn+0x140), 0xbf8cb7 (vfn+0xf8)
struct MemAllocExternalStats_t {
    int64_t m_nCurrentBytes;  // +0x00 src: server.dll:0xbf8797/0xbf8ccf
    int64_t m_nCurrentCount;  // +0x08 src: server.dll:0xbf8790/0xbf8cc8
    int64_t m_nTotalBytes;    // +0x10 src: server.dll:0xbf8cd6
    int64_t m_nTotalCount;    // +0x18 src: server.dll:0xbf8cda
};

class IMemAllocTracked { // src: imp:tier0.dll!g_pMemAlloc extended vtable slots 31..40
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0;
    virtual MemAllocExternalStats_t* LockExternalStats(int* pHandle, int nCreate) = 0; // slot 31 (+0x0f8)
    virtual MemAllocExternalStats_t* GetExternalStats(int nHandle) = 0;                // slot 32 (+0x100)
    virtual void UnlockExternalStats(int nHandle) = 0;                                 // slot 33 (+0x108)
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0;
    virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void OnOutOfMemory(size_t nSize) = 0;                                      // slot 40 (+0x140)
};

// ---- Owning CUtlString for memstack / save-restore TUs ----
// src: server.dll:0xbdc7b0 (Set), 0xbdd1b0 (Purge), 0xbddc80 (SetDirect), 0xbdceb0 (FixSlashes), 0xbdcec0 (Format), 0xbdd660, 0xbddfd0
class CUtlStringSave {
public:
    CUtlStringSave() : m_pString(nullptr) {}
    explicit CUtlStringSave(const char* pValue) : m_pString(nullptr) { SetDirect(pValue); }
    CUtlStringSave(CUtlStringSave&& other) noexcept : m_pString(other.m_pString) { other.m_pString = nullptr; }
    ~CUtlStringSave() {
        if (m_pString) {
            Purge();
        }
    }

    const char* Get() const { return m_pString ? m_pString : ""; }
    bool IsEmpty() const { return !m_pString || !m_pString[0]; }

    void Set(const char* pValue);                                     // src: server.dll:0xbdc7b0
    void SetDirect(const char* pValue);                               // src: server.dll:0xbddc80
    void FixSlashes(char cSeparator = '\\');                          // src: server.dll:0xbdceb0
    void Format(const char* pFormat, ...);                            // src: server.dll:0xbdcec0
    void Purge();                                                     // src: server.dll:0xbdd1b0
    bool IsEqual_FastCaseInsensitive(const char* pOther) const;       // src: server.dll:0xbdd660
    CUtlStringSave DirName() const;                                   // src: server.dll:0xbddfd0

    char* m_pString; // +0x00 src: tier1/utlstring.h
};
static_assert(sizeof(CUtlStringSave) == 0x08, "CUtlStringSave size");

inline unsigned AlignValue(unsigned val, unsigned alignment) { // public SDK mathlib/mathlib.h
    return (val + alignment - 1u) & (0u - alignment);
}

// ---- Source 2 CMemoryStack (tier1/memstack.h, sizeof == 0x58) ----
// src: server.dll:0xbf86e0..0xbf8d27, client.dll:0xc1c650..0xc1cc97
class CMemoryStack {
public:
    CMemoryStack();                                                                                    // src: server.dll:0xbf86e0, client.dll:0xc1c650 (96B)
    ~CMemoryStack();                                                                                   // src: server.dll:0xbf8740, client.dll:0xc1c6b0 (220B)
    bool Init(const char* pszName, unsigned maxSize, unsigned commitSize = 0, unsigned initialCommit = 0, unsigned alignment = 16); // src: server.dll:0xbf8b60, client.dll:0xc1cad0 (455B)
    void Term();
    bool CommitTo(unsigned char* pNextAlloc);                                                          // src: server.dll:0xbf8820, client.dll:0xc1c790 (652B)
    void FreeAll(bool bDecommit = true);                                                               // src: server.dll:0xbf8ab0, client.dll:0xc1ca20 (168B)

    int GetSize() const { return static_cast<int>(m_pCommitLimit - m_pBase); }
    void* Alloc(unsigned bytes, bool bClear = false);

    unsigned char* m_pNextAlloc;     // +0x00 src: server.dll:0xbf86f4
    unsigned char* m_pCommitLimit;   // +0x08 src: server.dll:0xbf86fe
    unsigned char* m_pAllocLimit;    // +0x10 src: server.dll:0xbf8705, 0xbf8d1a
    unsigned char* m_pHighWaterMark; // +0x18 src: server.dll:0xbf8709, 0xbf8d0d
    unsigned char* m_pBase;          // +0x20 src: server.dll:0xbf8749, 0xbf8bf0
    unsigned m_maxSize;              // +0x28 src: server.dll:0xbf8b90, 0xbf87de
    unsigned m_alignment;            // +0x2c src: server.dll:0xbf86ec (= 0x10), 0xbf8b96
    unsigned m_commitSize;           // +0x30 src: server.dll:0xbf8bbb
    unsigned m_minCommit;            // +0x34 src: server.dll:0xbf8c9c
    int m_nStatsHandle;              // +0x38 src: server.dll:0xbf8717 (= -1), 0xbf8765
    int m_nStatsPad;                 // +0x3c src: alignment before CUtlString
    CUtlStringSave m_sName;          // +0x40 src: server.dll:0xbf8725 (`"unknown"`), 0xbf8b75
    CThreadFastMutex m_allocMutex;   // +0x48 src: public SDK (dota branch) tier1/memstack.h; server.dll:0x7272d0 locks it
};
static_assert(sizeof(CMemoryStack) == 0x58, "CMemoryStack size");
static_assert(offsetof(CMemoryStack, m_pBase) == 0x20, "m_pBase offset");
static_assert(offsetof(CMemoryStack, m_nStatsHandle) == 0x38, "m_nStatsHandle offset");
static_assert(offsetof(CMemoryStack, m_sName) == 0x40, "m_sName offset");

// src: public SDK tier1/memstack.h CMemoryStack::Alloc; expanded in server.dll:0x7272d0 and 0xb1f3a5. The SDK text is for one thread only and
//      gives an empty request one block. The shipped code returns null for it (0x727357), takes the block with an atomic exchange, and
//      holds m_allocMutex while it commits more memory.
inline void* CMemoryStack::Alloc(unsigned bytes, bool bClear) {
    if (!bytes) {
        return nullptr;
    }
    bytes = AlignValue(bytes, m_alignment);

    unsigned char* pResult;
    for (;;) {
        // volatile: atomic load of lock-free CAS target m_pNextAlloc (client.dll:0xa4d474, server.dll:0xb1f394)
        pResult = *reinterpret_cast<unsigned char* volatile*>(&m_pNextAlloc);
        unsigned char* pNextAlloc = pResult + bytes;
        if (pNextAlloc > m_pCommitLimit) {
            CAutoLockT<CThreadFastMutex> lock(m_allocMutex, "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\memstack.h", 0x6f);
            if (pNextAlloc > m_pCommitLimit && !CommitTo(pNextAlloc)) {
                return nullptr;
            }
            // volatile: parameter type of the intrinsic; lock cmpxchg on m_pNextAlloc at server.dll:0x727408
        } else if (_InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&m_pNextAlloc), pNextAlloc, pResult) == pResult) {
            break;
        }
    }

    if (bClear) {
        memset(pResult, 0, bytes);
    }
    m_pHighWaterMark = m_pNextAlloc > m_pHighWaterMark ? m_pNextAlloc : m_pHighWaterMark;
    return pResult;
}
