// src: RTTI (.?AVC_ServerVoiceHandlerInit@@ in client.dll:0x807a00)
// Reconstructed Source 2 C_ServerVoiceHandlerInit::Shutdown.

#include "../../include/source2/client_server_voice_handler.h"

// client.dll:0x807a00 (163 B)
void C_ServerVoiceHandlerInit::Shutdown() {
    g_pVoiceClientSystem->UnregisterVoiceHandler(&g_ServerVoiceHandlerInstance);

    void* pEventDisp = g_pVoiceEventHost->GetEventDispatcher();
    void* pSym = g_VoiceEventSymHolder.GetEventId();
    VoiceHandlerDelegate_t eventDel;
    eventDel.m_pObject = &g_ServerVoiceHandlerInstance;
    eventDel.m_pfnHandler = static_cast<void*>(&ServerVoiceHandler_OnEvent);
    VoiceEventDispatcher_Unregister(pEventDisp, eventDel, pSym);

    VoiceHandlerDelegate_t netDel;
    netDel.m_pfnHandler = static_cast<void*>(&ServerVoiceHandler_OnNetMsg);
    netDel.m_pObject = &g_ServerVoiceHandlerInstance;
    void* pNetDisp = g_pVoiceNetChannelMgr->GetNetMsgDispatcher();
    VoiceNetDispatcher_Unregister(pNetDisp, netDel, 47);
}
