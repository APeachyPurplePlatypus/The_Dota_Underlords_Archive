// src: RTTI - C_PointClientUIWorldPanel, slot 226 (client.dll:0x07f400)
#include "source2/client_point_hint_ui.h"
#include "source2/client_render_callbacks.h"
#include "source2/tier1/utldelegate.h"

// src: guess - bind the world panel's render callback when a render component exists.
void C_PointClientUIWorldPanel::RegisterRenderCallback()
{
    CRenderComponent* pRender = GetRenderComponent(this);
    if (!pRender)
        return;

    WorldPanelRenderDelegate callback(this, &C_PointClientUIWorldPanel::OnRender);
    m_hRenderCallback = ::RegisterRenderCallback(pRender, callback, m_WorldPanel.m_hSceneObject.m_pSceneObject);
}
