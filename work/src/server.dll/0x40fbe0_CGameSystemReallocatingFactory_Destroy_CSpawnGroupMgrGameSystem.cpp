// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI [IGameSystem as second base at +8; shipped adjusts pSystem-8] (.?AV?$CGameSystemReallocatingFactory@VCStepSimulationHook@@V1@@@, client.dll:0x2cf040 [76 B, 50 twins across client+server], 0x2ceee0 [62 B])
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Free(void* pMem); // slot 5 (+0x28)
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

class IGameSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual void SetGameSystemGlobal(IGameSystem* pSystem); // slot 35 (+0x118)
    virtual void v36(); virtual void v37();
    virtual ~IGameSystem(); // slot 38 (+0x130)
};

class CBaseGameSystem : public IGameSystem {
public:
    void* m_pOwner;
    void* m_pState;
};

#define CLS CSpawnGroupMgrGameSystem
#define SZ 0x40
class CPrimaryBase { public: virtual void PrimaryV0(); };
class CLS : public CPrimaryBase, public CBaseGameSystem {
public:
    CLS();
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
};

template <typename T, typename TBase>
class CGameSystemReallocatingFactory {
public:
    virtual TBase* CreateGameSystem() {
        T* pSystem = static_cast<T*>(g_pMemAlloc->Alloc(sizeof(T)));
        if (pSystem) {
            memset(pSystem, 0, sizeof(T));
        }
        new (pSystem) T;
        pSystem->SetGameSystemGlobal(pSystem);
        return pSystem;
    }

    virtual void DestroyGameSystem(IGameSystem* pSystem) {
        T* pT = static_cast<T*>(pSystem);
        pT->SetGameSystemGlobal(nullptr);
        pT->~T();
        g_pMemAlloc->Free(pT);
    }
};

template class CGameSystemReallocatingFactory<CLS, CLS>;
