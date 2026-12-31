// src: RTTI CDAC_UI_ScenePanel, client.dll:0x1efdf0 (slot 86).
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/interfaces/iscenesystem.h"
#include "source2/panorama/iuiengine.h"
#include "source2/tier1/convar.h"
#include "source2/entity_handle_parts.h"
#include "source2/tier1/utlmemory_external.h"

// src: str DACScenePanelSpawnGroupLoaded, factory at 0x1d4b50.
class DACScenePanelSpawnGroupLoaded {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int nGroup);
};

extern ConVarRef g_ImmediateSceneDisplay; // src: guess - state at client.dll:0x114c9c8
extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040

// src: guess - collect the panel's spawn group handles, then notify the panel and UI.
bool CDAC_UI_ScenePanel::OnSpawnGroupLoaded(unsigned int nGroup)
{
    CUtlVector<CEntityHandle> entities;
    unsigned int nPanelGroup = m_nField38;
    for (auto* p = g_pGameEntitySystem->m_EntityList.m_pFirstActiveEntity; p; p = p->m_pNext) {
        // Identity +0x34 is compared with the panel's spawn group handle.
        if (nPanelGroup == p->m_nFlagsHigh) {
            int entry = EntityHandleEntryIndex(CEntityHandle(p->m_EHandle));
            int serial = int(p->m_EHandle >> CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) - int(p->m_flags & 1);
            UtlVectorAddToTail(entities, CEntityHandle((uint32_t(serial) << CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) | entry));
        }
    }

    if (nGroup == m_nField38) {
        OnSceneLoaded();
        m_nField34 = !g_ImmediateSceneDisplay.GetBool() && m_bHoldFrameInLowQuality
            ? g_pSceneSystem->GetSceneFrameCounter() + 1 : -1;
        if (auto* engine = g_pUIEngine)
            engine->DispatchEvent(DACScenePanelSpawnGroupLoaded::MakeEvent(this, nGroup));
    }
    return true;
}
