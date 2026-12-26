// src: RTTI CProtobufBinding (CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>)
#include <google/protobuf/message.h>

struct IMemAlloc {
    virtual void* Dummy0();
    virtual void* Alloc(size_t n);
    virtual void* Dummy2();
    virtual void* Dummy3();
    virtual void* Dummy4();
    virtual void Free(void* p);
};
__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

inline void* operator new(size_t n) { return g_pMemAlloc->Alloc(n); }

class CMsgTEMuzzleFlash : public google::protobuf::Message {};

struct bf_read {
    const unsigned char* m_pData;
    int m_pad8;
    int m_nDataBits;
    int m_iCurBit;

    int ReadVarInt32();
    bool ReadBytes(void* pOut, int nBytes);
    void SetOverflowFlag();

    void Seek(int bit) {
        if (bit < 0 || bit > m_nDataBits) {
            SetOverflowFlag();
            bit = m_nDataBits;
        }
        m_iCurBit = bit;
    }
};

bool ParseFromArrayHelper(google::protobuf::Message* msg, const void* data, int size);

template <int ID, class T, int G, int R, int U>
struct CNetMessagePB {
    struct CProtobufBinding {
        virtual bool ReadFromBuffer(google::protobuf::Message& msg, bf_read& buf);
    };
};

template <int ID, class T, int G, int R, int U>
bool CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::ReadFromBuffer(google::protobuf::Message& msg, bf_read& buf)
{
    int size = buf.ReadVarInt32();
    if (size > ((buf.m_nDataBits - buf.m_iCurBit) >> 3))
        return false;
    if (size == 0)
        return true;

    if ((buf.m_iCurBit % 8) == 0) {
        bool ok = ParseFromArrayHelper(&msg, buf.m_pData + (((long long)(buf.m_iCurBit + 7)) >> 3), size);
        buf.Seek(buf.m_iCurBit + size * 8);
        return ok;
    }

    void* tmp = g_pMemAlloc->Alloc(size);
    if (buf.ReadBytes(tmp, size) && ParseFromArrayHelper(&msg, tmp, size)) {
        g_pMemAlloc->Free(tmp);
        return true;
    }
    g_pMemAlloc->Free(tmp);
    return false;
}

template struct CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>;
