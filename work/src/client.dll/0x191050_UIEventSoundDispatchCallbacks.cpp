// src: RTTI (.?AV?$_Func_impl_no_alloc@V<lambda_...>@@X$$V@std@@),
//      str ("DAC_UI.AvatarActivation", "UL_UI.Loadout_Panel_Activate",
//           "UL_UI.Loadout_Panel_Rollover", "#DAC_Reward_Tooltip_Body")
// Panorama UI std::function<void()> panel event callbacks that play a UI sound
// and tail-dispatch a Panorama UI event (client.dll:0x191050, 0x1915c0, 0x191680, 0x1918c0).

#include <functional>

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuisoundsystem.h"
#include "source2/client_panorama_uievent_factories_ext.h"
#include "source2/econ_item_def.h"

panorama::CUIPanelEvent3<const char*, const char*, const char*>*
CreateUIEvent_UIShowTitleTextTooltipStyled(
    panorama::IUIPanelClient* pTarget,
    const char* pszTitle,
    const char* pszBody,
    const char* pszStyle); // src: client.dll:0x13b990

static inline item_definition_index_t GetItemDefIndex(const CEconItemDefinition* pItemDef) {
    item_definition_index_t nDefIndex;
    nDefIndex.m_nValue = pItemDef->m_nDefIndex;
    return nDefIndex;
}

// src: guess - builds std::function<void()> callback for client.dll:0x191050
std::function<void()> MakeAvatarSpectatePlayerCallback(
    panorama::IUIPanelClient* pTarget,
    PlayerSlot_t nPlayerSlot)
{
    return [pTarget, nPlayerSlot]() {
        panorama::UIEngine()->UISoundSystem()->PlaySound("DAC_UI.AvatarActivation", 2, 1.0f, 0.5f, 1.0f);
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACSpectatePlayer(pTarget, nPlayerSlot));
    };
}

// src: guess - builds std::function<void()> callback for client.dll:0x1915c0
std::function<void()> MakeEquipLoadoutItemCallback(
    panorama::IUIPanelClient* pTarget,
    item_definition_index_t nDefIndex)
{
    return [pTarget, nDefIndex]() {
        panorama::UIEngine()->UISoundSystem()->PlaySound("UL_UI.Loadout_Panel_Activate", 2, 1.0f, 0.5f, 1.0f);
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACEquipLoadoutItem(pTarget, nDefIndex));
    };
}

// src: guess - builds std::function<void()> callback for client.dll:0x191680
std::function<void()> MakePreviewLoadoutItemCallback(
    panorama::IUIPanelClient* pTarget,
    const CEconItemDefinition* pItemDef)
{
    return [pTarget, pItemDef]() {
        panorama::UIEngine()->UISoundSystem()->PlaySound("UL_UI.Loadout_Panel_Activate", 2, 1.0f, 0.5f, 1.0f);
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACPreviewLoadoutItem(pTarget, GetItemDefIndex(pItemDef)));
    };
}

// src: guess - builds std::function<void()> callback for client.dll:0x1918c0
std::function<void()> MakeLoadoutRewardTooltipCallback(
    panorama::IUIPanelClient* pTarget,
    const char* pszTitle,
    const char* pszStyle)
{
    return [pTarget, pszTitle, pszStyle]() {
        panorama::UIEngine()->UISoundSystem()->PlaySound("UL_UI.Loadout_Panel_Rollover", 2, 1.0f, 0.5f, 1.0f);
        panorama::UIEngine()->DispatchEvent(
            CreateUIEvent_UIShowTitleTextTooltipStyled(pTarget, pszTitle, "#DAC_Reward_Tooltip_Body", pszStyle));
    };
}
