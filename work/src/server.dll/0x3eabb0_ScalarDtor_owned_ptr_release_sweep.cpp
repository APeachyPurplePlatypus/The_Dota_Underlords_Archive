// src: RTTI vtable scalar deleting destructor, owned pointer released through an out-of-line function then nulled, out-of-line base destructor (generated sweep, w30_sdd)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPanelBase { virtual ~CPanelBase(); };
void ReleaseOwned(void* p);
template <int kTag>
class CCls_3eabb0 : public CPanelBase { // server.dll 0x3eabb0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    void* m_pOwned;
    virtual ~CCls_3eabb0() { if (m_pOwned) { ReleaseOwned(m_pOwned); m_pOwned = 0; } }
};
template class CCls_3eabb0<0>;
template <int kTag>
class CCls_420780 : public CPanelBase { // server.dll 0x420780
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    void* m_pOwned;
    virtual ~CCls_420780() { if (m_pOwned) { ReleaseOwned(m_pOwned); m_pOwned = 0; } }
};
template class CCls_420780<0>;
template <int kTag>
class CCls_420860 : public CPanelBase { // server.dll 0x420860
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    void* m_pOwned;
    virtual ~CCls_420860() { if (m_pOwned) { ReleaseOwned(m_pOwned); m_pOwned = 0; } }
};
template class CCls_420860<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_3eabb0<0>) == 48, "CCls_3eabb0 size");
static_assert(offsetof(CCls_3eabb0<0>, m_pOwned) == 40, "CCls_3eabb0::m_pOwned");
static_assert(sizeof(CCls_420780<0>) == 56, "CCls_420780 size");
static_assert(offsetof(CCls_420780<0>, m_pOwned) == 48, "CCls_420780::m_pOwned");
static_assert(sizeof(CCls_420860<0>) == 48, "CCls_420860 size");
static_assert(offsetof(CCls_420860<0>, m_pOwned) == 40, "CCls_420860::m_pOwned");
