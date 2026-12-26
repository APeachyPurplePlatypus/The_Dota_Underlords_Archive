// src: public Source SDK 2013 gcsdk/gcclient.cpp (CGCClient::BSendMessage); str "Send msg %u (%s), %u bytes\n"
#include "source2/gcsdk_job.h"
#include "source2/gcsdk_messagelist.h"
#include "source2/gcsdk_util_p20.h"

using namespace GCSDK;

const uint32_t k_EMsgProtoBufFlag = 0x80000000; // public SDK name
enum {
    k_EMsgGCClientHello = 4006, // public SDK names
    k_EMsgGCServerHello = 4007,
};
enum { k_eConnectionStatus_Connected = 0, k_eConnectionStatus_NoSteam = 5 }; // guess: names

// server.dll:0xb44380 / client.dll:0xa8c4f0 (418 B)
bool CGCClient::BSendMessage(uint32_t unMsgType, const void* pubData, uint32_t cubData) {
    const uint32_t eMsg = unMsgType & ~k_EMsgProtoBufFlag;
    if (m_eConnectionStatus != k_eConnectionStatus_Connected && unMsgType != (k_EMsgGCClientHello | k_EMsgProtoBufFlag) &&
        unMsgType != (k_EMsgGCServerHello | k_EMsgProtoBufFlag)) {
        if (m_eConnectionStatus != k_eConnectionStatus_NoSteam) {
            if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_ASSERT)) {
                LoggingSystem_Log(g_nLogGCSDK, LS_ASSERT, "Trying to send message type %u (%s) before GC connection established.  This is guaranteed to fail.\n", eMsg, PchMsgNameFromEMsg(eMsg));
            }
        }
        return false;
    }
    if (!m_pMessageDispatcher) {
        return false;
    }
    if (m_bSimulateGCDown) {
        if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_WARNING)) {
            LoggingSystem_Log(g_nLogGCSDK, LS_WARNING, "Not sending message type %u (%s); simulating connection failure\n", eMsg,
                              PchMsgNameFromEMsg(eMsg));
        }
        return true;
    }

    GCMessageSpew_t quietMessage = { eMsg, true };
    const LoggingSeverity_t eSeverity = static_cast<LoggingSeverity_t>(m_vecMessageSpew.Find(quietMessage) == -1);
    if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, eSeverity)) {
        LoggingSystem_Log(g_nLogGCSDK, eSeverity, "Send msg %u (%s), %u bytes\n", eMsg, PchMsgNameFromEMsg(eMsg), cubData);
    }
    g_theMessageList.TallySendMessage(eMsg, cubData, 0);
    return m_pMessageDispatcher->SendMessage(unMsgType, pubData, cubData) == 0;
}
