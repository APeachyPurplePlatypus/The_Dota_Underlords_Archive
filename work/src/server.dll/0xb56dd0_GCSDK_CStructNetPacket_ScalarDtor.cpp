// src: RTTI GCSDK::CStructNetPacket
#include <stddef.h>
void operator delete(void*, size_t);
namespace GCSDK {
class IMsgNetPacket {
public:
    virtual ~IMsgNetPacket() {}
    virtual void Release() {}
    int m_cRef;
};
void FreeNetPacketData(void* pData);
class CStructNetPacket : public IMsgNetPacket {
public:
    virtual ~CStructNetPacket() { FreeNetPacketData(m_pData); }
    void* m_pData;
    size_t m_cubData;
};
}
void Destroy(GCSDK::CStructNetPacket* p) { delete p; }
void* operator new(size_t);
GCSDK::CStructNetPacket* Make() { return new GCSDK::CStructNetPacket; }
