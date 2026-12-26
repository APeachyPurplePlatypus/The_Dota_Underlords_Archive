#pragma once
// src: RTTI (.?AVCEntityClientsideModelModifier@@ in client.dll:0x8da380)
//      str "replace_animations" @ 0xeaeb20, "portrait_activity" @ 0xeaeb38
// Canonical Source 2 CEntityClientsideModelModifier header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

struct CClientModelModKV {
    int32_t GetInt(const char* pszKey, int32_t nDefault); // src: client.dll:0xbfd8d0
    const char* GetString(const char* pszKey, const char* pszDefault, uint32_t nFlags, void* pUnused); // src: client.dll:0xbfdb60
};

struct CClientModelModSym {
    uint64_t m_nReserved00; // +0x00

    void Set(const char* pszValue); // src: client.dll:0xbf6550
};

class CEntityClientsideModelModifier {
public:
    uint8_t m_Opaque00[0x20];       // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque modifier prefix before m_pKV (+0x20)
    CClientModelModKV* m_pKV;       // +0x20
    uint64_t m_nReserved28;         // +0x28
    bool m_bReplaceAnimations;      // +0x30
    CClientModelModSym m_sActivity; // +0x38

    void InitFromKV(); // src: client.dll:0x8da380
};
static_assert(offsetof(CEntityClientsideModelModifier, m_pKV) == 0x20, "CEntityClientsideModelModifier::m_pKV");
static_assert(offsetof(CEntityClientsideModelModifier, m_bReplaceAnimations) == 0x30, "CEntityClientsideModelModifier::m_bReplaceAnimations");
static_assert(offsetof(CEntityClientsideModelModifier, m_sActivity) == 0x38, "CEntityClientsideModelModifier::m_sActivity");
