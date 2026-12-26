// src: disasm (server.dll:0x91aac0, 86 B)
#include <cstdint>

struct CConVarValue_91aac0 {
    uint64_t m_aVtableAndLinks[10];
    uint32_t m_nFlags;
    float m_flValue;
};
static_assert(__builtin_offsetof(CConVarValue_91aac0, m_flValue) == 0x54, "flValue");

extern CConVarValue_91aac0* g_pFadeLevel0ConVar_91aac0;
extern CConVarValue_91aac0* g_pFadeLevel1ConVar_91aac0;
extern CConVarValue_91aac0* g_pFadeLevelDefaultConVar_91aac0;
extern CConVarValue_91aac0* g_pFadeDurationConVar_91aac0;
extern CConVarValue_91aac0* g_pFadeHoldConVar_91aac0;

struct CFadeHelper_91aac0 {
    static void ApplyEntityEffect(void* pTarget, void* pInstigator, float flHold, float flAlpha, float flDuration);
    static void ApplyLevelEffect(void* pEntity, int32_t nLevel);
};

void CFadeHelper_91aac0::ApplyLevelEffect(void* pEntity, int32_t nLevel) {
    float flAlpha;
    switch (nLevel) {
    case 0:
        flAlpha = g_pFadeLevel0ConVar_91aac0->m_flValue;
        break;
    case 1:
        flAlpha = g_pFadeLevel1ConVar_91aac0->m_flValue;
        break;
    default:
        flAlpha = g_pFadeLevelDefaultConVar_91aac0->m_flValue;
        break;
    }
    ApplyEntityEffect(pEntity, pEntity, g_pFadeHoldConVar_91aac0->m_flValue, flAlpha, g_pFadeDurationConVar_91aac0->m_flValue);
}
