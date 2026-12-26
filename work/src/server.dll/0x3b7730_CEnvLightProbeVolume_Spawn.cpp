// src: RTTI (.?AVCEnvLightProbeVolume@@, server.dll:0x3b7730, 85 B)
#define GAME_DLL
#include "source2/networkvar.h"

class CBaseToggle_3b7730 {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    void BaseSpawn();
    uint64_t m_aEntityState[(0x1448 - 8) / 8];
};

class CEnvLightProbeVolume : public CBaseToggle_3b7730 {
public:
    using ThisClass = CEnvLightProbeVolume;
    void Spawn();

    bool m_bStartDisabled;
    uint8_t m_aVolumeConfig[0x1459 - 0x1449];
    CNetworkVar(bool, m_bDisabled);
};
static_assert(offsetof(CEnvLightProbeVolume, m_bStartDisabled) == 0x1448, "start disabled");
static_assert(offsetof(CEnvLightProbeVolume, m_bDisabled) == 0x1459, "disabled");

void CEnvLightProbeVolume::Spawn() {
    BaseSpawn();
    m_bDisabled = !m_bStartDisabled;
}
