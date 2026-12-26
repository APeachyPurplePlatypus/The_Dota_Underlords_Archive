// src: RTTI (.?AVCEnvCubemap@@, server.dll:0x3b4670, 85 B)
#define GAME_DLL
#include "source2/networkvar.h"

class CBaseToggle_3b4670 {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    void BaseSpawn();
    uint64_t m_aEntityState[(0x568 - 8) / 8];
};

class CEnvCubemap_3b4670 : public CBaseToggle_3b4670 {
public:
    using ThisClass = CEnvCubemap_3b4670;
    void Spawn();

    bool m_bStartDisabled;
    uint8_t m_aCubemapConfig[0x578 - 0x569];
    CNetworkVar(bool, m_bDisabled);
};
static_assert(offsetof(CEnvCubemap_3b4670, m_bStartDisabled) == 0x568, "start disabled");
static_assert(offsetof(CEnvCubemap_3b4670, m_bDisabled) == 0x578, "disabled");

void CEnvCubemap_3b4670::Spawn() {
    BaseSpawn();
    m_bDisabled = !m_bStartDisabled;
}
