#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPanelBase { virtual ~CPanelBase(); };
struct CMemberDtor { ~CMemberDtor(); };
struct CMemberRelease { void* m_p; void Release(); ~CMemberRelease() { if (m_p) Release(); } };
struct CPtrHolder { };
template <int kTag>
class __declspec(novtable) CCls_11e3f0 : public CPanelBase { // client.dll 0x11e3f0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    CMemberRelease m_M1;
    uint64_t unk38;
    virtual ~CCls_11e3f0() {  }
};
template class CCls_11e3f0<0>;
template <int kTag>
class __declspec(novtable) CCls_1973e0 : public CPanelBase { // client.dll 0x1973e0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40;
    CMemberRelease m_M1;
    uint64_t unk50; uint64_t unk58;
    virtual ~CCls_1973e0() {  }
};
template class CCls_1973e0<0>;
template <int kTag>
class __declspec(novtable) CCls_affaa0 : public CPanelBase { // client.dll 0xaffaa0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    CMemberRelease m_M1;
    uint64_t unk48;
    virtual ~CCls_affaa0() {  }
};
template class CCls_affaa0<0>;
template <int kTag>
class __declspec(novtable) CCls_2449d0 : public CPanelBase { // client.dll 0x2449d0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18;
    CMemberRelease m_M1;
    virtual ~CCls_2449d0() {  }
};
template class CCls_2449d0<0>;
template <int kTag>
class __declspec(novtable) CCls_619fc0 : public CPanelBase { // client.dll 0x619fc0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8; uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4a0; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8; uint64_t unk4e0; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6a0; uint64_t unk6a8; uint64_t unk6b0; uint64_t unk6b8; uint64_t unk6c0; uint64_t unk6c8; uint64_t unk6d0; uint64_t unk6d8; uint64_t unk6e0; uint64_t unk6e8; uint64_t unk6f0; uint64_t unk6f8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7a0; uint64_t unk7a8; uint64_t unk7b0; uint64_t unk7b8; uint64_t unk7c0; uint64_t unk7c8; uint64_t unk7d0; uint64_t unk7d8; uint64_t unk7e0; uint64_t unk7e8; uint64_t unk7f0; uint64_t unk7f8; uint64_t unk800; uint64_t unk808; uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838; uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868; uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890; uint64_t unk898; uint64_t unk8a0; uint64_t unk8a8; uint64_t unk8b0; uint64_t unk8b8; uint64_t unk8c0; uint64_t unk8c8; uint64_t unk8d0; uint64_t unk8d8; uint64_t unk8e0; uint64_t unk8e8; uint64_t unk8f0; uint64_t unk8f8; uint64_t unk900; uint64_t unk908; uint64_t unk910; uint64_t unk918; uint64_t unk920; uint64_t unk928; uint64_t unk930; uint64_t unk938; uint64_t unk940; uint64_t unk948; uint64_t unk950; uint64_t unk958; uint64_t unk960; uint64_t unk968; uint64_t unk970; uint64_t unk978; uint64_t unk980; uint64_t unk988; uint64_t unk990; uint64_t unk998; uint64_t unk9a0; uint64_t unk9a8; uint64_t unk9b0; uint64_t unk9b8; uint64_t unk9c0; uint64_t unk9c8; uint64_t unk9d0; uint64_t unk9d8; uint64_t unk9e0; uint64_t unk9e8; uint64_t unk9f0; uint64_t unk9f8; uint64_t unka00; uint64_t unka08; uint64_t unka10; uint64_t unka18; uint64_t unka20; uint64_t unka28; uint64_t unka30; uint64_t unka38; uint64_t unka40; uint64_t unka48; uint64_t unka50; uint64_t unka58; uint64_t unka60; uint64_t unka68; uint64_t unka70; uint64_t unka78; uint64_t unka80; uint64_t unka88; uint64_t unka90; uint64_t unka98; uint64_t unkaa0; uint64_t unkaa8; uint64_t unkab0; uint64_t unkab8; uint64_t unkac0; uint64_t unkac8; uint64_t unkad0; uint64_t unkad8; uint64_t unkae0; uint64_t unkae8; uint64_t unkaf0; uint64_t unkaf8; uint64_t unkb00; uint64_t unkb08; uint64_t unkb10; uint64_t unkb18; uint64_t unkb20; uint64_t unkb28; uint64_t unkb30;
    CMemberRelease m_M1;
    uint64_t unkb40;
    virtual ~CCls_619fc0() {  }
};
template class CCls_619fc0<0>;
template <int kTag>
class __declspec(novtable) CCls_93fdb0 : public CPanelBase { // client.dll 0x93fdb0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    CMemberRelease m_M1;
    uint64_t unk68;
    virtual ~CCls_93fdb0() {  }
};
template class CCls_93fdb0<0>;
template <int kTag>
class __declspec(novtable) CCls_ba5430 : public CPanelBase { // client.dll 0xba5430
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18;
    CMemberRelease m_M1;
    uint64_t unk28;
    virtual ~CCls_ba5430() {  }
};
template class CCls_ba5430<0>;
template <int kTag>
class __declspec(novtable) CCls_b4c170 : public CPanelBase { // client.dll 0xb4c170
public:
    uint64_t unk08;
    CMemberRelease m_M1;
    uint64_t unk18;
    virtual ~CCls_b4c170() {  }
};
template class CCls_b4c170<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_11e3f0<0>) == 64, "CCls_11e3f0 size");
static_assert(offsetof(CCls_11e3f0<0>, m_M1) == 48, "CCls_11e3f0::m_M1");
static_assert(sizeof(CCls_1973e0<0>) == 96, "CCls_1973e0 size");
static_assert(offsetof(CCls_1973e0<0>, m_M1) == 72, "CCls_1973e0::m_M1");
static_assert(sizeof(CCls_affaa0<0>) == 80, "CCls_affaa0 size");
static_assert(offsetof(CCls_affaa0<0>, m_M1) == 64, "CCls_affaa0::m_M1");
static_assert(sizeof(CCls_2449d0<0>) == 40, "CCls_2449d0 size");
static_assert(offsetof(CCls_2449d0<0>, m_M1) == 32, "CCls_2449d0::m_M1");
static_assert(sizeof(CCls_619fc0<0>) == 2888, "CCls_619fc0 size");
static_assert(offsetof(CCls_619fc0<0>, m_M1) == 2872, "CCls_619fc0::m_M1");
static_assert(sizeof(CCls_93fdb0<0>) == 112, "CCls_93fdb0 size");
static_assert(offsetof(CCls_93fdb0<0>, m_M1) == 96, "CCls_93fdb0::m_M1");
static_assert(sizeof(CCls_ba5430<0>) == 48, "CCls_ba5430 size");
static_assert(offsetof(CCls_ba5430<0>, m_M1) == 32, "CCls_ba5430::m_M1");
static_assert(sizeof(CCls_b4c170<0>) == 32, "CCls_b4c170 size");
static_assert(offsetof(CCls_b4c170<0>, m_M1) == 16, "CCls_b4c170::m_M1");
