// src: str "CDAC_Underlord_Thinker" / "CUtlVector" (FUN_0bfbf0): SchemaStaticHelper<T> with a registration case 0 (schema class-binding registration of a CUtlVector field);
//      cases 2..6 as the matched SchemaStaticHelper family (new / delete / placement new / dtor / GetSchemaBinding).
// guess: scope vtable slot names, the T class (size 0x448, ctor out of line) and the data/global symbols; matches on toolset 14.16, no flags.
#include <stddef.h>
#include <stdint.h>
#include <new>
class IMemAlloc { public: virtual void* Alloc_Debug(size_t, const char*, int) = 0; virtual void* Alloc(size_t n) = 0; };
extern "C" __declspec(dllimport) extern IMemAlloc* g_pMemAlloc;
inline void* operator new(size_t n) { return g_pMemAlloc->Alloc(n); }
inline void operator delete(void*) noexcept {}

struct CSchemaTypeData;
extern CSchemaTypeData g_TypeData;
extern void* g_pUtlVectorType;

class CSchemaScope {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void* FindBuiltinType(int nType);                          // +0x28
    virtual void* Bind(void* pClass);                                  // +0x30
    virtual void* FindAtomicType(const char* pszName, int nSize, uint8_t nAlign); // +0x38
    virtual void Slot08();
    virtual void* RegisterType(const char* pszName, int nSize, uint8_t nAlign, uint16_t nFlags, void* pInner, CSchemaTypeData* pData); // +0x48
    virtual void Slot0a(); virtual void Slot0b();
    virtual void* FindClass(const char* pszName);                      // +0x60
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
        void* pBinding = pScope->FindClass("CDAC_Underlord_Thinker");
        void* pClass = pScope->Bind(pBinding);
        g_pUtlVectorType = pScope->RegisterType("CUtlVector", 0x18, 8, 8, pClass, &g_TypeData);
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
