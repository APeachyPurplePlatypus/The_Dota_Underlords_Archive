// src: disasm (server.dll:0x91ab20, 81 B)
#include <cstdint>

struct CConVarValue_91ab20 {
    uint64_t m_aVtableAndLinks[10];
    uint32_t m_nFlags;
    float m_flValue;
};
static_assert(__builtin_offsetof(CConVarValue_91ab20, m_flValue) == 0x54, "flValue");

extern CConVarValue_91ab20* g_pFadeDurationConVar_91ab20;
extern CConVarValue_91ab20* g_pFadeHoldConVar_91ab20;

extern void ApplyEntityEffect_91ab20(void* pTarget, void* pInstigator, float flHold, float flAlpha, float flDuration);

void ApplyPercentEffect_91ab20(void* pEntity, int32_t nPercent) {
    float flAlpha = static_cast<float>(nPercent) * 0.01f;
    if (flAlpha < 0.0f) {
        flAlpha = 0.0f;
    } else if (flAlpha > 1.0f) {
        flAlpha = 1.0f;
    }
    ApplyEntityEffect_91ab20(pEntity, pEntity, g_pFadeHoldConVar_91ab20->m_flValue, flAlpha, g_pFadeDurationConVar_91ab20->m_flValue);
}
