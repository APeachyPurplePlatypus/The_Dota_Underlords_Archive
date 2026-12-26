// src: RTTI GCSDK::CProtoBufMsgMemoryPool<T> (generated: pool Alloc, new + out-of-line constructor)
#include <stdint.h>
#include <stddef.h>
class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
namespace GCSDK {
class IProtoBufMsgMemoryPool { public: virtual ~IProtoBufMsgMemoryPool(); virtual void GetName(); };
template <typename T> class CProtoBufMsgMemoryPool : public IProtoBufMsgMemoryPool {
public:
    virtual void* Alloc();
};
template <typename T> void* CProtoBufMsgMemoryPool<T>::Alloc() {
    T* pMsg = (T*)g_pMemAlloc->Alloc(sizeof(T));
    pMsg->Construct();
    return pMsg;
}
}
class CMsgSz18 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz18>;
class CMsgSz20 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz20>;
class CMsgSz28 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz28>;
class CMsgSz30 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz30>;
class CMsgSz38 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz38>;
class CMsgSz48 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz48>;
class CMsgSz58 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz58>;
class CMsgSz60 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz60>;
class CMsgSz78 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz78>;
class CMsgSz88 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSz88>;
class CMsgSzc0 { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; void Construct(); };
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSzc0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CMsgSz18) == 24, "CMsgSz18 size");
static_assert(sizeof(CMsgSz20) == 32, "CMsgSz20 size");
static_assert(sizeof(CMsgSz28) == 40, "CMsgSz28 size");
static_assert(sizeof(CMsgSz30) == 48, "CMsgSz30 size");
static_assert(sizeof(CMsgSz38) == 56, "CMsgSz38 size");
static_assert(sizeof(CMsgSz48) == 72, "CMsgSz48 size");
static_assert(sizeof(CMsgSz58) == 88, "CMsgSz58 size");
static_assert(sizeof(CMsgSz60) == 96, "CMsgSz60 size");
static_assert(sizeof(CMsgSz78) == 120, "CMsgSz78 size");
static_assert(sizeof(CMsgSz88) == 136, "CMsgSz88 size");
static_assert(sizeof(CMsgSzc0) == 192, "CMsgSzc0 size");
