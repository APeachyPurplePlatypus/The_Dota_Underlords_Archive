// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI CEntityDebugGameSystem CreateGameSystem, server.dll:0x410490 (.?AV?$CGameSystemReallocatingFactory@VCStepSimulationHook@@V1@@@, client.dll:0x2cf040 [76 B, 50 twins across client+server], 0x2ceee0 [62 B])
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

#define CLS CEntityDebugGameSystem
#define SZ 0x2a8
class CLS : public CBaseGameSystem {
public:
    CLS();
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0;
};
static_assert(sizeof(CLS) == SZ, "size");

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
        pSystem->SetGameSystemGlobal(nullptr);
        pSystem->~IGameSystem();
        g_pMemAlloc->Free(pSystem);
    }
};

template class CGameSystemReallocatingFactory<CLS, CLS>;
