// src: RTTI (CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>::CProtobufBinding &
//            CNetMessagePB<411, CMsgTEFizz, 5, 0, 1>::CProtobufBinding; shared across
//            ~100 server.dll + ~107 client.dll vtables);
//      str "%s\n{\n", "}\n";
//      imp:tier0.dll!g_pMemAlloc;
//      disasm server.dll:0x0a1a00 (ToString, 229 B),
//             client.dll:0x08a940 (ToString, 229 B),
//             client.dll:0x08ab90 (ReadFromBuffer, 301 B).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string>
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/utlstring.h"

struct IMemAlloc {
    virtual void* Alloc_0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_4() = 0;
    virtual void Free(void* pMem) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

namespace google {
namespace protobuf {
class Message {
public:
    virtual ~Message() {}
    std::string DebugString() const;
    bool ParseFromArray(const void* pData, int nSize);
};
}  // namespace protobuf
}  // namespace google

class CProtobufMessageBase {
public:
    virtual ~CProtobufMessageBase() {}
    bool ParseFromArray(const void* pData, int nSize);
};

struct CProtobufBitBufRead {
    const unsigned char* m_pData; // +0x00
    int m_nDataBytes;             // +0x08
    int m_nDataBits;              // +0x0c
    int m_iCurBit;                // +0x10

    int ReadVarInt32();
    bool ReadBytes(void* pOut, int nBytes);
    void SetOverflowFlag();

    int GetNumBytesLeft() const {
        return (m_nDataBits - m_iCurBit) >> 3;
    }

    void Seek(int nBit) {
        if (nBit < 0 || nBit > m_nDataBits) {
            SetOverflowFlag();
            nBit = m_nDataBits;
        }
        m_iCurBit = nBit;
    }
};

class CMsgTEMuzzleFlash : public CProtobufMessageBase {};

template <int ID, class T, int G, int R, int U>
struct CNetMessagePB {
    struct CProtobufBinding {
        virtual const char* GetName() = 0;                                                       // slot 0
        virtual const char* ToString(const google::protobuf::Message* pMsg, CUtlString& out);    // slot 2
        virtual bool ReadFromBuffer(CProtobufMessageBase* pMsg, CProtobufBitBufRead& buf);       // slot 6
    };
};

template <int ID, class T, int G, int R, int U>
const char* CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::ToString(
    const google::protobuf::Message* pMsg, CUtlString& out)
{
    std::string strDebug = pMsg->DebugString();
    out += CFmtStr("%s\n{\n", GetName());
    out += strDebug.c_str();
    out += CFmtStr("}\n");
    return out.Get();
}

template <int ID, class T, int G, int R, int U>
bool CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::ReadFromBuffer(
    CProtobufMessageBase* pMsg, CProtobufBitBufRead& buf)
{
    int nSize = buf.ReadVarInt32();
    if (nSize > buf.GetNumBytesLeft())
        return false;
    if (nSize == 0)
        return true;

    if ((buf.m_iCurBit % 8) == 0) {
        bool bOk = pMsg->ParseFromArray(buf.m_pData + (((long long)(buf.m_iCurBit + 7)) >> 3), nSize);
        buf.Seek(buf.m_iCurBit + nSize * 8);
        return bOk;
    }

    void* pTemp = g_pMemAlloc->Alloc(nSize);
    if (buf.ReadBytes(pTemp, nSize) && pMsg->ParseFromArray(pTemp, nSize)) {
        g_pMemAlloc->Free(pTemp);
        return true;
    }
    g_pMemAlloc->Free(pTemp);
    return false;
}

template const char* CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>::CProtobufBinding::ToString(
    const google::protobuf::Message*, CUtlString&);
template bool CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>::CProtobufBinding::ReadFromBuffer(
    CProtobufMessageBase*, CProtobufBitBufRead&);
