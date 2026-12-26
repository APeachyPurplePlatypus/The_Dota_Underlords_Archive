// src: str (DACShowPostGame, DACShowPlayPage_SelectGameMode, DACShowPlayPage,
//           DACShowPatchNotesPage, DACShowMapPropEditor, DACShowLoadoutPage, DACShowHomePage)
//      client.dll:0x0e8990..0x0e8b70 (7)
// Reconstructed Panorama UI dashboard page-navigation event handler registrars.

#include "../../include/source2/client_panorama_dashboard_event_registrars.h"

static inline void RegisterDashboardPageEvent(void* pObj, const CUIEventType& eventType, void (*pfnCallback)()) {
    if (g_pPanoramaRegistrarUIEngine) {
        CPanoramaEventDelegate del;
        del.m_pObject = pObj;
        del.m_pfnCallback = pfnCallback;
        CUIEventType copyType = eventType;
        g_pPanoramaRegistrarUIEngine->RegisterEventHandler(copyType, del);
    }
}

void RegisterHandler_DACShowPostGame(void* pObj) {
    RegisterDashboardPageEvent(pObj, g_EventType_DACShowPostGame, &OnEvent_DACShowPostGame);
}

void RegisterHandler_DACShowPlayPage_SelectGameMode(void* pObj) {
    RegisterDashboardPageEvent(pObj, g_EventType_DACShowPlayPage_SelectGameMode, &OnEvent_DACShowPlayPage_SelectGameMode);
}

void RegisterHandler_DACShowPlayPage(void* pObj) {
    RegisterDashboardPageEvent(pObj, g_EventType_DACShowPlayPage, &OnEvent_DACShowPlayPage);
}

void RegisterHandler_DACShowPatchNotesPage(void* pObj) {
    RegisterDashboardPageEvent(pObj, g_EventType_DACShowPatchNotesPage, &OnEvent_DACShowPatchNotesPage);
}

void RegisterHandler_DACShowMapPropEditor(void* pObj) {
    RegisterDashboardPageEvent(pObj, g_EventType_DACShowMapPropEditor, &OnEvent_DACShowMapPropEditor);
}

void RegisterHandler_DACShowLoadoutPage(void* pObj) {
    RegisterDashboardPageEvent(pObj, g_EventType_DACShowLoadoutPage, &OnEvent_DACShowLoadoutPage);
}

void RegisterHandler_DACShowHomePage(void* pObj) {
    RegisterDashboardPageEvent(pObj, g_EventType_DACShowHomePage, &OnEvent_DACShowHomePage);
}
