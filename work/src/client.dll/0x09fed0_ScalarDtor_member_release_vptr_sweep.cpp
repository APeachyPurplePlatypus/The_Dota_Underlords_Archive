#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPanelBase { virtual ~CPanelBase(); };
struct CMemberDtor { ~CMemberDtor(); };
struct CMemberRelease { void* m_p; void Release(); ~CMemberRelease() { if (m_p) Release(); } };
struct CPtrHolder { };
class CDAC_UI_AchievementPanel : public CPanelBase { // client.dll 0x09fed0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    CMemberRelease m_M1;
    virtual ~CDAC_UI_AchievementPanel() {  }
};
template <int kTag>
class CCls_2330d0 : public CPanelBase { // client.dll 0x2330d0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    CMemberRelease m_M1;
    uint64_t unk38; uint64_t unk40;
    virtual ~CCls_2330d0() {  }
};
template class CCls_2330d0<0>;
template <int kTag>
class CCls_ba6c00 : public CPanelBase { // client.dll 0xba6c00
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30;
    CMemberRelease m_M1;
    uint64_t unk40;
    virtual ~CCls_ba6c00() {  }
};
template class CCls_ba6c00<0>;
template <int kTag>
class CCls_ba8170 : public CPanelBase { // client.dll 0xba8170
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    CMemberRelease m_M1;
    uint64_t unk38;
    virtual ~CCls_ba8170() {  }
};
template class CCls_ba8170<0>;
template <int kTag>
class CCls_1c1ee0 : public CPanelBase { // client.dll 0x1c1ee0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    CMemberRelease m_M1;
    virtual ~CCls_1c1ee0() {  }
};
template class CCls_1c1ee0<0>;
template <int kTag>
class CCls_ba81d0 : public CPanelBase { // client.dll 0xba81d0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    CMemberRelease m_M1;
    uint64_t unk30;
    virtual ~CCls_ba81d0() {  }
};
template class CCls_ba81d0<0>;
template <int kTag>
class CCls_1d08b0 : public CPanelBase { // client.dll 0x1d08b0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80;
    CMemberRelease m_M1;
    virtual ~CCls_1d08b0() {  }
};
template class CCls_1d08b0<0>;
template <int kTag>
class CCls_21f7d0 : public CPanelBase { // client.dll 0x21f7d0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    CMemberRelease m_M1;
    uint64_t unk48;
    virtual ~CCls_21f7d0() {  }
};
template class CCls_21f7d0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CDAC_UI_AchievementPanel) == 72, "CDAC_UI_AchievementPanel size");
static_assert(offsetof(CDAC_UI_AchievementPanel, m_M1) == 64, "CDAC_UI_AchievementPanel::m_M1");
static_assert(sizeof(CCls_2330d0<0>) == 72, "CCls_2330d0 size");
static_assert(offsetof(CCls_2330d0<0>, m_M1) == 48, "CCls_2330d0::m_M1");
static_assert(sizeof(CCls_ba6c00<0>) == 72, "CCls_ba6c00 size");
static_assert(offsetof(CCls_ba6c00<0>, m_M1) == 56, "CCls_ba6c00::m_M1");
static_assert(sizeof(CCls_ba8170<0>) == 64, "CCls_ba8170 size");
static_assert(offsetof(CCls_ba8170<0>, m_M1) == 48, "CCls_ba8170::m_M1");
static_assert(sizeof(CCls_1c1ee0<0>) == 104, "CCls_1c1ee0 size");
static_assert(offsetof(CCls_1c1ee0<0>, m_M1) == 96, "CCls_1c1ee0::m_M1");
static_assert(sizeof(CCls_ba81d0<0>) == 56, "CCls_ba81d0 size");
static_assert(offsetof(CCls_ba81d0<0>, m_M1) == 40, "CCls_ba81d0::m_M1");
static_assert(sizeof(CCls_1d08b0<0>) == 144, "CCls_1d08b0 size");
static_assert(offsetof(CCls_1d08b0<0>, m_M1) == 136, "CCls_1d08b0::m_M1");
static_assert(sizeof(CCls_21f7d0<0>) == 80, "CCls_21f7d0 size");
static_assert(offsetof(CCls_21f7d0<0>, m_M1) == 64, "CCls_21f7d0::m_M1");
