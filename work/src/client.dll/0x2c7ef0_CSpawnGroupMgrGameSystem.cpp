// src: RTTI (.?AVCSpawnGroupMgrGameSystem@@ in client.dll; imp:tier0.dll!g_pMemAlloc)
// Reconstructed Source 2 CSpawnGroupMgrGameSystem methods (2 RVAs in client.dll):
//   GetEntityDesc (0x2cc390, 67 B), Shutdown (0x2c7ef0, 133 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/spawngroup_mgr.h"

class ISpawnGroupWorldInfo {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void GetSpawnGroupDesc(SpawnGroupEntityDesc_t* pOut, uint32_t hSpawnGroup); // slot 36 (+0x120)
};

struct SpawnGroupEntitySys_t {
    uint8_t m_OpaqueHead[0x20b8];       // +0x0000..+0x20b8 // RULE-EXCEPTION: filler-member, opaque CGameEntitySystem prefix before m_pSpawnGroupWorld (+0x20b8)
    ISpawnGroupWorldInfo* m_pWorldInfo; // +0x20b8
};
static_assert(offsetof(SpawnGroupEntitySys_t, m_pWorldInfo) == 0x20b8, "m_pWorldInfo offset");
extern SpawnGroupEntitySys_t* g_pSpawnGroupEntitySys; // src: client.dll:0x118d6b0

struct CSpawnGroupShutdownHelpers {
    static void BaseShutdown(); // src: client.dll:0x7d08a0
};

// client.dll:0x2cc390 (67 B)
SpawnGroupEntityDesc_t CSpawnGroupMgrGameSystem::GetEntityDesc(uint32_t hSpawnGroup) {
    SpawnGroupEntityDesc_t out;
    if (g_pSpawnGroupEntitySys && g_pSpawnGroupEntitySys->m_pWorldInfo) {
        g_pSpawnGroupEntitySys->m_pWorldInfo->GetSpawnGroupDesc(&out, hSpawnGroup);
        return out;
    }
    out.m_pDesc = nullptr;
    return out;
}

// client.dll:0x2c7ef0 (133 B)
void CSpawnGroupMgrGameSystem::Shutdown() {
    m_vecQueueA.Purge();
    m_vecQueueB.Purge();
    CSpawnGroupShutdownHelpers::BaseShutdown();
}
