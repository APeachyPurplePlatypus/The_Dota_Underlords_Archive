#pragma once
// src: str ("DACShowHeropediaHowToPlay" @ 0x5ad2, "DACShowHeropediaSeasonPage" @ 0x5a52,
//           "DACShowHeropediaCreepsPage" @ 0x59d2, "DACShowHeropediaItemsPage" @ 0x5952,
//           "DACShowHeropediaSynergiesPage" @ 0x58d2, "DACShowHeropediaUnderlordsPage" @ 0x5852,
//           "DACShowHeropediaHeroesPage" @ 0x57d2, "DACShowHeropediaPage" @ 0x5752,
//           "DACShowCreditsPage" @ 0x5682, "DACShowChallengeWorldMapPage" @ 0x4a52,
//           "DACShowAchievementsPage" @ 0x3b72, "DACShowZooPage" @ 0x93d2,
//           "DACShowUnderlordsPage" @ 0x9222, "DACShowSettingsPage" @ 0x9112,
//           "DACShowRewardsBattlePassPage_OpenPurchase" @ 0x9012,
//           "DACShowRewardsBattlePassPage" @ 0x8f92, "DACShowProfilePage" @ 0x8c82)
//      client.dll:0x0b9310..0x0b9630 (11) & 0x0e87b0..0x0e8940 (6)
// Canonical Panorama UI page-navigation event handler registrars (reads panorama_event.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama_event.h"

struct CPanoramaEventDelegate {
    void* m_pObject;
    void (*m_pfnCallback)();
};
static_assert(sizeof(CPanoramaEventDelegate) == 0x10, "CPanoramaEventDelegate size");

// LEGACY stand-in (work/notes/legacy-header-users.md): slot 45 is panorama::IUIEngine::RegisterForUnhandledEvent
// (CPanoramaSymbol symEvent, CUtlAbstractDelegate del), both by value; the callers here pass CUIEventType globals, so
// the canonical declaration cannot be used until CUIEventType is unified with CPanoramaSymbol.  The 36 slots it used to
// inherit from the old 36-slot panorama_event.h IUIEngine are spelled out here so the offsets stay put.
class IPanoramaUIEngineRegistrar {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44();
    virtual void RegisterEventHandler(const CUIEventType& eventType, const CPanoramaEventDelegate& del); // slot 45 (+0x168) = IUIEngine::RegisterForUnhandledEvent
};

extern IPanoramaUIEngineRegistrar* g_pPanoramaRegistrarUIEngine; // src: client.dll:0x1121670

extern CUIEventType g_EventType_DACShowHeropediaHowToPlay;                 // src: client.dll:0x10a8680
extern CUIEventType g_EventType_DACShowHeropediaSeasonPage;                // src: client.dll:0x10a867c
extern CUIEventType g_EventType_DACShowHeropediaCreepsPage;                // src: client.dll:0x10a8678
extern CUIEventType g_EventType_DACShowHeropediaItemsPage;                 // src: client.dll:0x10a8674
extern CUIEventType g_EventType_DACShowHeropediaSynergiesPage;             // src: client.dll:0x10a8670
extern CUIEventType g_EventType_DACShowHeropediaUnderlordsPage;            // src: client.dll:0x10a866c
extern CUIEventType g_EventType_DACShowHeropediaHeroesPage;                // src: client.dll:0x10a8668
extern CUIEventType g_EventType_DACShowHeropediaPage;                      // src: client.dll:0x10a8664
extern CUIEventType g_EventType_DACShowCreditsPage;                        // src: client.dll:0x10a865c
extern CUIEventType g_EventType_DACShowChallengeWorldMapPage;              // src: client.dll:0x10a8654
extern CUIEventType g_EventType_DACShowAchievementsPage;                   // src: client.dll:0x10a85c8
extern CUIEventType g_EventType_DACShowZooPage;                            // src: client.dll:0x10a8848
extern CUIEventType g_EventType_DACShowUnderlordsPage;                     // src: client.dll:0x10a8838
extern CUIEventType g_EventType_DACShowSettingsPage;                       // src: client.dll:0x10a8830
extern CUIEventType g_EventType_DACShowRewardsBattlePassPage_OpenPurchase; // src: client.dll:0x10a8860
extern CUIEventType g_EventType_DACShowRewardsBattlePassPage;              // src: client.dll:0x10a8828
extern CUIEventType g_EventType_DACShowProfilePage;                        // src: client.dll:0x10a880c

