// src: RTTI .?AVCProtoBufGCClientSendHandler@GCSDK@@ (vt client.dll:0xcb3d88, server.dll:0xc70c20),
//      RTTI .?AVIProtoBufSendHandler@CProtoBufMsgBase@GCSDK@@,
//      disasm client.dll:0xa95580 (193 B, gcsdk), callees 0xa97fb0 (BAsyncSend) / 0xa952c0 / 0xa984d0 (BInitFromNetPacket)
#include "source2/gcsdk_protobufmsg.h"
#include "steammessages.pb.h"

namespace GCSDK {

// src: guess - currently executing job record referenced via g_pJobCur
struct CJobCurRef {
    void* m_pVTable;  // +0x00
    uint64_t m_JobID; // +0x08
};

extern CJobCurRef* g_pJobCur; // src: client.dll:0x112d960

// src: guess - status code returned by CGCClient::BYieldingSendMsgAndWait
enum EGCYieldingSendResult {
    k_EGCYieldingSend_OK = 0,
    k_EGCYieldingSend_SendFailed = 1,
    k_EGCYieldingSend_ParseFailed = 3,
};

class CGCClient;

// src: RTTI .?AVCProtoBufGCClientSendHandler@GCSDK@@
class CProtoBufGCClientSendHandler : public CProtoBufMsgBase::IProtoBufSendHandler {
public:
    explicit CProtoBufGCClientSendHandler(CGCClient* pGCClient) : m_pGCClient(pGCClient) {}
    virtual bool BAsyncSend(uint32_t eMsg, const uint8_t* pubMsgBytes, uint32_t cubSize) override;
    CGCClient* m_pGCClient;
};

// src: str "CGCClient"
class CGCClient {
public:
    bool BSendMessage(const CProtoBufMsgBase& msg) {
        CProtoBufGCClientSendHandler sender(this);
        return msg.BAsyncSend(sender);
    }

    // src: guess - yields current job waiting for reply packet from GC
    EGCYieldingSendResult BYieldingWaitForMsg(::IMsgNetPacket** ppNetPacket, uint32_t eExpectedMsg,
                                              int32_t nTimeoutSec, uint32_t unFlags); // src: client.dll:0xa952c0

    // src: guess - sets job_id_source, sends protobuf msg to GC, yields for reply, parses into msgReply
    EGCYieldingSendResult BYieldingSendMsgAndWait(CProtoBufMsgBase& msgSend, CProtoBufMsgBase& msgReply,
                                                  uint32_t eExpectedMsg, int32_t nTimeoutSec, uint32_t unFlags);
};

EGCYieldingSendResult CGCClient::BYieldingSendMsgAndWait(
    CProtoBufMsgBase& msgSend, CProtoBufMsgBase& msgReply,
    uint32_t eExpectedMsg, int32_t nTimeoutSec, uint32_t unFlags) {
    static_cast<CMsgProtoBufHeader*>(msgSend.m_pHdrRef)->set_job_id_source(g_pJobCur->m_JobID);

    if (!BSendMessage(msgSend)) {
        return k_EGCYieldingSend_SendFailed;
    }

    ::IMsgNetPacket* pPacket = nullptr;
    EGCYieldingSendResult eRes = BYieldingWaitForMsg(&pPacket, eExpectedMsg, nTimeoutSec, unFlags);
    if (eRes == k_EGCYieldingSend_OK) {
        if (!msgReply.BInitFromNetPacket(pPacket)) {
            eRes = k_EGCYieldingSend_ParseFailed;
        }
    }
    return eRes;
}

} // namespace GCSDK
