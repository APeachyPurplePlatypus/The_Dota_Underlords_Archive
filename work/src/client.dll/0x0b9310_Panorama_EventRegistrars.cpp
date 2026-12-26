// src: str (DACShowHeropedia*, DACShowCreditsPage, DACShowChallengeWorldMapPage, DACShowAchievementsPage,
//           DACShowZooPage, DACShowUnderlordsPage, DACShowSettingsPage, DACShowRewardsBattlePassPage*,
//           DACShowProfilePage)
//      client.dll:0x0b9310..0x0b9630 (11) & 0x0e87b0..0x0e8940 (6)
// Reconstructed Panorama UI page-navigation event handler registrars.

#include "../../include/source2/client_panorama_event_registrars.h"

static inline void RegisterPanoramaPageEvent(void* pObj, const CUIEventType& eventType, void (*pfnCallback)()) {
    if (g_pPanoramaRegistrarUIEngine) {
        CPanoramaEventDelegate del;
        del.m_pObject = pObj;
        del.m_pfnCallback = pfnCallback;
        CUIEventType copyType = eventType;
        g_pPanoramaRegistrarUIEngine->RegisterEventHandler(copyType, del);
    }
}

void RegisterHandler_DACShowHeropediaHowToPlay(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowHeropediaHowToPlay, &OnEvent_DACShowHeropediaHowToPlay);
}

void RegisterHandler_DACShowHeropediaSeasonPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowHeropediaSeasonPage, &OnEvent_DACShowHeropediaSeasonPage);
}

void RegisterHandler_DACShowHeropediaCreepsPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowHeropediaCreepsPage, &OnEvent_DACShowHeropediaCreepsPage);
}

void RegisterHandler_DACShowHeropediaItemsPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowHeropediaItemsPage, &OnEvent_DACShowHeropediaItemsPage);
}

void RegisterHandler_DACShowHeropediaSynergiesPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowHeropediaSynergiesPage, &OnEvent_DACShowHeropediaSynergiesPage);
}

void RegisterHandler_DACShowHeropediaUnderlordsPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowHeropediaUnderlordsPage, &OnEvent_DACShowHeropediaUnderlordsPage);
}

void RegisterHandler_DACShowHeropediaHeroesPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowHeropediaHeroesPage, &OnEvent_DACShowHeropediaHeroesPage);
}

void RegisterHandler_DACShowHeropediaPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowHeropediaPage, &OnEvent_DACShowHeropediaPage);
}

void RegisterHandler_DACShowCreditsPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowCreditsPage, &OnEvent_DACShowCreditsPage);
}

void RegisterHandler_DACShowChallengeWorldMapPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowChallengeWorldMapPage, &OnEvent_DACShowChallengeWorldMapPage);
}

void RegisterHandler_DACShowAchievementsPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowAchievementsPage, &OnEvent_DACShowAchievementsPage);
}

void RegisterHandler_DACShowZooPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowZooPage, &OnEvent_DACShowZooPage);
}

void RegisterHandler_DACShowUnderlordsPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowUnderlordsPage, &OnEvent_DACShowUnderlordsPage);
}

void RegisterHandler_DACShowSettingsPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowSettingsPage, &OnEvent_DACShowSettingsPage);
}

void RegisterHandler_DACShowRewardsBattlePassPage_OpenPurchase(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowRewardsBattlePassPage_OpenPurchase, &OnEvent_DACShowRewardsBattlePassPage_OpenPurchase);
}

void RegisterHandler_DACShowRewardsBattlePassPage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowRewardsBattlePassPage, &OnEvent_DACShowRewardsBattlePassPage);
}

void RegisterHandler_DACShowProfilePage(void* pObj) {
    RegisterPanoramaPageEvent(pObj, g_EventType_DACShowProfilePage, &OnEvent_DACShowProfilePage);
}
