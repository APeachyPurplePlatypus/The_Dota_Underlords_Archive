// src: RTTI vtable scalar deleting destructor, owned pointer released through an out-of-line function then nulled, out-of-line base destructor (generated sweep, w30_sdd)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPanelBase { virtual ~CPanelBase(); };
void ReleaseOwned(void* p);
template <int kTag>
class CCls_2cfeb0 : public CPanelBase { // client.dll 0x2cfeb0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    void* m_pOwned;
    virtual ~CCls_2cfeb0() { if (m_pOwned) { ReleaseOwned(m_pOwned); m_pOwned = 0; } }
};
template class CCls_2cfeb0<0>;
template <int kTag>
class CCls_2cff10 : public CPanelBase { // client.dll 0x2cff10
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    void* m_pOwned;
    virtual ~CCls_2cff10() { if (m_pOwned) { ReleaseOwned(m_pOwned); m_pOwned = 0; } }
};
template class CCls_2cff10<0>;
template <int kTag>
class CCls_2cff70 : public CPanelBase { // client.dll 0x2cff70
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    void* m_pOwned;
    virtual ~CCls_2cff70() { if (m_pOwned) { ReleaseOwned(m_pOwned); m_pOwned = 0; } }
};
template class CCls_2cff70<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_2cfeb0<0>) == 56, "CCls_2cfeb0 size");
static_assert(offsetof(CCls_2cfeb0<0>, m_pOwned) == 48, "CCls_2cfeb0::m_pOwned");
static_assert(sizeof(CCls_2cff10<0>) == 48, "CCls_2cff10 size");
static_assert(offsetof(CCls_2cff10<0>, m_pOwned) == 40, "CCls_2cff10::m_pOwned");
static_assert(sizeof(CCls_2cff70<0>) == 48, "CCls_2cff70 size");
static_assert(offsetof(CCls_2cff70<0>, m_pOwned) == 40, "CCls_2cff70::m_pOwned");
