// src: str "Lobby %llu for Match %llu created\n", "Client received lobby %llu while already connected to lobby %llu\n"
#include "source2/panorama_panel2d.h"
#include "source2/client_dac_gcsystem.h"

// guess: class shape (event descriptor with the type id); name from the registered event string.
class DACLobbyJoined {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10aeca4
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd); // src: client.dll:0x636400
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, uint64_t a0) { // src: client.dll:0x636300
        return new panorama::CUIEvent1<uint64_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x645d90
void CDACClientGCSystem::OnLobbyCreated(IDacGCSharedObject* pObject, bool bJoin) {
    if (!m_pLobby) {
        m_pLobby = pObject;
        IDacGCUIEngine* pUI = g_pDacGCUIEngine;
        pUI->DispatchEventAsync(0.0f, DACLobbyJoined::MakeEvent(nullptr, pObject->m_ulLobbyID));
        Msg("Lobby %llu for Match %llu created\n", m_pLobby->m_ulLobbyID, m_pLobby->m_ulMatchID);
    }
    if (pObject->m_ulLobbyID != m_pLobby->m_ulLobbyID) {
        Warning("Client received lobby %llu while already connected to lobby %llu\n", pObject->m_ulLobbyID, m_pLobby->m_ulLobbyID);
        return;
    }
    if (bJoin && !m_bFlag428 && m_bField4CC && !m_pField4D0)
        m_pField4D0 = m_pLobby;
    if (pObject == m_pField4D0)
        UpdateJoinedLobby(true);
    UpdateRichPresence();
}

// The registration of the event type (declarations as in 0x001890_dyninit_event_registration_instances.cpp).
struct CSignature;
extern CSignature* FUN_11a080(CSignature* pThis, void* pExtra); // src: client.dll:0x11a080
extern void FUN_af5a50(CUIEventType* pEventType, const char* pszName, int nParams, bool bPanelEvent, void (*pfnParse)(), void (*pfnSignature)(),
                       void (*pfn3)(), void (*pfn4)(), void (*pfn5)(), const char* pszA, const char* pszB, bool bLast); // src: client.dll:0xaf5a50
extern const char g_sz_d08df0[]; // src: client.dll:0xd08df0

// client.dll:0x033b20
namespace {
struct Init_033b20 {
    Init_033b20() {
        FUN_af5a50(&DACLobbyJoined::s_EventType, "DACLobbyJoined", 1, false, (void (*)())DACLobbyJoined::CreateEventFromString,
                   (void (*)())FUN_11a080, 0, 0, 0, g_sz_d08df0, g_sz_d08df0, false);
    }
} g_Init_033b20;
}