extern void OnEvent_DACShowHeropediaHowToPlay();                 // src: client.dll:0x0baf80
extern void OnEvent_DACShowHeropediaSeasonPage();                // src: client.dll:0x0bb060
extern void OnEvent_DACShowHeropediaCreepsPage();                // src: client.dll:0x0bb140
extern void OnEvent_DACShowHeropediaItemsPage();                 // src: client.dll:0x0bb220
extern void OnEvent_DACShowHeropediaSynergiesPage();             // src: client.dll:0x0bb330
extern void OnEvent_DACShowHeropediaUnderlordsPage();            // src: client.dll:0x0bb410
extern void OnEvent_DACShowHeropediaHeroesPage();                // src: client.dll:0x0bb4f0
extern void OnEvent_DACShowHeropediaPage();                      // src: client.dll:0x0bb5d0
extern void OnEvent_DACShowCreditsPage();                        // src: client.dll:0x0bb6b0
extern void OnEvent_DACShowChallengeWorldMapPage();              // src: client.dll:0x0bb870
extern void OnEvent_DACShowAchievementsPage();                   // src: client.dll:0x0bba20
extern void OnEvent_DACShowZooPage();                            // src: client.dll:0x0ea350
extern void OnEvent_DACShowUnderlordsPage();                     // src: client.dll:0x0ea500
extern void OnEvent_DACShowSettingsPage();                       // src: client.dll:0x0ea6c0
extern void OnEvent_DACShowRewardsBattlePassPage_OpenPurchase(); // src: client.dll:0x0ea870
extern void OnEvent_DACShowRewardsBattlePassPage();              // src: client.dll:0x0ea8e0
extern void OnEvent_DACShowProfilePage();                        // src: client.dll:0x0ea940

void RegisterHandler_DACShowHeropediaHowToPlay(void* pObj);                 // src: client.dll:0x0b9310
void RegisterHandler_DACShowHeropediaSeasonPage(void* pObj);                // src: client.dll:0x0b9360
void RegisterHandler_DACShowHeropediaCreepsPage(void* pObj);                // src: client.dll:0x0b93b0
void RegisterHandler_DACShowHeropediaItemsPage(void* pObj);                 // src: client.dll:0x0b9400
void RegisterHandler_DACShowHeropediaSynergiesPage(void* pObj);             // src: client.dll:0x0b9450
void RegisterHandler_DACShowHeropediaUnderlordsPage(void* pObj);            // src: client.dll:0x0b94a0
void RegisterHandler_DACShowHeropediaHeroesPage(void* pObj);                // src: client.dll:0x0b94f0
void RegisterHandler_DACShowHeropediaPage(void* pObj);                      // src: client.dll:0x0b9540
void RegisterHandler_DACShowCreditsPage(void* pObj);                        // src: client.dll:0x0b9590
void RegisterHandler_DACShowChallengeWorldMapPage(void* pObj);              // src: client.dll:0x0b95e0
void RegisterHandler_DACShowAchievementsPage(void* pObj);                   // src: client.dll:0x0b9630
void RegisterHandler_DACShowZooPage(void* pObj);                            // src: client.dll:0x0e87b0
void RegisterHandler_DACShowUnderlordsPage(void* pObj);                     // src: client.dll:0x0e8800
void RegisterHandler_DACShowSettingsPage(void* pObj);                       // src: client.dll:0x0e8850
void RegisterHandler_DACShowRewardsBattlePassPage_OpenPurchase(void* pObj); // src: client.dll:0x0e88a0
void RegisterHandler_DACShowRewardsBattlePassPage(void* pObj);              // src: client.dll:0x0e88f0
void RegisterHandler_DACShowProfilePage(void* pObj);                        // src: client.dll:0x0e8940
