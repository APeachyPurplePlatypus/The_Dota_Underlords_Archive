// Source 2 Panorama style property factory registration TU.
// src: str "C:\buildworker\dac_rel_win64\build\src\panorama\layout\stylepropertyfactory.cpp"
// src: str "panorama::CStylePropertyFactory::CStylePropertyFactory" (client.dll:0xbad1a0)

#include <stdint.h>
#include <stddef.h>
#include "source2/tier1/utlmemory.h"

namespace panorama {

// src: client.dll:0xbad490 (1-byte style property ID symbol constructor)
class CStyleSymbol {
public:
    CStyleSymbol(const char* pszName);
    uint8_t m_id; // src: guess: style property index (0xff = invalid)
};

class CStylePropertyFactory;

// src: client.dll:0xbad1e4 (stride 0x108 in g_rgStyleProperties at 0x1124260; 256-byte name + factory pointer)
struct StylePropertyRegistration_t {
    char m_szName[256];               // src: guess: 256-byte property name buffer (0x00..0xff)
    CStylePropertyFactory* m_pFactory; // src: client.dll:0xbad1eb (+0x100)
};
static_assert(sizeof(StylePropertyRegistration_t) == 0x108, "StylePropertyRegistration_t size");

// src: client.dll:0x1124260 (.data)
extern StylePropertyRegistration_t g_rgStyleProperties[];

// src: str "panorama::CStylePropertyFactory::CStylePropertyFactory" (client.dll:0xbad1a0)
class CStylePropertyFactory {
public:
    CStylePropertyFactory(const char* pszName, void* pfnCreate, void* pfnParse,
                          void* pfnLerp, void* pfnDefault, void* pfnDestroy, bool bInherited);

    uint8_t m_bRegistered;  // 0x00, src: client.dll:0xbad2f3
    bool m_bInherited;      // 0x01, src: client.dll:0xbad2f6
    uint8_t m_nPropID;      // 0x02, src: client.dll:0xbad1b7 / 0xbad2c1
    void* m_pfnCreate;      // 0x08, src: client.dll:0xbad2dc
    void* m_pfnParse;       // 0x10, src: client.dll:0xbad2e4
    void* m_pfnLerp;        // 0x18, src: client.dll:0xbad2b5
    void* m_pfnDefault;     // 0x20, src: client.dll:0xbad2c4
    void* m_pfnDestroy;     // 0x28, src: client.dll:0xbad2d0
};
static_assert(sizeof(CStylePropertyFactory) == 0x30, "CStylePropertyFactory size");

// src: str "panorama::CStylePropertyFactory::CStylePropertyFactory" (client.dll:0xbad1a0, 365 B)
CStylePropertyFactory::CStylePropertyFactory(const char* pszName, void* pfnCreate, void* pfnParse,
                                             void* pfnLerp, void* pfnDefault, void* pfnDestroy, bool bInherited)
    : m_nPropID(0xff)
{
    CStyleSymbol sym(pszName);
    if (sym.m_id != 0xff && g_rgStyleProperties[sym.m_id].m_pFactory != nullptr) {
        UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\panorama\\layout\\stylepropertyfactory.cpp",
                  0x86,
                  "panorama::CStylePropertyFactory::CStylePropertyFactory",
                  "CStylePropertyFactory:  Factory for '%s' already exists!!!!\n",
                  pszName);
    }
    m_pfnLerp = pfnLerp;
    m_nPropID = sym.m_id;
    m_pfnDefault = pfnDefault;
    m_pfnDestroy = pfnDestroy;
    m_pfnCreate = pfnCreate;
    m_pfnParse = pfnParse;
    m_bRegistered = 0;
    m_bInherited = bInherited;
    g_rgStyleProperties[sym.m_id].m_pFactory = this;
}

} // namespace panorama
