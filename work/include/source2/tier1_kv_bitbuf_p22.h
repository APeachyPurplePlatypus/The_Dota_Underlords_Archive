#pragma once
// src: public/tier1/keyvalues.h, public/tier1/bitbuf.h, public/tier1/utlsymbol.h;
//      imp:tier0.dll!KeyValuesSystem, imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!ThreadInMainThread;
//      verified against server.dll:0xbdfb60, 0xbe89b0, 0xbde910, 0xbe94c0, 0xbee2c0, 0xbdf7f0 &
//                       client.dll:0xbfc8e0, 0xc05a60, 0xc08c80, 0xc0a5e0, 0xc07ab0, 0xc088d0.
// Standalone Source 2 paired Tier1 KeyValues/BitBuf/UtlSymbol/HeapBlock/MainThreadScope declarations
// (reads frozen tier1/tier1_keyvalues_ops.h, convar_bitbuf_p21.h, tier1_paired_p18.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/tier1_keyvalues_ops.h"
#include "source2/convar_bitbuf_p21.h"
#include "source2/tier1_paired_p18.h"

// ---------------------------------------------------------------------------
// 1. CKeyValuesDeleteOps (derives directly from frozen CKeyValuesOps read-only)
//    server.dll:0xbdfb60, 0xbe89b0 / client.dll:0xbfc8e0, 0xc05a60
// ---------------------------------------------------------------------------
class CKeyValuesDeleteOps : public CKeyValuesOps {
public:
    static void* AllocKeyValuesMemory();                   // 23 B x2, exact-refs
    static void DeleteKeyValues(CKeyValuesDeleteOps* pKV); // 170 B x2, exact-refs
};
static_assert(sizeof(CKeyValuesDeleteOps) == sizeof(CKeyValuesOps), "CKeyValuesDeleteOps size");

// ---------------------------------------------------------------------------
// 2. CBitBufReadExt (derives directly from frozen CBitBufReadOps read-only)
//    server.dll:0xbde910 / client.dll:0xc08c80 (231 B x2, exact-refs)
// ---------------------------------------------------------------------------
class CBitBufReadExt : public CBitBufReadOps {
public:
    bool ReadString(char* pStr, int maxLen, bool bLine, int* pOutNumChars);
};
static_assert(sizeof(CBitBufReadExt) == sizeof(CBitBufReadOps), "CBitBufReadExt size");

// ---------------------------------------------------------------------------
// 3. CHeapBlockStack::FreeToMark (server.dll:0xbee2c0 / client.dll:0xc07ab0, 112 B x2, exact-refs)
// ---------------------------------------------------------------------------
struct CHeapBlockNode {
    CHeapBlockNode* m_pNext; // +0x00
    int m_nUsed;             // +0x08
};
static_assert(offsetof(CHeapBlockNode, m_nUsed) == 0x08, "CHeapBlockNode::m_nUsed");

struct CHeapBlockMark {
    CHeapBlockNode* m_pBlock; // +0x00
    int m_nUsed;              // +0x08
};
static_assert(offsetof(CHeapBlockMark, m_nUsed) == 0x08, "CHeapBlockMark::m_nUsed");

class CHeapBlockStack {
public:
    void FreeToMark(const CHeapBlockMark* pMark);

    CHeapBlockNode* m_pHead; // +0x00
};
static_assert(sizeof(CHeapBlockStack) == 0x08, "CHeapBlockStack size");

// ---------------------------------------------------------------------------
// 4. CMainThreadAllocGuard (derives directly from frozen CMainThreadAllocScope read-only)
//    server.dll:0xbdf7f0 / client.dll:0xc088d0 (47 B x2, exact-refs)
// ---------------------------------------------------------------------------
class CMainThreadAllocGuard : public CMainThreadAllocScope {
public:
    ~CMainThreadAllocGuard();
};
