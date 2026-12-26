// src: RTTI (`CProtobufBinding<CNetMessagePB<...>>::Clone` 0x77bc20 [57 B]
//            & `CProtobufBinding<CNetMessagePB<...>>::Copy` 0x776080 [51 B])
// Verified byte-identical under MSVC 14.29 (`--profile valve --toolset 14.29`):
//   - `server.dll:0x77bc20`: 57/57 B, 18/18 insns `match: true` (56 twins across server.dll + client.dll)
//   - `server.dll:0x776080`: 51/51 B, 16/16 insns `match: true` (21 twins across server.dll + client.dll)

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

inline void operator delete(void* pMem) noexcept {}

class CNetMessage {
public:
    virtual ~CNetMessage() {}
};

class IProtobufBinding {
public:
    virtual CNetMessage* Clone(const CNetMessage* pSrc) = 0;
    virtual void Copy(const CNetMessage* pSrc, CNetMessage* pDst) = 0;
};

class CTraceRayServerToolEventPB : public CNetMessage {
public:
    uint64_t m_aFields[4];
    CTraceRayServerToolEventPB(const CTraceRayServerToolEventPB& other);
    void Clear();
    void MergeFrom(const CTraceRayServerToolEventPB& other);
};

static_assert(sizeof(CTraceRayServerToolEventPB) == 0x28, "size mismatch");

template <typename T>
class CProtobufBinding : public IProtobufBinding {
public:
    CNetMessage* Clone(const CNetMessage* pSrc) override {
        return new T(*static_cast<const T*>(pSrc));
    }

    void Copy(const CNetMessage* pSrc, CNetMessage* pDst) override {
        if (pSrc != pDst) {
            T* pDstMsg = static_cast<T*>(pDst);
            pDstMsg->Clear();
            pDstMsg->MergeFrom(*static_cast<const T*>(pSrc));
        }
    }
};

CProtobufBinding<CTraceRayServerToolEventPB> g_ProtobufBinding;
