#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct IGameSystem { virtual ~IGameSystem() {} };
struct CMemberDtor { ~CMemberDtor(); };
template <int kTag>
class __declspec(novtable) CCls_8b24e0 : public IGameSystem { // client.dll 0x8b24e0
public:
    uint64_t unk08; uint64_t unk10;
    CMemberDtor m_M;
    uint8_t unk19; uint16_t unk1a; uint32_t unk1c; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    virtual ~CCls_8b24e0() {}
};
template class CCls_8b24e0<0>;
template <int kTag>
class __declspec(novtable) CCls_291a00 : public IGameSystem { // client.dll 0x291a00
public:
    uint64_t unk08; uint64_t unk10;
    CMemberDtor m_M;
    uint8_t unk19; uint16_t unk1a; uint32_t unk1c; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    virtual ~CCls_291a00() {}
};
template class CCls_291a00<0>;
template <int kTag>
class __declspec(novtable) CCls_63af70 : public IGameSystem { // client.dll 0x63af70
public:
    uint64_t unk08;
    CMemberDtor m_M;
    uint8_t unk11; uint16_t unk12; uint32_t unk14; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0;
    virtual ~CCls_63af70() {}
};
template class CCls_63af70<0>;
template <int kTag>
class __declspec(novtable) CCls_6cd770 : public IGameSystem { // client.dll 0x6cd770
public:
    uint64_t unk08; uint64_t unk10;
    CMemberDtor m_M;
    uint8_t unk19; uint16_t unk1a; uint32_t unk1c; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8; uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4a0; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8; uint64_t unk4e0; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640;
    virtual ~CCls_6cd770() {}
};
template class CCls_6cd770<0>;
template <int kTag>
class __declspec(novtable) CCls_762130 : public IGameSystem { // client.dll 0x762130
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8; uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4a0; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8; uint64_t unk4e0; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6a0; uint64_t unk6a8; uint64_t unk6b0; uint64_t unk6b8; uint64_t unk6c0; uint64_t unk6c8; uint64_t unk6d0; uint64_t unk6d8; uint64_t unk6e0; uint64_t unk6e8; uint64_t unk6f0; uint64_t unk6f8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7a0; uint64_t unk7a8; uint64_t unk7b0; uint64_t unk7b8; uint64_t unk7c0; uint64_t unk7c8; uint64_t unk7d0; uint64_t unk7d8; uint64_t unk7e0; uint64_t unk7e8; uint64_t unk7f0; uint64_t unk7f8; uint64_t unk800;
    CMemberDtor m_M;
    uint8_t unk809; uint16_t unk80a; uint32_t unk80c; uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838; uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868; uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890; uint64_t unk898; uint64_t unk8a0; uint64_t unk8a8; uint64_t unk8b0; uint64_t unk8b8; uint64_t unk8c0; uint64_t unk8c8; uint64_t unk8d0; uint64_t unk8d8; uint64_t unk8e0; uint64_t unk8e8; uint64_t unk8f0; uint64_t unk8f8; uint64_t unk900; uint64_t unk908; uint64_t unk910; uint64_t unk918; uint64_t unk920; uint64_t unk928; uint64_t unk930; uint64_t unk938; uint64_t unk940; uint64_t unk948;
    virtual ~CCls_762130() {}
};
template class CCls_762130<0>;
template <int kTag>
class __declspec(novtable) CCls_7a1180 : public IGameSystem { // client.dll 0x7a1180
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18;
    CMemberDtor m_M;
    uint8_t unk21; uint16_t unk22; uint32_t unk24; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48;
    virtual ~CCls_7a1180() {}
};
template class CCls_7a1180<0>;
template <int kTag>
class __declspec(novtable) CCls_887220 : public IGameSystem { // client.dll 0x887220
public:
    uint64_t unk08; uint64_t unk10;
    CMemberDtor m_M;
    uint8_t unk19; uint16_t unk1a; uint32_t unk1c; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    virtual ~CCls_887220() {}
};
template class CCls_887220<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_8b24e0<0>) == 96, "CCls_8b24e0 size");
static_assert(offsetof(CCls_8b24e0<0>, m_M) == 24, "CCls_8b24e0::m_M");
static_assert(sizeof(CCls_291a00<0>) == 64, "CCls_291a00 size");
static_assert(offsetof(CCls_291a00<0>, m_M) == 24, "CCls_291a00::m_M");
static_assert(sizeof(CCls_63af70<0>) == 216, "CCls_63af70 size");
static_assert(offsetof(CCls_63af70<0>, m_M) == 16, "CCls_63af70::m_M");
static_assert(sizeof(CCls_6cd770<0>) == 1608, "CCls_6cd770 size");
static_assert(offsetof(CCls_6cd770<0>, m_M) == 24, "CCls_6cd770::m_M");
static_assert(sizeof(CCls_762130<0>) == 2384, "CCls_762130 size");
static_assert(offsetof(CCls_762130<0>, m_M) == 2056, "CCls_762130::m_M");
static_assert(sizeof(CCls_7a1180<0>) == 80, "CCls_7a1180 size");
static_assert(offsetof(CCls_7a1180<0>, m_M) == 32, "CCls_7a1180::m_M");
static_assert(sizeof(CCls_887220<0>) == 128, "CCls_887220 size");
static_assert(offsetof(CCls_887220<0>, m_M) == 24, "CCls_887220::m_M");
