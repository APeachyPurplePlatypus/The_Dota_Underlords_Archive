#pragma once
// src: RTTI (.?AVCEconTool_SocketHammer@@, .?AVIEconTool@@ in client.dll:0x8de8a0)
//      str "usage" @ 0xeaece8, "safe" @ 0xeaeda4
// Canonical Source 2 CEconTool_SocketHammer header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

struct CSocketHammerKVSymbol {
    uint32_t m_nId;
    explicit CSocketHammerKVSymbol(const char* pszName); // src: client.dll:0xbfc660
};
static_assert(sizeof(CSocketHammerKVSymbol) == 4, "CSocketHammerKVSymbol size");

struct CSocketHammerKV {
    CSocketHammerKV* FindKey(uint32_t nSymId); // src: client.dll:0xbfd270
    int32_t GetInt(const char* pszKey, int32_t nDefault); // src: client.dll:0xbfd8d0
};

struct CSocketHammerErrorVec {
    int32_t m_nCount; // +0x00
};

class CEconToolSocketHammerBase {
public:
    uint8_t m_Opaque00[0x48]; // +0x00..+0x48 // RULE-EXCEPTION: filler-member, opaque IEconTool base fields before m_bSafe (+0x48)

    bool BInitFromKVBase(CSocketHammerKV* pKV, CSocketHammerErrorVec* pErrors); // src: client.dll:0x91a040
};
static_assert(sizeof(CEconToolSocketHammerBase) == 0x48, "CEconToolSocketHammerBase size");

class CEconTool_SocketHammer : public CEconToolSocketHammerBase {
public:
    bool m_bSafe; // +0x48

    bool BInitFromKV(CSocketHammerKV* pKV, CSocketHammerErrorVec* pErrors); // src: client.dll:0x8de8a0
};
static_assert(offsetof(CEconTool_SocketHammer, m_bSafe) == 0x48, "CEconTool_SocketHammer::m_bSafe");
