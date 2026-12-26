// src: str "CNetworkViewOffsetVector" (FUN_2fb0f0): SchemaStaticHelper<T> with a registration case 0 (schema class/enum binding registration);
//      cases 2..6 as the matched SchemaStaticHelper family (new / delete / placement new / dtor / GetSchemaBinding).
// guess: scope vtable slot names, the T class (size 0x6e8, ctor out of line) and the data/global symbols; matches on toolset 14.16, no flags.
#include <stddef.h>
#include <stdint.h>
#include <new>
class IMemAlloc { public: virtual void* Alloc_Debug(size_t, const char*, int) = 0; virtual void* Alloc(size_t n) = 0; };
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
inline void* operator new(size_t n) { return g_pMemAlloc->Alloc(n); }
inline void operator delete(void*) noexcept {}

struct CSchemaTypeData;
extern CSchemaTypeData g_TypeData;
extern void* g_0;
extern void* g_1;

class CSchemaScope {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void* FindBuiltinType(int nType);                          // +0x28
    virtual void* Bind(void* pClass);                                  // +0x30
    virtual void* FindAtomicType(const char* pszName, int nSize, uint8_t nAlign); // +0x38
    virtual void* FindTemplateType(const char* pszName, int nSize, uint8_t nAlign, void* pParam); // +0x40
    virtual void* RegisterType(const char* pszName, int nSize, uint8_t nAlign, uint16_t nFlags, void* pInner, CSchemaTypeData* pData); // +0x48
    virtual void Slot0a(); virtual void Slot0b();
    virtual void* FindClass(const char* pszName);                      // +0x60
    virtual void* FindEnum(const char* pszName);                        // +0x68
};
struct CSchemaRegisterContext {
    unsigned long long unk0;
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    CSchemaScope* m_pScope;
};
static_assert(offsetof(CSchemaRegisterContext, m_pScope) == 0x50, "CSchemaRegisterContext::m_pScope offset");

