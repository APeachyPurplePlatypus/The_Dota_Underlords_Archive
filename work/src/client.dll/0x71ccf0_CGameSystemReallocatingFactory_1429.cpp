// src: RTTI (.?AV?$CGameSystemReallocatingFactory@VCRespawnAllEntitiesSystem@@V1@@@,
//            .?AV?$CGameSystemReallocatingFactory@VCRagdollLowViolenceManager@@V1@@@,
//            .?AV?$CGameSystemReallocatingFactory@VCPropData@@V1@@@,
//            .?AV?$CGameSystemReallocatingFactory@VCDota_Scalability@@V1@@@)
// Reconstructed Source 2 CGameSystemReallocatingFactory<T, Base>::CreateGameSystem()
// across client.dll & server.dll (82 B, 94 B, 101 B straight-line factories).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize); // slot 1 (+0x08)
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

class IGameSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void SetGameSystemGlobal(IGameSystem* pSelf); // slot 35 (+0x118)
};

class CBaseGameSystem : public IGameSystem {
public:
    void* m_pFactory;
    bool m_bActive;
    bool m_bInitialized;
    uint16_t m_nFlags;
    uint32_t m_nReserved;
};
static_assert(sizeof(CBaseGameSystem) == 0x18, "CBaseGameSystem size");

// client.dll:0x71ccf0; server.dll:0x76a530 (82 B)
class CRespawnAllEntitiesSystem : public CBaseGameSystem {
public:
    CRespawnAllEntitiesSystem() {
        m_bInitialized = false;
    }
};
static_assert(sizeof(CRespawnAllEntitiesSystem) == 0x18, "CRespawnAllEntitiesSystem size");

// client.dll:0x894710; server.dll:0x9339a0 (82 B)
class CRagdollLowViolenceManager : public CBaseGameSystem {
public:
    CRagdollLowViolenceManager() {
        m_bInitialized = false;
    }
};
static_assert(sizeof(CRagdollLowViolenceManager) == 0x18, "CRagdollLowViolenceManager size");

// client.dll:0x5dd580; server.dll:0x6e9e30 (94 B)
class CPropData : public CBaseGameSystem {
public:
    void* m_pPropTable;    // +0x18
    bool m_bParseLoaded;   // +0x20

    CPropData() {
        m_bParseLoaded = false;
        m_pPropTable = nullptr;
    }
};
static_assert(sizeof(CPropData) == 0x28, "CPropData size");

// client.dll:0x71d880; server.dll:0x8134a0 (101 B)
class CDota_Scalability : public CBaseGameSystem {
public:
    void* m_pConfig;          // +0x18
    void* m_pRuleSet;         // +0x20
    void* m_pActiveProfile;   // +0x28
    bool m_bEnabled;          // +0x30

    CDota_Scalability()
        : m_pConfig(nullptr)
        , m_pRuleSet(nullptr)
        , m_pActiveProfile(nullptr)
        , m_bEnabled(false) {}
};
static_assert(sizeof(CDota_Scalability) == 0x38, "CDota_Scalability size");

template <typename T, typename Base>
class CGameSystemReallocatingFactory {
public:
    virtual Base* CreateGameSystem() {
        T* pSys = static_cast<T*>(g_pMemAlloc->Alloc(sizeof(T)));
        if (pSys) {
            memset(pSys, 0, sizeof(T));
        }
        ::new (pSys) T;
        pSys->SetGameSystemGlobal(pSys);
        return pSys;
    }
};

template class CGameSystemReallocatingFactory<CRespawnAllEntitiesSystem, CRespawnAllEntitiesSystem>;
template class CGameSystemReallocatingFactory<CRagdollLowViolenceManager, CRagdollLowViolenceManager>;
template class CGameSystemReallocatingFactory<CPropData, CPropData>;
template class CGameSystemReallocatingFactory<CDota_Scalability, CDota_Scalability>;
