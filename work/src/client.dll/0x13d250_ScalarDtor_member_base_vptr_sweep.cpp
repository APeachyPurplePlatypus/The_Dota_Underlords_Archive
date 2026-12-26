// src: RTTI vtable scalar deleting destructor, G5 (generated sweep: one out-of-line member destructor then the out-of-line base destructor)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPanelBase { virtual ~CPanelBase(); };
struct CMemberDtor { ~CMemberDtor(); };
class CDAC_UI_DPSChart : public CPanelBase { // client.dll 0x13d250
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    CMemberDtor m_Member;
    uint8_t unk41; uint16_t unk42; uint32_t unk44; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    virtual ~CDAC_UI_DPSChart() {}
};
template <int kTag>
class CCls_170350 : public CPanelBase { // client.dll 0x170350
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    CMemberDtor m_Member;
    uint8_t unk29; uint16_t unk2a; uint32_t unk2c; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
    virtual ~CCls_170350() {}
};
template class CCls_170350<0>;
template <int kTag>
class CCls_1d55f0 : public CPanelBase { // client.dll 0x1d55f0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    CMemberDtor m_Member;
    uint8_t unk41; uint16_t unk42; uint32_t unk44; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8;
    virtual ~CCls_1d55f0() {}
};
template class CCls_1d55f0<0>;
template <int kTag>
class CCls_bacb60 : public CPanelBase { // client.dll 0xbacb60
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    CMemberDtor m_Member;
    uint8_t unk41; uint16_t unk42; uint32_t unk44; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68;
    virtual ~CCls_bacb60() {}
};
template class CCls_bacb60<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CDAC_UI_DPSChart) == 128, "CDAC_UI_DPSChart size");
static_assert(offsetof(CDAC_UI_DPSChart, m_Member) == 64, "CDAC_UI_DPSChart::m_Member");
static_assert(sizeof(CCls_170350<0>) == 104, "CCls_170350 size");
static_assert(offsetof(CCls_170350<0>, m_Member) == 40, "CCls_170350::m_Member");
static_assert(sizeof(CCls_1d55f0<0>) == 192, "CCls_1d55f0 size");
static_assert(offsetof(CCls_1d55f0<0>, m_Member) == 64, "CCls_1d55f0::m_Member");
static_assert(sizeof(CCls_bacb60<0>) == 112, "CCls_bacb60 size");
static_assert(offsetof(CCls_bacb60<0>, m_Member) == 64, "CCls_bacb60::m_Member");
