#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPanelBase { virtual ~CPanelBase() {} };
struct CMemberDtor { ~CMemberDtor(); };
template <int kTag>
class CCls_18bd60 : public CPanelBase { // client.dll 0x18bd60
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18;
    CMemberDtor m_M;
    uint8_t unk21; uint16_t unk22; uint32_t unk24; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    virtual ~CCls_18bd60() {}
};
template class CCls_18bd60<0>;
template <int kTag>
class CCls_18c1d0 : public CPanelBase { // client.dll 0x18c1d0
public:
    uint64_t unk08; uint64_t unk10;
    CMemberDtor m_M;
    uint8_t unk19; uint16_t unk1a; uint32_t unk1c; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    virtual ~CCls_18c1d0() {}
};
template class CCls_18c1d0<0>;
template <int kTag>
class CCls_18c220 : public CPanelBase { // client.dll 0x18c220
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18;
    CMemberDtor m_M;
    uint8_t unk21; uint16_t unk22; uint32_t unk24; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80;
    virtual ~CCls_18c220() {}
};
template class CCls_18c220<0>;
template <int kTag>
class CCls_247780 : public CPanelBase { // client.dll 0x247780
public:
    uint64_t unk08; uint64_t unk10;
    CMemberDtor m_M;
    uint8_t unk19; uint16_t unk1a; uint32_t unk1c; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    virtual ~CCls_247780() {}
};
template class CCls_247780<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_18bd60<0>) == 144, "CCls_18bd60 size");
static_assert(offsetof(CCls_18bd60<0>, m_M) == 32, "CCls_18bd60::m_M");
static_assert(sizeof(CCls_18c1d0<0>) == 88, "CCls_18c1d0 size");
static_assert(offsetof(CCls_18c1d0<0>, m_M) == 24, "CCls_18c1d0::m_M");
static_assert(sizeof(CCls_18c220<0>) == 136, "CCls_18c220 size");
static_assert(offsetof(CCls_18c220<0>, m_M) == 32, "CCls_18c220::m_M");
static_assert(sizeof(CCls_247780<0>) == 96, "CCls_247780 size");
static_assert(offsetof(CCls_247780<0>, m_M) == 24, "CCls_247780::m_M");
