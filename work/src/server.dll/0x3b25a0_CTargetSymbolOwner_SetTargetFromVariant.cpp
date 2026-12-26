// src: disasm (server.dll:0x3b25a0, 129 B)
#include <cstdint>

struct CUtlSymbolLarge_3b25a0 {
    const char* m_pString;
};

struct CScriptVariant_3b25a0 {
    const char* m_pszValue;
    uint16_t m_nType;

    void ToString(char* pBuf, int32_t nBufSize) const;
};

struct CEntitySystem_3b25a0 {
    CUtlSymbolLarge_3b25a0 AllocSymbol(const char* pszName);
};

extern CEntitySystem_3b25a0* g_pEntitySystem_3b25a0;
extern char g_szVariantScratch_3b25a0[512];

class CTargetSymbolOwner_3b25a0 {
public:
    uint64_t m_aPreFields[0x8f];
    CUtlSymbolLarge_3b25a0 m_symTargetA;
    uint64_t m_aMidFields[0x1c];
    CUtlSymbolLarge_3b25a0 m_symTargetB;

    void SetTargetFromVariant(void* pUnused1, void* pUnused2, void* pUnused3, const CScriptVariant_3b25a0* pVar);
};
static_assert(__builtin_offsetof(CTargetSymbolOwner_3b25a0, m_symTargetA) == 0x478, "symA");
static_assert(__builtin_offsetof(CTargetSymbolOwner_3b25a0, m_symTargetB) == 0x560, "symB");

void CTargetSymbolOwner_3b25a0::SetTargetFromVariant(void* pUnused1, void* pUnused2, void* pUnused3, const CScriptVariant_3b25a0* pVar) {
    (void)pUnused1;
    (void)pUnused2;
    (void)pUnused3;
    const char* pszName;
    if (pVar->m_nType == 0x1e) {
        pszName = pVar->m_pszValue;
    } else if (pVar->m_nType == 2) {
        pszName = pVar->m_pszValue ? pVar->m_pszValue : "";
    } else {
        pVar->ToString(g_szVariantScratch_3b25a0, 512);
        pszName = g_szVariantScratch_3b25a0;
    }
    CUtlSymbolLarge_3b25a0 sym = g_pEntitySystem_3b25a0->AllocSymbol(pszName);
    m_symTargetB = sym;
    m_symTargetA = sym;
}
