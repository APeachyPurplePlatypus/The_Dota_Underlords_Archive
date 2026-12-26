// src: public/resourcefile/resourcename.h, tier1/resourcename.cpp
//      host.dll:0x29be30 (52B x3 — CResourceName::CResourceName)
// Reconstructed Source 2 Translation Unit: tier1/resourcename.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/resourcename.h"

CResourceName::CResourceName(const char* pszName) // src: host.dll:0x29be30 (52B x3)
    : m_nResourceID(0)
    , m_nExtHash(0) {
    Set(pszName);
}

CResourceName::CResourceName(const char* pszName, ResourceType_t nType) // src: server.dll:0xbcf760 (92 B)
    : m_nResourceID(0)
    , m_nExtHash(0) {
    m_sName.Set(pszName);
    FixupResourceNameWithType(&m_sName, nType, false);
}
