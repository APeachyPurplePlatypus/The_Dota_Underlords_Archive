// src: RTTI vtable scalar deleting destructor, CNavVolume family: embedded small-object holder whose pointee is destroyed with a flag saying whether it lives outside the holder (generated sweep, w30_sdd)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct IHeldObject { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Destroy(bool bFree); };
struct CSmallObjectHolder {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30;
    IHeldObject* m_pObject;
    ~CSmallObjectHolder() { if (m_pObject) { m_pObject->Destroy(m_pObject != (IHeldObject*)this); m_pObject = 0; } }
};
template <int kTag>
class CCls_44d210 { // server.dll 0x44d210
public:
    virtual ~CCls_44d210() {}
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    CSmallObjectHolder m_Holder;
    uint64_t unk70;
};
template class CCls_44d210<0>;
template <int kTag>
class CCls_a55ae0 { // server.dll 0xa55ae0
public:
    virtual ~CCls_a55ae0() {}
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    CSmallObjectHolder m_Holder;
    uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8;
};
template class CCls_a55ae0<0>;
template <int kTag>
class CCls_bad990 { // server.dll 0xbad990
public:
    virtual ~CCls_bad990() {}
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    CSmallObjectHolder m_Holder;
    uint64_t unk70; uint64_t unk78; uint64_t unk80;
};
template class CCls_bad990<0>;
template <int kTag>
class CCls_bada00 { // server.dll 0xbada00
public:
    virtual ~CCls_bada00() {}
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    CSmallObjectHolder m_Holder;
    uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
};
template class CCls_bada00<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CSmallObjectHolder) == 64, "CSmallObjectHolder size");
static_assert(offsetof(CSmallObjectHolder, m_pObject) == 56, "CSmallObjectHolder::m_pObject");
static_assert(sizeof(CCls_44d210<0>) == 120, "CCls_44d210 size");
static_assert(offsetof(CCls_44d210<0>, m_Holder) == 48, "CCls_44d210::m_Holder");
static_assert(sizeof(CCls_a55ae0<0>) == 224, "CCls_a55ae0 size");
static_assert(offsetof(CCls_a55ae0<0>, m_Holder) == 48, "CCls_a55ae0::m_Holder");
static_assert(sizeof(CCls_bad990<0>) == 136, "CCls_bad990 size");
static_assert(offsetof(CCls_bad990<0>, m_Holder) == 48, "CCls_bad990::m_Holder");
static_assert(sizeof(CCls_bada00<0>) == 144, "CCls_bada00 size");
static_assert(offsetof(CCls_bada00<0>, m_Holder) == 48, "CCls_bada00::m_Holder");
