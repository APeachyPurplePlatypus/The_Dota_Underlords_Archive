#pragma once
// src: public/tier1/kv3.h, public/tier1/utlvector.h;
//      imp:tier0.dll!_V_StringAfterPrefix;
//      str "{}()':";
//      verified against server.dll:0xb66590, 0xb3c480, 0xb991b0,
//                       0xb11b50, 0xb14240, 0xb14280, 0xb2f3d0, 0xb3a540 &
//                       client.dll:0xab3e90, 0xa6dd70, 0xaeaea0,
//                       0xa46320, 0xa48a10, 0xa48a50, 0xa5cce0, 0xa698b0.
// Standalone Source 2 paired KV3/token/callback helper declarations
// (reads frozen tier1/kv3_textparser.h, tier1/utlvector.h, convar_bitbuf_p21.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3_textparser.h"
#include "source2/tier1/utlvector.h"
#include "source2/convar_bitbuf_p21.h"

extern "C" {
__declspec(dllimport) const char* _V_StringAfterPrefix(const char* str, const char* prefix); // src: imp:tier0.dll!_V_StringAfterPrefix
}

// ---------------------------------------------------------------------------
// 1. KV3 text loader default format wrapper (server:0xb66590 / client:0xab3e90)
// ---------------------------------------------------------------------------
extern CKV3FormatInfo g_KV3DefaultTextFormat; // src: server.dll:0x11ef340

bool LoadKV3FromTextDefaultFormat(KeyValues3* pKV, CUtlStringKV3* pError, const char* pszText,
                                  const CKV3FormatInfo& dstFmt, const char* pszName); // 36 B x2, exact-refs

// ---------------------------------------------------------------------------
// 2. AllocEmptyUtlVector (server:0xb3c480 / client:0xa6dd70, 47 B x2, exact-refs)
// ---------------------------------------------------------------------------
CUtlVector<void*>* AllocEmptyUtlVector();

// ---------------------------------------------------------------------------
// 3. Anim token prefix parser (server.dll:0xb991b0 / client.dll:0xaeaea0, 150 B x2)
// ---------------------------------------------------------------------------
extern const char* g_rgpszAnimTokenPrefixes[26]; // src: server.dll:0x1135ad0

class CAnimTokenPrefixParser {
public:
    bool ParseTokenPrefix(const char** ppszCursor, int* pOutTokenIndex) const;
};

// ---------------------------------------------------------------------------
// 4. Command-line token parser & stream (server.dll:0xb11b50, 0xb14240, 0xb14280)
// ---------------------------------------------------------------------------
class CCommandLineTokenParser {
public:
    __declspec(noinline) // noinline: shipped calls server.dll:0xb14280 / client.dll:0xa48a50
    CCommandLineTokenParser(); // 66 B x2
    void ResetInput(const char* pszInput); // src: server.dll:0xb14530

    const char* m_pInputStart;          // +0x000
    const char* m_pCursor;              // +0x008
    char m_szToken[1024];               // +0x010
    const char* m_pLastToken;           // +0x410
    CCommandBreakCharSet m_BreakSet;    // +0x418
    const char* m_pLineStart;           // +0x518
    bool m_bHasError;                   // +0x520
};
static_assert(offsetof(CCommandLineTokenParser, m_pLastToken) == 0x410, "CCommandLineTokenParser::m_pLastToken");
static_assert(offsetof(CCommandLineTokenParser, m_BreakSet) == 0x418, "CCommandLineTokenParser::m_BreakSet");
static_assert(offsetof(CCommandLineTokenParser, m_bHasError) == 0x520, "CCommandLineTokenParser::m_bHasError");

class CCommandLineTokenStream {
public:
    explicit CCommandLineTokenStream(void* pOwner);                  // 30 B x2, exact-refs
    bool ParseNext(const char* const* ppszSrc, void* pOutState);     // 49 B x2
    bool ExecuteParse(void* pOutState);                              // src: server.dll:0xb13e20

    void* m_pOwner;                    // +0x00
    CCommandLineTokenParser m_Parser;  // +0x08
};
static_assert(offsetof(CCommandLineTokenStream, m_Parser) == 0x08, "CCommandLineTokenStream::m_Parser");

// ---------------------------------------------------------------------------
// 5. Dual-pass dispatcher & linked callback list (server.dll:0xb2f3d0, 0xb3a540)
// ---------------------------------------------------------------------------
extern void RunDualPassStep(bool bSecondPass, void* pArg0, int nArg1, void* pArg2, void* pArg3); // src: server.dll:0xb2f430
void DispatchDualPass(void* pArg0, int nArg1, void* pArg2, void* pArg3);                          // 94 B x2

struct CLinkedCallbackNode {
    CLinkedCallbackNode* m_pNext;             // +0x00
    void* m_pContext;                         // +0x08
    void (*m_pfnCallback)(void*, int);        // +0x10
};
static_assert(offsetof(CLinkedCallbackNode, m_pfnCallback) == 0x10, "CLinkedCallbackNode::m_pfnCallback");

extern CLinkedCallbackNode* g_pLinkedCallbackHead; // src: server.dll:0x1253a58
void NotifyLinkedCallbacks(int nEventCode);        // 60 B x2
