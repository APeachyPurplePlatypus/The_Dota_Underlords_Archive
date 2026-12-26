// src: RTTI GCSDK::CProtoBufMsgMemoryPool<CMsgGCToClientPollConvarResponse> (generated: pool Alloc, new + constructor call)
#include <stddef.h>
class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
class CMsgGCToClientPollConvarResponse { public: char unk0[0x28]; void Construct(); }; // ctor lives out of line (FUN_60e1b0)
namespace GCSDK {
class IProtoBufMsgMemoryPool { public: virtual ~IProtoBufMsgMemoryPool(); virtual void GetName(); };
template <typename T> class CProtoBufMsgMemoryPool : public IProtoBufMsgMemoryPool {
public:
    virtual void* Alloc();
};
template <typename T> void* CProtoBufMsgMemoryPool<T>::Alloc() {
    T* pMsg = (T*)g_pMemAlloc->Alloc(0x28);
    pMsg->Construct();
    return pMsg;
}
template class CProtoBufMsgMemoryPool<CMsgGCToClientPollConvarResponse>;
}
