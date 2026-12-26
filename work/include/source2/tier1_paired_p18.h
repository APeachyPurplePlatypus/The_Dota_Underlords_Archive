#pragma once
// Standalone Source 2 paired 2-DLL tier1 container & CUtlString utility declarations (Phase 18 Milestone 3).
// src: public/tier1/utlstring.h, public/tier1/utlsymbol.h, public/tier1/utlmemory.h;
//      imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!CMemAllocSystemInitialize, imp:tier0.dll!V_stricmp_fast;
//      verified across BOTH server.dll and client.dll:
//        - CUtlHeaderArray::SetCount (server:0xbcd750, client:0xbe3c30; 4ch, 205 B x2)
//        - CUtlString::operator+= (server:0xbdcb50, client:0xbf68f0; 3ch, 190 B x2)
//        - CUtlString::Append(const char*) (server:0xbdccd0, client:0xbf6b10; 177 B x2)
//        - CUtlString::IsEqual_CaseInsensitive(const char*) (server:0xbdd660, client:0xbf7530; 94 B x2)
//        - CResponseSymbolTables::RemoveAll (server:0xbd0bd0, client:0xbf2660; 3ch, 173 B x2).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/include/source2`,
//                   0 `/d2`, 0 `/fp:fast`; reads tier0_memalloc.h, tier1_containers.h, tier1/utlsymbol.h read-only;
//                   0 opaque filler).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1_containers.h"
#include "source2/tier1/utlsymbol.h"

extern "C" {
__declspec(dllimport) void CMemAllocSystemInitialize(); // src: imp:tier0.dll!CMemAllocSystemInitialize
}

// src: server.dll:0xbcd7bd / client.dll:0xbe3c9d (IMemAlloc::GetSize at vtable slot 21 +0xa8)
class IMemAllocSizedP18 : public IMemAlloc {
public:
    virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0; virtual void v09() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual size_t GetSize(void* pMem) = 0; // slot 21 (+0xa8)
};

// ---- 1) CUtlHeaderArray::SetCount (server:0xbcd750, client:0xbe3c30; 4ch, 205 B x2) ----

struct CUtlHeaderArrayBuf {
    int32_t m_nCount;
    int32_t m_nReserved;
};
static_assert(sizeof(CUtlHeaderArrayBuf) == 0x08, "CUtlHeaderArrayBuf size");

class CUtlHeaderArray {
public:
    CUtlHeaderArrayBuf* m_pData; // +0x00

    void SetCount(int nCount); // src: server.dll:0xbcd750, client.dll:0xbe3c30 (4ch, 205 B x2)
};
static_assert(sizeof(CUtlHeaderArray) == 0x08, "CUtlHeaderArray size");

// ---- 2) CUtlStringAppendOps (derives directly from frozen tier1_containers.h CUtlString read-only) ----

class CUtlStringAppendOps : public CUtlString {
public:
    int Length() const { return m_pString ? static_cast<int>(strlen(m_pString)) : 0; }

    void SetLengthExact(uint32_t nLen) {
        CMemAllocSystemInitialize();
        uint32_t nAlloc = nLen + 1;
        if (m_pString) {
            m_pString = static_cast<char*>(g_pMemAlloc->Realloc(m_pString, nAlloc));
        } else {
            m_pString = static_cast<char*>(g_pMemAlloc->Alloc(nAlloc));
        }
        m_pString[nLen] = '\0';
    }

    CUtlStringAppendOps& operator+=(const CUtlStringAppendOps& rhs); // src: server.dll:0xbdcb50, client.dll:0xbf68f0 (3ch, 190 B x2)
    void Append(const char* pchAddition);                            // src: server.dll:0xbdccd0, client.dll:0xbf6b10 (177 B x2)
    bool IsEqual_CaseInsensitive(const char* pSrc) const;            // src: server.dll:0xbdd660, client.dll:0xbf7530 (94 B x2)
};
static_assert(sizeof(CUtlStringAppendOps) == 0x08, "CUtlStringAppendOps size");

// ---- 3) CResponseSymbolTables::RemoveAll (server:0xbd0bd0, client:0xbf2660; 3ch, 173 B x2) ----

// src: server.dll:0xbd0c00..0xbd0c20 (stride 0x18 entry with CUtlString at +0x08 freed via 0xbdd1b0)
struct ResponseSymbolEntry_t {
    uint64_t m_nSymbolKey; // +0x00
    char* m_pString;       // +0x08
    uint64_t m_nMeta;      // +0x10

    static void PurgeOwnedString(char** ppStr); // src: server.dll:0xbdd1b0 / client.dll:0xbf7080
    ~ResponseSymbolEntry_t() {
        if (m_pString) {
            PurgeOwnedString(&m_pString);
        }
    }
};
static_assert(offsetof(ResponseSymbolEntry_t, m_pString) == 0x08, "ResponseSymbolEntry_t::m_pString");
static_assert(sizeof(ResponseSymbolEntry_t) == 0x18, "ResponseSymbolEntry_t size");

// Derives directly from frozen tier1/utlsymbol.h CUtlSymbolTable (sizeof 0x80, read-only).
class CUtlSymbolTableResetOps : public CUtlSymbolTable {
public:
    void RemoveAll(); // src: server.dll:0xbe94c0 / client.dll:0xc046b0
};
static_assert(sizeof(CUtlSymbolTableResetOps) == 0x80, "CUtlSymbolTableResetOps size");

struct CResponseSymbolTables {
    int32_t m_Size;                    // +0x00
    ResponseSymbolEntry_t* m_pMemory;  // +0x08
    int32_t m_nAllocationCount;        // +0x10
    int32_t m_nGrowSize;               // +0x14
    CUtlSymbolTableResetOps m_SymA;    // +0x18
    CUtlSymbolTableResetOps m_SymB;    // +0x98
    CUtlSymbolTableResetOps m_SymC;    // +0x118

    void RemoveAll(); // src: server.dll:0xbd0bd0, client.dll:0xbf2660 (3ch, 173 B x2)
};
static_assert(offsetof(CResponseSymbolTables, m_SymA) == 0x18, "CResponseSymbolTables::m_SymA");
static_assert(offsetof(CResponseSymbolTables, m_SymB) == 0x98, "CResponseSymbolTables::m_SymB");
static_assert(offsetof(CResponseSymbolTables, m_SymC) == 0x118, "CResponseSymbolTables::m_SymC");
static_assert(sizeof(CResponseSymbolTables) == 0x198, "CResponseSymbolTables size");
