// src: RTTI CDAC_Modifier_Wisp_Relocate_Return (CDAC_Modifier vtable slot 67, +0x218);
//      str "Hero_Wisp.ReturnCounter", "Hero_Wisp.Return.Target"; fields from OnCreated server.dll:0x1558a0
//      (str "return_time", "particles/units/heroes/hero_wisp/wisp_relocate_timer.vpcf").
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w189_dac_modifier_calls.h"

// ---- CDAC_Modifier_Wisp_Relocate_Return (server.dll:0x155e70, 395 B) ----
class CDAC_Modifier_Wisp_Relocate_Return : public CDAC_Modifier {
public:
    void FUN_155e70(); // vtable slot 67 (+0x218), the hook OnCreated arms with m_flThinkInterval = 1.0f

    Vector m_vecReturnPosition; // +0x840 guess: parent abs origin saved by OnCreated, control point 0 of "wisp_relocate_marker.vpcf"
    float m_flReturnTime;       // +0x84c ("return_time")
    int32_t m_nTimerParticle;   // +0x850 guess: index of "wisp_relocate_timer.vpcf" (created in OnCreated)
};
static_assert(offsetof(CDAC_Modifier_Wisp_Relocate_Return, m_flReturnTime) == 0x84c, "m_flReturnTime");
static_assert(offsetof(CDAC_Modifier_Wisp_Relocate_Return, m_nTimerParticle) == 0x850, "m_nTimerParticle");

void CDAC_Modifier_Wisp_Relocate_Return::FUN_155e70()
{
    m_flReturnTime -= 1.0f;
    if (m_flReturnTime >= 1.0f)
    {
        Vector vecTimer;
        vecTimer.x = m_flReturnTime > 9.0f;
        vecTimer.y = fmodf(m_flReturnTime, 10.0f);
        vecTimer.z = 0.0f;
        FUN_723500(g_pDACParticleManager, m_nTimerParticle, 1, &vecTimer);
        DACGameRules()->FUN_1b4380(GetModifierParent(this), true, "Hero_Wisp.ReturnCounter", nullptr, false);
    }
    else
    {
        DACGameRules()->FUN_1b4380(GetModifierParent(this), true, "Hero_Wisp.Return.Target", nullptr, false);
        FUN_2a2d00(this, false);
    }
}
