// src: str ("DACItemSlotDigitalNavigateHover" @ 0xd2f230, "DACItemSlotDigitalNavigateStart" @ 0xd2f300, "DACItemSlotDigitalNavigateCancel" @ 0xd2f278, "DACItemSlotDigitalNavigateSelect" @ 0xd2f250, "DACTutorialRerollShop" @ 0xd2eea8, "DACTutorialFinished" @ 0xd2ee90, ... (11 events))
//      client.dll:0x162380..0x16dc40 (11 x 172 B)
// Reconstructed Panorama UI ItemSlot Navigation, Tutorial, and ItemChoice/Mulligan zero-argument event string parsers.

#include "../../include/source2/client_panorama_tutorial_item_choice_event_parsers.h"

panorama::IUIEvent* ParseUIEvent_DACItemSlotDigitalNavigateHover(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACItemSlotDigitalNavigateHover(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACItemSlotDigitalNavigateStart(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACItemSlotDigitalNavigateStart(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACItemSlotDigitalNavigateCancel(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACItemSlotDigitalNavigateCancel(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACItemSlotDigitalNavigateSelect(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACItemSlotDigitalNavigateSelect(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACTutorialRerollShop(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACTutorialRerollShop(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACTutorialFinished(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACTutorialFinished(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACTutorialAdvanceCombat(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACTutorialAdvanceCombat(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACToggleItemChoiceVisibility(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACToggleItemChoiceVisibility(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACItemMulligan(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACItemMulligan(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACDebugToggleItemChoiceRewardPicker(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACDebugToggleItemChoiceRewardPicker(pClient);
}

panorama::IUIEvent* ParseUIEvent_DACItemSelectAcceptChoices(panorama::IUIPanel* pPanel, const char* pszArgs, const char** ppszEnd) {
    if (!ParsePanoramaEventCloseParen(pszArgs)) {
        return nullptr;
    }
    *ppszEnd = pszArgs;
    panorama::IUIPanelClient* pClient = pPanel ? pPanel->ClientPtr() : nullptr;
    return CreateUIEvent_DACItemSelectAcceptChoices(pClient);
}
