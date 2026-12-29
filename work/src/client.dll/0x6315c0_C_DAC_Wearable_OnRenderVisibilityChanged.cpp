// src: RTTI - C_DAC_Wearable, client.dll:0x6315c0
// src: guess - OnRenderVisibilityChanged schedules client thinking when the first view changes visibility.
#include "source2/client_dac_wearable.h"

constexpr float CLIENT_THINK_ALWAYS = -1293.0f; // Source SDK iclientthinkable.h

static bool IsVisibleInFirstView(const CRenderComponent* render) {
    if (render)
        return render->m_bEnableRendering ? (render->m_nSplitscreenFlags & 1u) != 0 : false;
    return false;
}

void C_DAC_Wearable::OnRenderVisibilityChanged() {
    const bool wasVisible = IsVisibleInFirstView(m_pRenderComponent);
    BasePostRenderUpdate();

    if (wasVisible != IsVisibleInFirstView(m_pRenderComponent)) {
        g_DacWearableThinkList.SetNextClientThink(
            GetEntityHandle(), 0, &DacWearable_ClientThinkThunk, CLIENT_THINK_ALWAYS);
    }

    UpdateWearableVisibility();
}
