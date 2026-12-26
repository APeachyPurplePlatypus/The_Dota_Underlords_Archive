// src: public Source SDK 2013 gcsdk/msgprotobuf.cpp (CProtoBufMsgBase::InitFromPacket);
//      str "CProtoBufMsg::InitFromPacket( IMsgNetPacket )", "Networking"
#include "source2/gcsdk_work_p21.h"
#include "source2/tier0/vprof.h"

#define VPROF_BUDGETGROUP_OTHER_NETWORKING "Networking" // public SDK name

namespace GCSDK {

// public SDK gcsdk/msgbase.h
const int k_EMsgFormatTypeProtocolBuffer = 3; // CProtoBufNetPacket::GetEMsgFormatType, server.dll:0x95270

struct ProtoBufMsgHeader_t {
    uint32_t m_EMsgFlagged;
    uint32_t m_cubProtoBufExtHdr;
};

inline const ProtoBufMsgHeader_t* FixedHeader(const CProtoBufNetPacket* pNetPacket) {
    return static_cast<const ProtoBufMsgHeader_t*>(static_cast<const void*>(pNetPacket->PubData()));
}

// server.dll:0xb53500 / client.dll:0xa983c0 (260 B)
bool CProtoBufMsgBase::InitFromPacket(::IMsgNetPacket* pNetPacket) {
    VPROF_BUDGET("CProtoBufMsg::InitFromPacket( IMsgNetPacket )", VPROF_BUDGETGROUP_OTHER_NETWORKING);
    CProtoBufNetPacket* pMsgPacket = static_cast<CProtoBufNetPacket*>(static_cast<void*>(pNetPacket));
    pMsgPacket->GetEMsgFormatType(); // the result is not used

    m_pHdr = pMsgPacket;
    _InterlockedIncrement(&pMsgPacket->m_nRefCount);
    m_eMsg = FixedHeader(static_cast<CProtoBufNetPacket*>(m_pHdr))->m_EMsgFlagged;
    pMsgPacket = static_cast<CProtoBufNetPacket*>(m_pHdr);
    m_pHdrRef = pMsgPacket->m_pHeader;
    if (!pMsgPacket->IsValid()) {
        return false;
    }

    uint32_t cubHeader = sizeof(ProtoBufMsgHeader_t) + FixedHeader(pMsgPacket)->m_cubProtoBufExtHdr;
    const uint8_t* pubBody = pMsgPacket->PubData() + cubHeader;
    uint32_t cubBody = pMsgPacket->CubData() - cubHeader;
    if (!GetGenericBody()->ParseFromArray(pubBody, cubBody)) {
        return false;
    }
    return true;
}

// server.dll:0xb53610 / client.dll:0xa984d0 (269 B)
bool CProtoBufMsgBase::BInitFromNetPacket(::IMsgNetPacket* pNetPacket) {
    VPROF_BUDGET("CProtoBufMsg::InitFromPacket( IMsgNetPacket )", VPROF_BUDGETGROUP_OTHER_NETWORKING);
    CProtoBufNetPacket* pMsgPacket = static_cast<CProtoBufNetPacket*>(static_cast<void*>(pNetPacket));
    if (pMsgPacket->GetEMsgFormatType() != k_EMsgFormatTypeProtocolBuffer) {
        return false;
    }

    m_pHdr = pMsgPacket;
    _InterlockedIncrement(&pMsgPacket->m_nRefCount);
    m_eMsg = FixedHeader(static_cast<CProtoBufNetPacket*>(m_pHdr))->m_EMsgFlagged;
    pMsgPacket = static_cast<CProtoBufNetPacket*>(m_pHdr);
    m_pHdrRef = pMsgPacket->m_pHeader;
    if (!pMsgPacket->IsValid()) {
        return false;
    }

    uint32_t cubHeader = sizeof(ProtoBufMsgHeader_t) + FixedHeader(pMsgPacket)->m_cubProtoBufExtHdr;
    const uint8_t* pubBody = pMsgPacket->PubData() + cubHeader;
    uint32_t cubBody = pMsgPacket->CubData() - cubHeader;
    if (!GetGenericBody()->ParseFromArray(pubBody, cubBody)) {
        return false;
    }
    return true;
}

} // namespace GCSDK
