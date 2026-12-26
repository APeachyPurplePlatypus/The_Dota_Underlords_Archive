// src: RTTI (CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>::CProtobufBinding &
//            CNetMessagePB<411, CMsgTEFizz, 5, 0, 1>::CProtobufBinding; shared across
//            ~100 server.dll + ~107 client.dll vtables);
//      imp:tier0.dll!g_pMemAlloc;
//      disasm client.dll:0x08aa30..0x08ab89 (345 B, 4 CHAININFO chunks),
//             server.dll:0x0a1af0..0x0a1c49 (345 B, 4 CHAININFO chunks).
// Reconstructed Source 2 CNetMessagePB<...>::CProtobufBinding::WriteToBuffer using real
// google::protobuf::Message, source2/tier0_memalloc.h, and source2/tier1_resource_name_table.h (bf_write).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <google/protobuf/message.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier1_resource_name_table.h"

namespace bitbuf_ops {
// src: public/tier1/bitbuf.h; client.dll:0xc089f0 / server.dll:0xbde690 (bf_write::ByteSizeVarInt32)
int ByteSizeVarInt32(uint32_t nValue);
// src: public/tier1/bitbuf.h; client.dll:0xc08ea0 / server.dll:0xbdeb30 (bf_write::SeekToBit)
void SeekToBit(bf_write* pBuf, int nBitPos);
}  // namespace bitbuf_ops

class CMsgTEMuzzleFlash : public google::protobuf::Message {};

template <int ID, class T, int G, int R, int U>
struct CNetMessagePB {
    struct CProtobufBinding {
        virtual const char* GetName() = 0;                                                       // slot 0
        virtual bool WriteToBuffer(const google::protobuf::Message& msg, bf_write& buf);         // slot 7
    };
};

// client.dll:0x08aa30 / server.dll:0x0a1af0 (345 B, 4 CHAININFO chunks)
template <int ID, class T, int G, int R, int U>
bool CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::WriteToBuffer(
    const google::protobuf::Message& msg, bf_write& buf)
{
    int nSize = msg.ByteSize();
    if (nSize == 0) {
        buf.WriteVarInt32(0);
        return true;
    }

    int nTotal = bitbuf_ops::ByteSizeVarInt32(static_cast<uint32_t>(nSize)) + nSize;
    if ((buf.GetNumBitsLeft() >> 3) < nTotal) {
        return false;
    }

    if ((buf.m_iCurBit % 8) == 0) {
        buf.WriteVarInt32(static_cast<uint32_t>(nSize));
        unsigned char* pData = reinterpret_cast<unsigned char*>(buf.m_pData);
        if (!msg.SerializeWithCachedSizesToArray(pData + buf.GetNumBytesWritten())) {
            return false;
        }
        bitbuf_ops::SeekToBit(&buf, buf.m_iCurBit + nSize * 8);
        return true;
    }

    unsigned char* pTemp = static_cast<unsigned char*>(g_pMemAlloc->Alloc(nSize));
    if (!msg.SerializeWithCachedSizesToArray(pTemp)) {
        g_pMemAlloc->Free(pTemp);
        return false;
    }
    buf.WriteVarInt32(static_cast<uint32_t>(nSize));
    bool bOk = buf.WriteBytes(pTemp, nSize);
    g_pMemAlloc->Free(pTemp);
    return bOk;
}

template bool CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>::CProtobufBinding::WriteToBuffer(
    const google::protobuf::Message&, bf_write&);
