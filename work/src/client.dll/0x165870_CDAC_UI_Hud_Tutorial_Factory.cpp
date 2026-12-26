// src: RTTI CDAC_UI_Hud_Tutorial, inlined constructor in client.dll:0x165870.
#define SOURCE2_NO_GLOBAL_DELETE
#define PANORAMA_GAME_INLINE_NEW
#include "source2/tier0_memalloc.h"
#include "include/cdac_ui_hud_tutorial.h"

using namespace panorama;

inline CDAC_UI_Hud_Tutorial::CDAC_UI_Hud_Tutorial(CPanel2D* pParent, const char* pszID)
    : CUI_Root(pParent, pszID),
      m_ForceStateCommand(this, "dac_tutorial_force_state_by_name", &CDAC_UI_Hud_Tutorial::ForceStateByName,
                          "Force the tutorial into a specific state by name."),
      m_pCurrentState(nullptr), m_pNextState(nullptr), m_nCharacterBytes(0), m_pNextCharacter(nullptr),
      m_flLastUpdate(0), m_flLastCharacterTime(0), m_flLastTextUpdate(0), m_flTextDuration(0),
      m_flCharacterInterval(0.16), m_bAnimateText(true)
{
    RegisterEvents();
}

// src: guess - Panorama panel factory for the tutorial HUD.
IUIPanelClient* CreatePanel_CDAC_UI_Hud_Tutorial(const char* pszID, IUIPanel* pParent)
{
    return new CDAC_UI_Hud_Tutorial(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pszID);
}
