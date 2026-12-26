#pragma once
// src: str "panorama::CStylePropertyFactory::CStylePropertyFactory" (client.dll:0xbad1a0)
// src: str "C:\buildworker\dac_rel_win64\build\src\panorama\layout\stylepropertyfactory.cpp"
// Declaration of the panorama style property factory as defined (and matched) in
// work/src/tus/stylepropertyfactory.cpp; the constructor signature is that TU's.

#include <stdint.h>

namespace panorama {

class CStylePropertyFactory {
public:
    CStylePropertyFactory(const char* pszName, void* pfnCreate, void* pfnParse,
                          void* pfnLerp, void* pfnDefault, void* pfnDestroy, bool bInherited); // src: client.dll:0xbad1a0

    uint8_t m_bRegistered;  // +0x00
    bool m_bInherited;      // +0x01
    uint8_t m_nPropID;      // +0x02
    void* m_pfnCreate;      // +0x08
    void* m_pfnParse;       // +0x10
    void* m_pfnLerp;        // +0x18
    void* m_pfnDefault;     // +0x20
    void* m_pfnDestroy;     // +0x28
};
static_assert(sizeof(CStylePropertyFactory) == 0x30, "CStylePropertyFactory size");

} // namespace panorama
