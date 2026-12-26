// src: RTTI .?AVCProtoBufNetPacket@GCSDK@@, .?AVCStructNetPacket@GCSDK@@; public Source SDK 2013 gcsdk/netpacket.h (class, method and
//      member names). Header pool allocation inline (gcsdk_mempool_alloc.h).
//   server.dll:0xb52900 / client.dll:0xa977c0  CProtoBufNetPacket::CProtoBufNetPacket (342 B)
//   server.dll:0xb56dd0 / client.dll:0xaa4360  CStructNetPacket deleting destructor (76 B)
//   server.dll:0xb56e60 / client.dll:0xaa43f0  IMsgNetPacketFromCNetPacket (494 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/gcsdk_work_p21.h"
#include "source2/gcsdk_mempool_alloc.h"
#include "source2/gcsdk_util_p20.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int nMaxLen, const char* pszFormat, ...); // src: imp:tier0.dll!V_snprintf

namespace GCSDK {

extern CGCSpewGroup g_PacketSpewGroup; // server.dll:0x1118df0, guess: name

// public SDK gcsdk/msgbase.h
struct ProtoBufMsgHeader_t {
    uint32_t m_EMsgFlagged;       // +0x00 message type, high bit set
    uint32_t m_cubProtoBufExtHdr; // +0x04 size of the serialized CMsgProtoBufHeader that follows
};

CProtoBufNetPacket::CProtoBufNetPacket(CRefCountedGCBuffer* pNetPacket, GCProtoBufMsgSrc eReplyType, const CSteamID steamID,
                                       uint32_t nGCDirIndex, uint32_t msgType)
    : m_steamID(steamID), m_msgType(msgType), m_bIsValid(false) {
    m_pNetPacket = pNetPacket;
    m_pNetPacket->AddRef();
    m_pHeader = static_cast<CMsgProtoBufHeader*>(GetProtoBufHeaderPool()->Alloc());

    // dispatched through the interface: the shipped constructor makes a virtual call (server.dll:0xb529e4)
    const ProtoBufMsgHeader_t* pFixedHeader = static_cast<const ProtoBufMsgHeader_t*>(static_cast<const void*>(static_cast<IMsgNetPacket*>(this)->PubData()));
    if (sizeof(ProtoBufMsgHeader_t) + pFixedHeader->m_cubProtoBufExtHdr <= pNetPacket->m_nSize) {
        const uint8_t* pubHeader = static_cast<const uint8_t*>(pNetPacket->m_pData) + sizeof(ProtoBufMsgHeader_t);
        if (m_pHeader->ParseFromArray(pubHeader, pFixedHeader->m_cubProtoBufExtHdr)) {
            if (m_pHeader->gc_msg_src() == GCProtoBufMsgSrc_Unspecified) {
                m_pHeader->set_client_steam_id(steamID.ConvertToUint64());
                m_pHeader->set_gc_dir_index_source(nGCDirIndex);
                m_pHeader->set_gc_msg_src(eReplyType);
            }
            m_bIsValid = true;
        }
    }
}

inline CStructNetPacket::CStructNetPacket(CRefCountedGCBuffer* pNetPacket) {
    m_pHeader = static_cast<GCMsgHdrEx_t*>(pNetPacket->m_pData);
    m_pNetPacket = pNetPacket;
    m_pNetPacket->AddRef();
}

CStructNetPacket::~CStructNetPacket() {
    m_pNetPacket->Release();
}

// public SDK gcsdk/netpacket.h
IMsgNetPacket* IMsgNetPacketFromCNetPacket(CRefCountedGCBuffer* pNetPacket) {
    const uint32_t cubData = pNetPacket->m_nSize;
    const uint8_t* pubData = static_cast<const uint8_t*>(pNetPacket->m_pData);

    if (cubData >= sizeof(ProtoBufMsgHeader_t) && (*static_cast<const uint32_t*>(static_cast<const void*>(pubData)) & 0x80000000u) != 0) {
        const ProtoBufMsgHeader_t* pHeader = static_cast<const ProtoBufMsgHeader_t*>(static_cast<const void*>(pubData));
        CProtoBufNetPacket* pMsg = new CProtoBufNetPacket(pNetPacket, GCProtoBufMsgSrc_Unspecified, CSteamID(), 0,
                                                          pHeader->m_EMsgFlagged & ~0x80000000u);
        if (!pMsg->IsValid()) {
            pMsg->Release();
            return nullptr;
        }
        return pMsg;
    }
    if (cubData >= sizeof(GCMsgHdrEx_t)) {
        // allocated straight from tier0 and constructed in place (no null test at server.dll:0xb56f40), like the pools' InternalAlloc
        return ::new (g_pMemAlloc->Alloc(sizeof(CStructNetPacket))) CStructNetPacket(pNetPacket);
    }

    g_PacketSpewGroup.EmitError("IMsgNetPacketFromCNetPacket: malformed packet, size %d bytes\n", cubData);
    for (uint32_t unRow = 0; unRow < cubData; unRow += 16) {
        char szLine[512];
        char* pchLine = szLine;
        pchLine += V_snprintf(pchLine, 12, "%08X:", unRow);
        for (uint32_t i = unRow; i < unRow + 16 && i < cubData; ++i) {
            pchLine += V_snprintf(pchLine, 8, " %02X", pubData[i]);
        }
        *pchLine = '\0';
        g_PacketSpewGroup.EmitError("%s\n", szLine);
    }
    return nullptr;
}

} // namespace GCSDK
