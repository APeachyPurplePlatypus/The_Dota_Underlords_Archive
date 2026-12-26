// src: RTTI (.?AV?$CProtoBufMsgMemoryPool@VCMsgGCToServerAllocateForMatchResponse@@@GCSDK@@)
// Reconstructed Source 2 GCSDK::CProtoBufMsgMemoryPool<CMsgGCToServerAllocateForMatchResponse>::Alloc (server.dll:0x373540, 90 B).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize);
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

extern void InitDefaults_CMsgGCToServerAllocateForMatchResponse(); // src: server.dll:0x568df0

class CMsgGCToServerAllocateForMatchResponse;
extern CMsgGCToServerAllocateForMatchResponse _CMsgGCToServerAllocateForMatchResponse_default_instance_; // src: server.dll:0x12659d0

struct HasBits1 {
    uint32_t m_Bits[1];
    HasBits1() { ::memset(m_Bits, 0, sizeof(m_Bits)); }
};

class CMsgGCToServerAllocateForMatchResponse {
public:
    virtual ~CMsgGCToServerAllocateForMatchResponse();
    void* m_pInternalMetadata;
    HasBits1 m_HasBits;
    mutable int32_t m_nCachedSize;
    bool m_bResult;

    void SharedCtor() {
        m_nCachedSize = 0;
        m_bResult = false;
    }

    CMsgGCToServerAllocateForMatchResponse()
        : m_pInternalMetadata(nullptr)
        , m_HasBits() {
        if (this != &_CMsgGCToServerAllocateForMatchResponse_default_instance_) {
            InitDefaults_CMsgGCToServerAllocateForMatchResponse();
        }
        SharedCtor();
    }
};
static_assert(sizeof(CMsgGCToServerAllocateForMatchResponse) == 0x20, "CMsgGCToServerAllocateForMatchResponse size");

namespace GCSDK {
class IProtoBufMsgMemoryPool {
public:
    virtual void* Alloc() = 0;
};

template <typename T>
class CProtoBufMsgMemoryPool : public IProtoBufMsgMemoryPool {
public:
    virtual void* Alloc() override {
        void* pMem = g_pMemAlloc->Alloc(sizeof(T));
        return ::new (pMem) T();
    }
};

template class CProtoBufMsgMemoryPool<CMsgGCToServerAllocateForMatchResponse>;
}
