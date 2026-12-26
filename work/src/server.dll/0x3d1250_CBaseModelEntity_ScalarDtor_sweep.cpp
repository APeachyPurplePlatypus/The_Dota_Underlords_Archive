// src: RTTI vtable scalar deleting destructor, CBaseModelEntity-derived classes whose member destructors (render-attachment object with owned pointers, embedded vtable object) are inlined (generated sweep, w30_sdd)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct IResourceAllocator { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void Free(void* p); };
extern IResourceAllocator* g_pResourceAllocator;
struct CEntityBase { virtual ~CEntityBase(); uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8; uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4a0; };
struct CEmbeddedVtbl { virtual ~CEmbeddedVtbl() {} uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; };
struct CRenderOwned {
    virtual ~CRenderOwned() {
        if (m_bOwned) m_bOwned = false;
        Release(m_pB); Release(m_pA);
    }
    static void Release(void*& p) { void* pOld = p; p = 0; if (pOld) g_pResourceAllocator->Free(pOld); }
    uint64_t unk08; uint64_t unk10; uint64_t unk18; void* m_pA; void* m_pB; uint64_t unk30; uint64_t unk38; uint8_t unk40; bool m_bOwned; uint16_t unk42; uint32_t unk44; uint64_t unk48;
};
template <int kTag>
class CCls_3d1250 : public CEntityBase { // server.dll 0x3d1250
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638;
    virtual ~CCls_3d1250() {}
};
template class CCls_3d1250<0>;
template <int kTag>
class CCls_430800 : public CEntityBase { // server.dll 0x430800
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630;
    virtual ~CCls_430800() {}
};
template class CCls_430800<0>;
template <int kTag>
class CCls_43cd40 : public CEntityBase { // server.dll 0x43cd40
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698;
    virtual ~CCls_43cd40() {}
};
template class CCls_43cd40<0>;
template <int kTag>
class CCls_447b50 : public CEntityBase { // server.dll 0x447b50
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650;
    virtual ~CCls_447b50() {}
};
template class CCls_447b50<0>;
template <int kTag>
class CCls_44d070 : public CEntityBase { // server.dll 0x44d070
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640;
    virtual ~CCls_44d070() {}
};
template class CCls_44d070<0>;
template <int kTag>
class CCls_7f66e0 : public CEntityBase { // server.dll 0x7f66e0
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648;
    virtual ~CCls_7f66e0() {}
};
template class CCls_7f66e0<0>;
template <int kTag>
class CCls_81a4a0 : public CEntityBase { // server.dll 0x81a4a0
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660;
    virtual ~CCls_81a4a0() {}
};
template class CCls_81a4a0<0>;
template <int kTag>
class CCls_825770 : public CEntityBase { // server.dll 0x825770
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6a0; uint64_t unk6a8; uint64_t unk6b0; uint64_t unk6b8; uint64_t unk6c0; uint64_t unk6c8; uint64_t unk6d0; uint64_t unk6d8; uint64_t unk6e0; uint64_t unk6e8; uint64_t unk6f0; uint64_t unk6f8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798;
    virtual ~CCls_825770() {}
};
template class CCls_825770<0>;
template <int kTag>
class CCls_837960 : public CEntityBase { // server.dll 0x837960
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680;
    virtual ~CCls_837960() {}
};
template class CCls_837960<0>;
template <int kTag>
class CCls_9113d0 : public CEntityBase { // server.dll 0x9113d0
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6a0; uint64_t unk6a8; uint64_t unk6b0; uint64_t unk6b8; uint64_t unk6c0; uint64_t unk6c8; uint64_t unk6d0; uint64_t unk6d8; uint64_t unk6e0; uint64_t unk6e8; uint64_t unk6f0; uint64_t unk6f8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7a0; uint64_t unk7a8; uint64_t unk7b0; uint64_t unk7b8; uint64_t unk7c0; uint64_t unk7c8; uint64_t unk7d0; uint64_t unk7d8; uint64_t unk7e0; uint64_t unk7e8; uint64_t unk7f0; uint64_t unk7f8; uint64_t unk800; uint64_t unk808; uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838; uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868; uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890;
    virtual ~CCls_9113d0() {}
};
template class CCls_9113d0<0>;
template <int kTag>
class CCls_969b70 : public CEntityBase { // server.dll 0x969b70
public:
    CEmbeddedVtbl m_Embedded;
    CRenderOwned m_Render;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6a0; uint64_t unk6a8; uint64_t unk6b0;
    virtual ~CCls_969b70() {}
};
template class CCls_969b70<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CEntityBase) == 1192, "CEntityBase size");
static_assert(sizeof(CEmbeddedVtbl) == 168, "CEmbeddedVtbl size");
static_assert(sizeof(CRenderOwned) == 80, "CRenderOwned size");
static_assert(offsetof(CRenderOwned, m_pA) == 32, "CRenderOwned::m_pA");
static_assert(offsetof(CRenderOwned, m_pB) == 40, "CRenderOwned::m_pB");
static_assert(offsetof(CRenderOwned, m_bOwned) == 65, "CRenderOwned::m_bOwned");
static_assert(sizeof(CCls_3d1250<0>) == 1600, "CCls_3d1250 size");
static_assert(offsetof(CCls_3d1250<0>, m_Embedded) == 1192, "CCls_3d1250::m_Embedded");
static_assert(offsetof(CCls_3d1250<0>, m_Render) == 1360, "CCls_3d1250::m_Render");
static_assert(sizeof(CCls_430800<0>) == 1592, "CCls_430800 size");
static_assert(offsetof(CCls_430800<0>, m_Embedded) == 1192, "CCls_430800::m_Embedded");
static_assert(offsetof(CCls_430800<0>, m_Render) == 1360, "CCls_430800::m_Render");
static_assert(sizeof(CCls_43cd40<0>) == 1696, "CCls_43cd40 size");
static_assert(offsetof(CCls_43cd40<0>, m_Embedded) == 1192, "CCls_43cd40::m_Embedded");
static_assert(offsetof(CCls_43cd40<0>, m_Render) == 1360, "CCls_43cd40::m_Render");
static_assert(sizeof(CCls_447b50<0>) == 1624, "CCls_447b50 size");
static_assert(offsetof(CCls_447b50<0>, m_Embedded) == 1192, "CCls_447b50::m_Embedded");
static_assert(offsetof(CCls_447b50<0>, m_Render) == 1360, "CCls_447b50::m_Render");
static_assert(sizeof(CCls_44d070<0>) == 1608, "CCls_44d070 size");
static_assert(offsetof(CCls_44d070<0>, m_Embedded) == 1192, "CCls_44d070::m_Embedded");
static_assert(offsetof(CCls_44d070<0>, m_Render) == 1360, "CCls_44d070::m_Render");
static_assert(sizeof(CCls_7f66e0<0>) == 1616, "CCls_7f66e0 size");
static_assert(offsetof(CCls_7f66e0<0>, m_Embedded) == 1192, "CCls_7f66e0::m_Embedded");
static_assert(offsetof(CCls_7f66e0<0>, m_Render) == 1360, "CCls_7f66e0::m_Render");
static_assert(sizeof(CCls_81a4a0<0>) == 1640, "CCls_81a4a0 size");
static_assert(offsetof(CCls_81a4a0<0>, m_Embedded) == 1192, "CCls_81a4a0::m_Embedded");
static_assert(offsetof(CCls_81a4a0<0>, m_Render) == 1360, "CCls_81a4a0::m_Render");
static_assert(sizeof(CCls_825770<0>) == 1952, "CCls_825770 size");
static_assert(offsetof(CCls_825770<0>, m_Embedded) == 1192, "CCls_825770::m_Embedded");
static_assert(offsetof(CCls_825770<0>, m_Render) == 1360, "CCls_825770::m_Render");
static_assert(sizeof(CCls_837960<0>) == 1672, "CCls_837960 size");
static_assert(offsetof(CCls_837960<0>, m_Embedded) == 1192, "CCls_837960::m_Embedded");
static_assert(offsetof(CCls_837960<0>, m_Render) == 1360, "CCls_837960::m_Render");
static_assert(sizeof(CCls_9113d0<0>) == 2200, "CCls_9113d0 size");
static_assert(offsetof(CCls_9113d0<0>, m_Embedded) == 1192, "CCls_9113d0::m_Embedded");
static_assert(offsetof(CCls_9113d0<0>, m_Render) == 1360, "CCls_9113d0::m_Render");
static_assert(sizeof(CCls_969b70<0>) == 1720, "CCls_969b70 size");
static_assert(offsetof(CCls_969b70<0>, m_Embedded) == 1192, "CCls_969b70::m_Embedded");
static_assert(offsetof(CCls_969b70<0>, m_Render) == 1360, "CCls_969b70::m_Render");
