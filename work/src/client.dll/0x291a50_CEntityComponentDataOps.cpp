// src: RTTI .?AV?$CEntityComponentDataOps@VCLightComponent@@@@, CRenderComponent, CBodyComponent, CHitboxComponent (both modules);
//      vtable: slot 0 Save, slot 1 Restore, as in CUtlVectorDataOps (0x2d4df0_CUtlVectorDataOps.cpp)
// Save (101 B) calls ISave slot 5, Restore (101 B) calls IRestore slot 4.
#include <stddef.h>
#include <stdint.h>

struct datamap_t;

struct CEntityClass {
    const char* m_pszClassName;
    const char* m_pszDesignerName;
    void* m_pParentClass;
    void* m_pSchemaBinding;
    void* m_pDataDescMap;
    void* m_pPredDescMap;
    void* m_pFactory;
    void* m_pScriptDesc;
    void* m_pBindingInfo;
    void* m_pHelperList;
    void* m_pReserved;
    const uint16_t* m_pComponentOffsets;
};
static_assert(offsetof(CEntityClass, m_pComponentOffsets) == 0x58, "m_pComponentOffsets offset");

struct CEntityInstance;

struct CEntityIdentity {
    CEntityInstance* m_pInstance;
    CEntityClass* m_pClass;
};

struct CEntityInstance {
    void* m_pVtable;
    void* m_pScriptInstance;
    CEntityIdentity* m_pEntity;
};
static_assert(offsetof(CEntityInstance, m_pEntity) == 0x10, "m_pEntity offset");

class CEntityComponent {
public:
    virtual void v0();
    virtual datamap_t* GetDataDescMap(); // slot 1 (+0x08)
};

// guess: s_bIsPointer. The instance holds a pointer to these components, and the hitbox component itself.
class CLightComponent : public CEntityComponent {
public:
    static const bool s_bIsPointer = true;
    static int32_t s_nComponentSlot; // src: client.dll:0x10a98c0
};

class CRenderComponent : public CEntityComponent {
public:
    static const bool s_bIsPointer = true;
    static int32_t s_nComponentSlot; // src: client.dll:0x10a99c0, server.dll:0x11ee9a0
};

class CBodyComponent : public CEntityComponent {
public:
    static const bool s_bIsPointer = true;
    static int32_t s_nComponentSlot; // src: client.dll:0x10a9940, server.dll:0x11ee720
};

class CHitboxComponent : public CEntityComponent {
public:
    static const bool s_bIsPointer = false;
    static int32_t s_nComponentSlot; // src: client.dll:0x10a9840
};

struct SaveRestoreFieldInfo_t {
    void* m_pField;
    CEntityInstance* m_pOwner;
};

class ISave {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void WriteAll(const void* pLeafObject, datamap_t* pLeafMap); // slot 5 (+0x28)
};

class IRestore {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void ReadAll(void* pLeafObject, datamap_t* pLeafMap); // slot 4 (+0x20)
};

template <typename T>
inline T* FindEntityComponent(CEntityInstance* pEntity) {
    CEntityIdentity* pIdentity = pEntity->m_pEntity;
    CEntityInstance* pInst = pIdentity->m_pInstance;
    if (pInst) {
        uint16_t nOffset = pIdentity->m_pClass->m_pComponentOffsets[T::s_nComponentSlot];
        if (nOffset != 0xFFFFu) {
            uint8_t* pAddr = reinterpret_cast<uint8_t*>(pInst) + nOffset;
            if (T::s_bIsPointer) {
                return *reinterpret_cast<T**>(pAddr);
            }
            return reinterpret_cast<T*>(pAddr);
        }
    }
    return nullptr;
}

class ISaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& info, ISave* pSave) = 0;
    virtual void Restore(const SaveRestoreFieldInfo_t& info, IRestore* pRestore) = 0;
};

template <typename T>
class CEntityComponentDataOps : public ISaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& info, ISave* pSave) override {
        T* pComp = FindEntityComponent<T>(info.m_pOwner);
        datamap_t* pMap = pComp->GetDataDescMap();
        pSave->WriteAll(pComp, pMap);
    }

    virtual void Restore(const SaveRestoreFieldInfo_t& info, IRestore* pRestore) override {
        T* pComp = FindEntityComponent<T>(info.m_pOwner);
        datamap_t* pMap = pComp->GetDataDescMap();
        pRestore->ReadAll(pComp, pMap);
    }
};

template class CEntityComponentDataOps<CLightComponent>;  // client.dll:0x291ac0, 0x291a50; server.dll:0x3d4a70, 0x3d4a00
template class CEntityComponentDataOps<CRenderComponent>; // client.dll:0x60dc20, 0x60dbb0; server.dll:0x71f0d0, 0x71f060
template class CEntityComponentDataOps<CBodyComponent>;   // client.dll:0x7e3940, 0x7e38d0; server.dll:0x7e29d0, 0x7e2960
template class CEntityComponentDataOps<CHitboxComponent>; // client.dll:0x60e170, 0x60e100; server.dll:0x71f760, 0x71f6f0
