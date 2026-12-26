// src: RTTI (.?AVCEnvCombinedLightProbeVolume@@, server.dll:0x3b2510, 117 B)
#include <cstdint>
#include "source2/tier1/utlvector.h"

class ILightProbeVolume_3b2510 {
public:
    virtual ~ILightProbeVolume_3b2510() = default;
};

struct CLightProbeManager_3b2510 {
    uint64_t m_aPrefix[12];
    CUtlVector<ILightProbeVolume_3b2510*> m_Volumes;
};
static_assert(__builtin_offsetof(CLightProbeManager_3b2510, m_Volumes) == 0x60, "m_Volumes offset");

extern CLightProbeManager_3b2510* g_pLightProbeManager;

class CBaseEntity_3b2510 {
public:
    virtual ~CBaseEntity_3b2510();
    void BaseUpdateOnRemove();
    uint64_t m_aEntityState[(0x520 - 8) / 8];
};

class CEnvCombinedLightProbeVolume : public CBaseEntity_3b2510, public ILightProbeVolume_3b2510 {
public:
    void UpdateOnRemove();
};

void CEnvCombinedLightProbeVolume::UpdateOnRemove() {
    BaseUpdateOnRemove();
    g_pLightProbeManager->m_Volumes.FindAndFastRemove(static_cast<ILightProbeVolume_3b2510*>(this));
}