class CEntityBaseLike {
public:
    virtual void* GetSchemaBinding() { return nullptr; }
    virtual ~CEntityBaseLike() {}
    CEntityBaseLike();
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    unsigned long long unkd0;
    unsigned long long unkd8;
    unsigned long long unke0;
    unsigned long long unke8;
    unsigned long long unkf0;
    unsigned long long unkf8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    unsigned long long unk1a0;
    unsigned long long unk1a8;
    unsigned long long unk1b0;
    unsigned long long unk1b8;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned long long unk1e8;
    unsigned long long unk1f0;
    unsigned long long unk1f8;
    unsigned long long unk200;
    unsigned long long unk208;
    unsigned long long unk210;
    unsigned long long unk218;
    unsigned long long unk220;
    unsigned long long unk228;
    unsigned long long unk230;
    unsigned long long unk238;
    unsigned long long unk240;
    unsigned long long unk248;
    unsigned long long unk250;
    unsigned long long unk258;
    unsigned long long unk260;
    unsigned long long unk268;
    unsigned long long unk270;
    unsigned long long unk278;
    unsigned long long unk280;
    unsigned long long unk288;
    unsigned long long unk290;
    unsigned long long unk298;
    unsigned long long unk2a0;
    unsigned long long unk2a8;
    unsigned long long unk2b0;
    unsigned long long unk2b8;
    unsigned long long unk2c0;
    unsigned long long unk2c8;
    unsigned long long unk2d0;
    unsigned long long unk2d8;
    unsigned long long unk2e0;
    unsigned long long unk2e8;
    unsigned long long unk2f0;
    unsigned long long unk2f8;
    unsigned long long unk300;
    unsigned long long unk308;
    unsigned long long unk310;
    unsigned long long unk318;
    unsigned long long unk320;
    unsigned long long unk328;
    unsigned long long unk330;
    unsigned long long unk338;
    unsigned long long unk340;
    unsigned long long unk348;
    unsigned long long unk350;
    unsigned long long unk358;
    unsigned long long unk360;
    unsigned long long unk368;
    unsigned long long unk370;
    unsigned long long unk378;
    unsigned long long unk380;
    unsigned long long unk388;
    unsigned long long unk390;
    unsigned long long unk398;
    unsigned long long unk3a0;
    unsigned long long unk3a8;
    unsigned long long unk3b0;
    unsigned long long unk3b8;
    unsigned long long unk3c0;
    unsigned long long unk3c8;
    unsigned long long unk3d0;
    unsigned long long unk3d8;
    unsigned long long unk3e0;
    unsigned long long unk3e8;
    unsigned long long unk3f0;
    unsigned long long unk3f8;
    unsigned long long unk400;
    unsigned long long unk408;
    unsigned long long unk410;
    unsigned long long unk418;
    unsigned long long unk420;
    unsigned long long unk428;
    unsigned long long unk430;
    unsigned long long unk438;
    unsigned long long unk440;
    unsigned long long unk448;
    unsigned long long unk450;
    unsigned long long unk458;
    unsigned long long unk460;
    unsigned long long unk468;
    unsigned long long unk470;
    unsigned long long unk478;
    unsigned long long unk480;
    unsigned long long unk488;
    unsigned long long unk490;
    unsigned long long unk498;
    unsigned long long unk4a0;
    unsigned long long unk4a8;
    unsigned long long unk4b0;
    unsigned long long unk4b8;
    unsigned long long unk4c0;
    unsigned long long unk4c8;
    unsigned long long unk4d0;
    unsigned long long unk4d8;
    unsigned long long unk4e0;
    unsigned long long unk4e8;
    unsigned long long unk4f0;
    unsigned long long unk4f8;
    unsigned long long unk500;
    unsigned long long unk508;
    unsigned long long unk510;
    unsigned long long unk518;
    unsigned long long unk520;
    unsigned long long unk528;
    unsigned long long unk530;
    unsigned long long unk538;
    unsigned long long unk540;
    unsigned long long unk548;
    unsigned long long unk550;
    unsigned long long unk558;
    unsigned long long unk560;
    unsigned long long unk568;
    unsigned long long unk570;
    unsigned long long unk578;
    unsigned long long unk580;
    unsigned long long unk588;
    unsigned long long unk590;
    unsigned long long unk598;
    unsigned long long unk5a0;
    unsigned long long unk5a8;
    unsigned long long unk5b0;
    unsigned long long unk5b8;
    unsigned long long unk5c0;
    unsigned long long unk5c8;
    unsigned long long unk5d0;
    unsigned long long unk5d8;
    unsigned long long unk5e0;
    unsigned long long unk5e8;
    unsigned long long unk5f0;
    unsigned long long unk5f8;
    unsigned long long unk600;
    unsigned long long unk608;
    unsigned long long unk610;
    unsigned long long unk618;
    unsigned long long unk620;
    unsigned long long unk628;
    unsigned long long unk630;
    unsigned long long unk638;
    unsigned long long unk640;
    unsigned long long unk648;
    unsigned long long unk650;
    unsigned long long unk658;
    unsigned long long unk660;
    unsigned long long unk668;
    unsigned long long unk670;
    unsigned long long unk678;
    unsigned long long unk680;
    unsigned long long unk688;
    unsigned long long unk690;
    unsigned long long unk698;
    unsigned long long unk6a0;
    unsigned long long unk6a8;
    unsigned long long unk6b0;
    unsigned long long unk6b8;
    unsigned long long unk6c0;
    unsigned long long unk6c8;
    unsigned long long unk6d0;
    unsigned long long unk6d8;
    unsigned long long unk6e0;
};
class CSchemaHelperClass : public CEntityBaseLike {
public:
    CSchemaHelperClass();
};
template <typename T>
void* SchemaStaticHelper(int action, void* pObject) {
    switch (action) {
    case 0: {
        CSchemaScope* pScope = static_cast<CSchemaRegisterContext*>(pObject)->m_pScope;
        void* v1 = pScope->FindClass("CNetworkViewOffsetVector");
        g_0 = v1;
        void* v2 = pScope->FindClass("CClientAlphaProperty");
        void* v3 = pScope->Bind(v2);
        g_1 = v3;
        return pObject;
    }
    case 2: return new T;
    case 3: delete static_cast<T*>(pObject); return reinterpret_cast<void*>(1);
    case 4: return new (pObject) T;
    case 5: static_cast<T*>(pObject)->~T(); return reinterpret_cast<void*>(1);
    case 6: return static_cast<T*>(pObject)->GetSchemaBinding();
    default: return nullptr;
    }
}
template void* SchemaStaticHelper<CSchemaHelperClass>(int, void*);
