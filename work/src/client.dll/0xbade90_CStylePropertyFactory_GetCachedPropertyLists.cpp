// src: str "C:\buildworker\dac_rel_win64\build\src\panorama\layout\stylepropertyfactory.cpp";
//      client.dll:0xbade90 (400 B, 4ch) & client.dll:0xbae020 (400 B, 4ch);
//      globals 0x1124240, 0x1124208 (atexit dtors 0xc87090, 0xc87110), 0x1124260 (g_rgStyleProperties), 0x112c558.
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

namespace panorama {

typedef uint8_t CStyleSymbol;
static_assert(sizeof(CStyleSymbol) == 1, "CStyleSymbol size");

class CStylePropertyFactory;

struct StylePropertyRegistration_t {
    char m_szName[256];
    CStylePropertyFactory* m_pFactory; // +0x100
};
static_assert(sizeof(StylePropertyRegistration_t) == 0x108, "StylePropertyRegistration_t size");

class CStylePropertyFactory {
public:
    // src: guess - lazy-cached lists of non-shorthand (0xbade90) and inherited (0xbae020) style property symbols
    static const CUtlVector<CStyleSymbol>& GetStandardStyleProperties();
    static const CUtlVector<CStyleSymbol>& GetInheritedStyleProperties();
    static void RegisterFactoryCount(int n);

    uint8_t m_bShorthand;  // +0x00
    bool m_bInherited;     // +0x01
    CStyleSymbol m_symProp; // +0x02
    void* m_pfnCreate;     // +0x08
    void* m_pfnParse;      // +0x10
    void* m_pfnLerp;       // +0x18
    void* m_pfnDefault;    // +0x20
    void* m_pfnDestroy;    // +0x28
};
static_assert(sizeof(CStylePropertyFactory) == 0x30, "CStylePropertyFactory size");

static StylePropertyRegistration_t s_rgStyleProperties[127];
static int s_nStyleProperties;
void CStylePropertyFactory::RegisterFactoryCount(int n) { s_nStyleProperties = n; }

static CUtlVector<CStyleSymbol> s_vecStandardStyleProperties;
static CUtlVector<CStyleSymbol> s_vecInheritedStyleProperties;

// src: guess - client.dll:0xbade90 (400 B, 4ch)
const CUtlVector<CStyleSymbol>& CStylePropertyFactory::GetStandardStyleProperties() {
    if (s_vecStandardStyleProperties.Count() == 0) {
        for (int i = 0; i < s_nStyleProperties; ++i) {
            CStylePropertyFactory* pFactory = s_rgStyleProperties[i].m_pFactory;
            if (!pFactory->m_bShorthand) {
                s_vecStandardStyleProperties.AddToTail(pFactory->m_symProp);
            }
        }
    }
    return s_vecStandardStyleProperties;
}

// src: guess - client.dll:0xbae020 (400 B, 4ch)
const CUtlVector<CStyleSymbol>& CStylePropertyFactory::GetInheritedStyleProperties() {
    if (s_vecInheritedStyleProperties.Count() == 0) {
        for (int i = 0; i < s_nStyleProperties; ++i) {
            CStylePropertyFactory* pFactory = s_rgStyleProperties[i].m_pFactory;
            if (pFactory->m_bInherited) {
                s_vecInheritedStyleProperties.AddToTail(pFactory->m_symProp);
            }
        }
    }
    return s_vecInheritedStyleProperties;
}

} // namespace panorama
