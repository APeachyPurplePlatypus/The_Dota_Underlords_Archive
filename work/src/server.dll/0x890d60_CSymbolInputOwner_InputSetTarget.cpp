// src: disasm (server.dll:0x890d60, 121 B)
#include <cstdint>

struct CUtlSymbolLarge_890d60 {
    const char* m_pString;
    CUtlSymbolLarge_890d60() {}
};

struct CScriptVariant_890d60 {
    const char* m_pszValue;
    uint16_t m_nType;

    void ToString(char* pBuf, int32_t nBufSize) const;
};

struct CEntityInput_890d60 {
    uint64_t m_aInputFields[2];
    CScriptVariant_890d60 m_Value;
};
static_assert(__builtin_offsetof(CEntityInput_890d60, m_Value) == 0x10, "val");

struct CEntitySystem_890d60 {
    CUtlSymbolLarge_890d60 AllocSymbol(const char* pszName);
};

extern CEntitySystem_890d60* g_pEntitySystem_890d60;
extern char g_szVariantScratch_890d60[512];

class CSymbolInputOwner_890d60 {
public:
    uint64_t m_aOwnerFields[0x89];
    CUtlSymbolLarge_890d60 m_symTarget;

    void InputSetTarget(const CEntityInput_890d60* pInput);
};
static_assert(__builtin_offsetof(CSymbolInputOwner_890d60, m_symTarget) == 0x448, "sym");

void CSymbolInputOwner_890d60::InputSetTarget(const CEntityInput_890d60* pInput) {
    const char* pszName;
    if (pInput->m_Value.m_nType == 0x1e) {
        pszName = pInput->m_Value.m_pszValue;
    } else if (pInput->m_Value.m_nType == 2) {
        pszName = pInput->m_Value.m_pszValue ? pInput->m_Value.m_pszValue : "";
    } else {
        pInput->m_Value.ToString(g_szVariantScratch_890d60, 512);
        pszName = g_szVariantScratch_890d60;
    }
    CUtlSymbolLarge_890d60 sym = g_pEntitySystem_890d60->AllocSymbol(pszName);
    m_symTarget = sym;
}
