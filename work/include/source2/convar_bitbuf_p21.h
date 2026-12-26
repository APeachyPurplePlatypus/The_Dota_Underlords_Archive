#pragma once
// src: public/tier1/convar.h, public/tier1/bitbuf.h;
//      imp:tier0.dll!ThreadInMainThread;
//      str "{}()':";
//      verified against server.dll:0xbda630, 0xbdb030, 0xbde8c0, 0xbde8f0, 0xbdf7c0 &
//      client.dll:0xbf8c90, 0xbf9740, 0xc088a0, 0xc08c30, 0xc08c60.
// Standalone Source 2 Tier1 CCommand/ConVarRef init, bitbuf reader & main-thread scope declarations
// (zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "client_command_args.h" // CCommand; its constructor is in convar_bitbuf_p21.cpp
#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) bool ThreadInMainThread(); // src: imp:tier0.dll!ThreadInMainThread
}

// ---------------------------------------------------------------------------
// 1. CCommand break-set init & ConVarRef init (server.dll:0xbda630, 0xbdb030 / client.dll:0xbf8c90, 0xbf9740)
// ---------------------------------------------------------------------------
struct CCommandBreakCharSet {
    char m_aSet[256]; // +0x00
};
extern bool g_bCommandBreakSetInitialized;              // src: server.dll:0x125b2f8
extern CCommandBreakCharSet g_CommandDefaultBreakSet;   // src: server.dll:0x125b0c0
extern void CharacterSetBuild(CCommandBreakCharSet* pSet, const char* pszSetString); // src: server.dll:0xbfd290

class CConVarRefInit {
public:
    explicit CConVarRefInit(const char* pszName);           // src: server.dll:0xbdb030 / client.dll:0xbf9740 (26 B x2)
    void Init(const char* pszName, bool bIgnoreMissing);    // src: server.dll:0xbdbba0

    void* m_pConVar;      // +0x00
    void* m_pConVarState; // +0x08
};
static_assert(sizeof(CConVarRefInit) == 0x10, "CConVarRefInit size");

// ---------------------------------------------------------------------------
// 2. BitBuf reader ops (server.dll:0xbde8c0, 0xbde8f0 / client.dll:0xc08c30, 0xc08c60)
// ---------------------------------------------------------------------------
class CBitBufReadOps {
public:
    void ReadBits(void* pOut, int nBits); // src: server.dll:0xbde6b0
    unsigned int ReadUBitLong(int numbits); // src: public SDK tier1/bitbuf.h bf_read::ReadUBitLong (inline; expanded four times in ReadBits server.dll:0xbde6b0)

    bool ReadBytes(void* pOut, int nBytes); // src: server.dll:0xbde8c0 / client.dll:0xc08c30 (35 B x2)
    float ReadFloat();                      // src: server.dll:0xbde8f0 / client.dll:0xc08c60 (31 B x2)

    const uint32_t* m_pData; // +0x00
    int m_nDataBytes;        // +0x08
    int m_nDataBits;         // +0x0c
    int m_iCurBit;           // +0x10
    bool m_bOverflow;        // +0x14
};
static_assert(offsetof(CBitBufReadOps, m_bOverflow) == 0x14, "CBitBufReadOps::m_bOverflow");

// src: public SDK tier1/bitbuf.h bf_read::ReadUBitLong (the `(2 << (numbits-1)) - 1` mask form: server.dll:0xbde88c..0xbde8a1)
inline unsigned int CBitBufReadOps::ReadUBitLong(int numbits)
{
    if (m_nDataBits - m_iCurBit < numbits) {
        m_iCurBit = m_nDataBits;
        m_bOverflow = true;
        return 0;
    }

    unsigned int iStartBit = m_iCurBit & 31u;
    int iLastBit = m_iCurBit + numbits - 1;
    unsigned int iWordOffset1 = m_iCurBit >> 5;
    unsigned int iWordOffset2 = iLastBit >> 5;
    m_iCurBit += numbits;

    unsigned int bitmask = (2 << (numbits - 1)) - 1;

    unsigned int dw1 = m_pData[iWordOffset1] >> iStartBit;
    unsigned int dw2 = m_pData[iWordOffset2] << (32 - iStartBit);

    return (dw1 | dw2) & bitmask;
}

// ---------------------------------------------------------------------------
// 3. Main-thread allocation scope guard (server.dll:0xbdf7c0 / client.dll:0xc088a0)
// ---------------------------------------------------------------------------
extern int g_nMainThreadAllocScopeDepth; // src: server.dll:0x125b328
extern bool g_bMainThreadAllocEnabled;   // src: server.dll:0x11369d8

class CMainThreadAllocScope {
public:
    CMainThreadAllocScope(); // src: server.dll:0xbdf7c0 / client.dll:0xc088a0 (41 B x2)
};
