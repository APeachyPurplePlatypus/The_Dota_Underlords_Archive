// src: RTTI (.?AVCEnvLightProbeVolume@@, server.dll:0x3b7a40, 117 B)
#include <cstdint>
#include "source2/tier1/utlvector.h"

class ILightProbeVolume_3b7a40 {
public:
    virtual ~ILightProbeVolume_3b7a40() = default;
};

struct CLightProbeManager_3b7a40 {
    uint64_t m_aPrefix[12];
    CUtlVector<ILightProbeVolume_3b7a40*> m_Volumes;
};
static_assert(__builtin_offsetof(CLightProbeManager_3b7a40, m_Volumes) == 0x60, "m_Volumes offset");

extern CLightProbeManager_3b7a40* g_pLightProbeManager;

class CBaseEntity_3b7a40 {
public:
    virtual ~CBaseEntity_3b7a40();
    void BaseUpdateOnRemove();
    uint64_t m_aEntityState[(0x440 - 8) / 8];
};

class CEnvLightProbeVolume : public CBaseEntity_3b7a40, public ILightProbeVolume_3b7a40 {
public:
    void UpdateOnRemove();
};

void CEnvLightProbeVolume::UpdateOnRemove() {
    BaseUpdateOnRemove();
    g_pLightProbeManager->m_Volumes.FindAndFastRemove(static_cast<ILightProbeVolume_3b7a40*>(this));
}
