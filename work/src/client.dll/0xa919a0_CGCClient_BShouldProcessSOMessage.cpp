#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gcsdk_client_so_partial.h"
#include <google/protobuf/message.h>

// src: guess - CGCSOCreateJob, CGCSODestroyJob and both update jobs process the message only on true.
bool CGCClient::BShouldProcessSOMessage(GCSDK::CSOID owner, uint32_t unServiceID, int32_t nMsgType,
                                       const google::protobuf::Message& msg) {
    const int index = m_mapPartialSOCache.FindKey(owner);
    if (index == m_mapPartialSOCache.InvalidIndex())
        return true;

    PartialSOCache_t* partial = m_mapPartialSOCache[index];
    if (partial->m_vecServicesReceived.HasElement(unServiceID)) {
        google::protobuf::Message* copy = msg.New();
        copy->CopyFrom(msg);
        partial->m_vecQueuedMsgs.AddToTail({nMsgType, copy});
    }
    return false;
}
