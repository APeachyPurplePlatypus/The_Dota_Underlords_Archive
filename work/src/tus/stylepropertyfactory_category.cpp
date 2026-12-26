// Source 2 Panorama style property factory category-overload registration TU.
// src: str "C:\buildworker\dac_rel_win64\build\src\panorama\layout\stylepropertyfactory.cpp"
// src: str "panorama::CStylePropertyFactory::CStylePropertyFactory" (client.dll:0xbad310, 372 B)
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`;
//                   reads tier1/utlmemory.h read-only).

#include <stdint.h>
#include <stddef.h>
#include "source2/tier1/utlmemory.h"

namespace panorama {

// src: client.dll:0xbad490 (1-byte style property ID symbol constructor)
class CStyleSymbol {
public:
    CStyleSymbol(const char* pszName);
    uint8_t m_id; // src: client.dll:0xbad340 (0xff = invalid)
};

class CStylePropertyFactory;

typedef void (*StylePropertyCallback_t)();

// src: client.dll:0xbad349 (stride 0x108 in g_rgStyleProperties at 0x1124260; 256-byte name + factory pointer)
struct StylePropertyRegistration_t {
    char m_szName[256];
    CStylePropertyFactory* m_pFactory; // +0x100
};
static_assert(sizeof(StylePropertyRegistration_t) == 0x108, "StylePropertyRegistration_t size");

// src: client.dll:0x1124260 (.data)
extern StylePropertyRegistration_t g_rgStyleProperties[];

// src: str "panorama::CStylePropertyFactory::CStylePropertyFactory" (client.dll:0xbad310, 372 B)
class CStylePropertyFactory {
public:
    CStylePropertyFactory(
        const uint8_t& nCategory,
        StylePropertyCallback_t pfnCreate,
        StylePropertyCallback_t pfnParse,
        StylePropertyCallback_t pfnLerp,
        StylePropertyCallback_t pfnDefault,
        StylePropertyCallback_t pfnDestroy,
        const char* pszName
    );

    uint8_t m_bRegistered;              // +0x00, src: client.dll:0xbad468
    bool m_bInherited;                  // +0x01, src: client.dll:0xbad468
    uint8_t m_nPropID;                  // +0x02, src: client.dll:0xbad327 / 0xbad42e
    StylePropertyCallback_t m_pfnCreate;  // +0x08, src: client.dll:0xbad451
    StylePropertyCallback_t m_pfnParse;   // +0x10, src: client.dll:0xbad460
    StylePropertyCallback_t m_pfnLerp;    // +0x18, src: client.dll:0xbad439
    StylePropertyCallback_t m_pfnDefault; // +0x20, src: client.dll:0xbad445
    StylePropertyCallback_t m_pfnDestroy; // +0x28, src: client.dll:0xbad464
};
static_assert(sizeof(CStylePropertyFactory) == 0x30, "CStylePropertyFactory size");

// src: str "panorama::CStylePropertyFactory::CStylePropertyFactory" (client.dll:0xbad310, 372 B)
CStylePropertyFactory::CStylePropertyFactory(
    const uint8_t& nCategory,
    StylePropertyCallback_t pfnCreate,
    StylePropertyCallback_t pfnParse,
    StylePropertyCallback_t pfnLerp,
    StylePropertyCallback_t pfnDefault,
    StylePropertyCallback_t pfnDestroy,
    const char* pszName
)
    : m_nPropID(0xff)
{
    CStyleSymbol sym(pszName);
    if (sym.m_id != 0xff && g_rgStyleProperties[sym.m_id].m_pFactory != nullptr) {
        UTL_ERROR(
            "C:\\buildworker\\dac_rel_win64\\build\\src\\panorama\\layout\\stylepropertyfactory.cpp",
            0x9c,
            "panorama::CStylePropertyFactory::CStylePropertyFactory",
            "CStylePropertyFactory:  Factory for '%s' already exists!!!!\n",
            pszName
        );
    }
    m_nPropID = nCategory;
    m_pfnLerp = pfnLerp;
    m_pfnDefault = pfnDefault;
    m_pfnCreate = pfnCreate;
    m_pfnParse = pfnParse;
    m_pfnDestroy = pfnDestroy;
    m_bRegistered = 1;
    m_bInherited = false;
    g_rgStyleProperties[sym.m_id].m_pFactory = this;
}

} // namespace panorama
