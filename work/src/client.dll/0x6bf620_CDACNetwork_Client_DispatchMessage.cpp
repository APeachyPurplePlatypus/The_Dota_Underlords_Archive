// src: str "Recieved message of type %s(%u), but there was no handler registered to process "
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_network_client.h"

extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log

extern int g_LogChanNetwork; // src: client.dll:0x11539e8; guess: name

// client.dll:0x6bf620
void CDACNetwork_Client::DispatchMessage(int nMessageID, const void* pData, int cubData) {
    if (nMessageID == k_EMsgClientConnectionComplete)
        m_bConnected = true;
    const int iHandler = m_mapHandlers.FindKey(nMessageID);
    if (iHandler == m_mapHandlers.InvalidIndex()) {
        if (LoggingSystem_IsChannelEnabled(g_LogChanNetwork, static_cast<LoggingSeverity_t>(2)))
            LoggingSystem_Log(g_LogChanNetwork, static_cast<LoggingSeverity_t>(2), "Recieved message of type %s(%u), but there was no handler registered to process this message!\n",
                              EDACGameMessages_Name((EDACGameMessages)nMessageID).c_str(), nMessageID);
        return;
    }
    m_mapHandlers[iHandler]->HandleMessage(nMessageID, pData, cubData);
}
