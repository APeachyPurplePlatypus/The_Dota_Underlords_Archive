// src: change callback registrations client.dll:0x2fde9a ("OnEffectsChanged"), 0x2fb338 ("OnViewOffsetChanged"), 0x2fe850
//      ("OnViewTargetChanged"), 0x2fefd5 ("OnObserverTargetChanged"); str "spec_target_updated" (client.dll:0xe6b5a8)
#include "../../include/source2/client_entities.h"
#include "../../include/source2/gameeventlistener.h"
#include "../../include/source2/client_wrapped_interpolated_var.h"

// client.dll:0x7c3100 (53 B)
void C_BaseEntity::OnEffectsChanged(void* pContext, const uint32_t& nNewEffects) {
    if (nNewEffects != m_fEffects) {
        SetEffects(nNewEffects);
        OnShadowEffectChanged();
    }
}

// client.dll:0x7dff80 (70 B)
void C_BasePlayer::OnObserverTargetChanged() {
    IGameEvent* pEvent = g_pGameEventManager2->CreateEvent("spec_target_updated");
    if (pEvent)
        g_pGameEventManager2->FireEventClientSide(pEvent);
    NotifyViewModels();
}

// client.dll:0x6022c0 (123 B)
void C_BaseModelEntity::OnViewOffsetChanged() {
    if (m_pViewOffsetInterpolation)
        m_pViewOffsetInterpolation->ApplyLatchSlot(m_pViewOffsetInterpolation->m_Var.GetCurrentInterpSlot());
}

// client.dll:0x7d6280 (120 B)
void C_BaseFlex::OnViewTargetChanged() {
    if (m_pViewTargetInterpolation)
        m_pViewTargetInterpolation->ApplyLatchSlot(m_pViewTargetInterpolation->m_Var.GetCurrentInterpSlot());
}
