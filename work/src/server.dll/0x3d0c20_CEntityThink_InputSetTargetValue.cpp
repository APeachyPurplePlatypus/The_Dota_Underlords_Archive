// src: disasm (server.dll:0x3d0c20, 150 B)
#include <cstdint>

struct CVariant_3d0c20 {
    uint64_t m_aVariantFields[2];
    union {
        float m_flVal;
        double m_dblVal;
    };
    uint16_t m_nType;
};
static_assert(__builtin_offsetof(CVariant_3d0c20, m_flVal) == 0x10, "val");
static_assert(__builtin_offsetof(CVariant_3d0c20, m_nType) == 0x18, "type");

struct CGlobalVars_3d0c20 {
    uint32_t m_aPreTime[4];
    float m_flCurTime;
    uint32_t m_aPostTime[5];
    void (*m_pfnValidate)(int32_t);
    bool m_bInSimulation;
    bool m_bTimeValid;
};
static_assert(__builtin_offsetof(CGlobalVars_3d0c20, m_flCurTime) == 0x10, "time");
static_assert(__builtin_offsetof(CGlobalVars_3d0c20, m_pfnValidate) == 0x28, "validate");
static_assert(__builtin_offsetof(CGlobalVars_3d0c20, m_bInSimulation) == 0x30, "insim");
static_assert(__builtin_offsetof(CGlobalVars_3d0c20, m_bTimeValid) == 0x31, "valid");

extern CGlobalVars_3d0c20* g_pGlobals_3d0c20;

class CEntityThink_3d0c20 {
public:
    uint32_t m_aEntityFields[0x117];
    float m_flTargetValue;

    void ThinkCallback();
    void SetContextThink(void (CEntityThink_3d0c20::*pfnThink)(), float flNextTime, uint32_t nContextHash, const char* pszContext);
    void InputSetTargetValue(const CVariant_3d0c20* pInput);
};
static_assert(__builtin_offsetof(CEntityThink_3d0c20, m_flTargetValue) == 0x45c, "target");

void CEntityThink_3d0c20::InputSetTargetValue(const CVariant_3d0c20* pInput) {
    float flVal = (pInput->m_nType == 0x22) ? static_cast<float>(pInput->m_dblVal) : pInput->m_flVal;
    CGlobalVars_3d0c20* pGlobals = g_pGlobals_3d0c20;
    m_flTargetValue = flVal;
    float flCurTime;
    if (!pGlobals) {
        flCurTime = 0.0f;
    } else {
        if (!pGlobals->m_bTimeValid && !pGlobals->m_bInSimulation && pGlobals->m_pfnValidate) {
            pGlobals->m_pfnValidate(1);
        }
        flCurTime = pGlobals->m_flCurTime;
    }
    SetContextThink(&CEntityThink_3d0c20::ThinkCallback, static_cast<float>(static_cast<double>(flCurTime) + 0.1), 0xb4436b99u, nullptr);
}
