#pragma once
// src: RTTI (GCSDK::CProtoBufMsg<T> across 50 client.dll + 22 server.dll vtables);
//      disasm server.dll:0x372940 (95 B scalar deleting dtor),
//             server.dll:0xb445e0..0xb4478e (430 B, 6 CHAININFO chunks).
// Unified GCSDK::CProtoBufMsgBase & CProtoBufMsg<T> using CProtoBufMsgMemoryPool<T> from gcsdk_mempool.h.

#include "source2/gcsdk_mempool.h"

struct IMsgNetPacket;

namespace GCSDK {

class CProtoBufMsgBase {
public:
    CProtoBufMsgBase();
    explicit CProtoBufMsgBase(uint32_t eMsg); // server.dll:0xb52670
    virtual ~CProtoBufMsgBase();
    virtual google::protobuf::Message* GetGenericBody() const; // slot 1, pure in the shipped class (vtable server.dll:0xc720b8)
    bool BInitFromNetPacket(IMsgNetPacket* pPacket);           // server.dll:0xb53610; tests the format type first
    bool InitFromPacket(IMsgNetPacket* pNetPacket);            // server.dll:0xb53500 public SDK name

    // src: RTTI .?AVIProtoBufSendHandler@CProtoBufMsgBase@GCSDK@@; public SDK gcsdk/msgprotobuf.h
    class IProtoBufSendHandler {
    public:
        virtual bool BAsyncSend(uint32_t eMsg, const uint8_t* pubMsgBytes, uint32_t cubSize) = 0;
    };
    bool BAsyncSend(IProtoBufSendHandler& pSender) const; // server.dll:0xb530f0 public SDK name

    static bool BAsyncSendProto(IProtoBufSendHandler& pSender, uint32_t eMsg, const google::protobuf::Message& hdr,
                                const google::protobuf::Message& msg); // public SDK name; expanded in BAsyncSend

    void* m_pHdr;      // +0x08
    void* m_pHdrRef;   // +0x10
    uint32_t m_eMsg;   // +0x18 message type (stored by the constructor, server.dll:0xb52681)
};

static_assert(sizeof(CProtoBufMsgBase) == 0x20, "CProtoBufMsgBase size mismatch");

template <typename PB_OBJECT_TYPE>
class CProtoBufMsg : public CProtoBufMsgBase {
public:
    CProtoBufMsg() : CProtoBufMsgBase(), m_pBody(nullptr) {}
    explicit CProtoBufMsg(uint32_t eMsg); // gcsdk_protobufmsg_ctor.h

    virtual ~CProtoBufMsg() override {
        if (m_pBody) {
            s_pPool->Free(static_cast<google::protobuf::Message*>(static_cast<void*>(m_pBody)));
            m_pBody = nullptr;
        }
    }

    virtual google::protobuf::Message* GetGenericBody() const override {
        return static_cast<google::protobuf::Message*>(static_cast<void*>(m_pBody));
    }

    PB_OBJECT_TYPE* m_pBody; // +0x20
    static bool s_bPoolInit;
    static CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* s_pPool;
};

template <typename PB_OBJECT_TYPE>
bool CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit = false;

template <typename PB_OBJECT_TYPE>
CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool = nullptr;

static_assert(sizeof(CProtoBufMsg<void>) == 0x28, "CProtoBufMsg size mismatch");

} // namespace GCSDK
