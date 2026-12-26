// src: RTTI (.?AV?$CGameSystemReallocatingFactory@VCAimTargetManager@@V1@@@,
//            .?AV?$CGameSystemReallocatingFactory@VCGlowManager@@V1@@@,
//            .?AV?$CGameSystemReallocatingFactory@VCDOTA_GlobalLight@@V1@@@,
//            .?AV?$CGameSystemReallocatingFactory@VCPhysicsHook@@V1@@@,
//            .?AV?$CGameSystemReallocatingFactory@VCSpawnGroupCompletionCallbackGameSystem@@V1@@@)
// Reconstructed Source 2 CGameSystemReallocatingFactory<T, Base>::CreateGameSystem()
// across client.dll & server.dll (102 B & 108 B straight-line factories).
// Compiler: MSVC 14.16 (`--profile valve --toolset 14.16`)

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
    void* m_pNext;
};
static_assert(sizeof(CBaseGameSystem) == 0x18, "CBaseGameSystem size");

template <typename T>
struct CUtlVector {
    int32_t m_Size;
    T* m_pElements;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    CUtlVector()
        : m_Size(0)
        , m_pElements(nullptr)
        , m_nAllocationCount(0)
        , m_nGrowSize(0) {}
};
static_assert(sizeof(CUtlVector<void*>) == 0x18, "CUtlVector size");

// client.dll:0x2cfaf0; server.dll:0x410780 (102 B)
class CAimTargetManager : public CBaseGameSystem {
public:
    CUtlVector<void*> m_Targets; // +0x18
};
static_assert(sizeof(CAimTargetManager) == 0x30, "CAimTargetManager size");

// client.dll:0x868e10 (102 B)
class CGlowManager : public CBaseGameSystem {
public:
    CUtlVector<void*> m_GlowObjects; // +0x18
};
static_assert(sizeof(CGlowManager) == 0x30, "CGlowManager size");

// client.dll:0x98f2d0 (102 B)
class CDOTA_GlobalLight : public CBaseGameSystem {
public:
    CUtlVector<void*> m_LightEntries; // +0x18
};
static_assert(sizeof(CDOTA_GlobalLight) == 0x30, "CDOTA_GlobalLight size");

// server.dll:0x8ca530 (102 B)
class CPhysicsHook : public CBaseGameSystem {
public:
    CUtlVector<void*> m_Hooks; // +0x18
};
static_assert(sizeof(CPhysicsHook) == 0x30, "CPhysicsHook size");

// client.dll:0x71cd50; server.dll:0x76a590 (108 B)
class CSpawnGroupCompletionCallbackGameSystem : public CBaseGameSystem {
public:
    CUtlVector<void*> m_Callbacks; // +0x18
    int32_t m_nNextHandle;         // +0x30
    int32_t m_nReserved;           // +0x34

    CSpawnGroupCompletionCallbackGameSystem()
        : m_nNextHandle(0) {}
};
static_assert(sizeof(CSpawnGroupCompletionCallbackGameSystem) == 0x38, "CSpawnGroupCompletionCallbackGameSystem size");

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

template class CGameSystemReallocatingFactory<CAimTargetManager, CAimTargetManager>;
template class CGameSystemReallocatingFactory<CGlowManager, CGlowManager>;
template class CGameSystemReallocatingFactory<CDOTA_GlobalLight, CDOTA_GlobalLight>;
template class CGameSystemReallocatingFactory<CPhysicsHook, CPhysicsHook>;
template class CGameSystemReallocatingFactory<CSpawnGroupCompletionCallbackGameSystem, CSpawnGroupCompletionCallbackGameSystem>;
