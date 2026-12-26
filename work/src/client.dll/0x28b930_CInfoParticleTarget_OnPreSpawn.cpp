// src: RTTI (.?AVCInfoParticleTarget@@ in client.dll;
//      str "Warning! Can't specify mins/maxs for point entities! (%s)\n" @ 0xd60708)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_point_entity.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

struct CInfoParticleTargetHelpers {
    static bool KVHasKey(CEntityKeyValues* pKV, uint32_t nHash);                      // src: client.dll:0xa62440
    static void KVRemoveKey(CEntityKeyValues* pKV, uint32_t nHash);                   // src: client.dll:0xa62a70
    static void EntityInstancePreSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540
};

class CInfoParticleTarget : public C_PointEntity {
public:
    void OnPreSpawn(CEntityKeyValues* pKV);
};

// src: RTTI + str (client.dll:0x28b930, 202 B)
void CInfoParticleTarget::OnPreSpawn(CEntityKeyValues* pKV) {
    if (CInfoParticleTargetHelpers::KVHasKey(pKV, 0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        CInfoParticleTargetHelpers::KVRemoveKey(pKV, 0xb20e433du);
    }
    if (CInfoParticleTargetHelpers::KVHasKey(pKV, 0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        CInfoParticleTargetHelpers::KVRemoveKey(pKV, 0x158de25fu);
    }
    CInfoParticleTargetHelpers::EntityInstancePreSpawn(this, pKV);
    Spawn(pKV);
    m_iEFlags |= 0x80;
}
