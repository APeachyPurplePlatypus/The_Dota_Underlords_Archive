// src: RTTI (.?AVCEnvLightProbeVolume@@, server.dll:0x3b7b60, 57 B)
#define GAME_DLL
#include "source2/networkvar.h"

class CEnvLightProbeVolume {
public:
    using ThisClass = CEnvLightProbeVolume;
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    void InputDisable(void* pInputData);

    uint8_t m_aEntityFields[0x1451];
    CNetworkVar(bool, m_bDisabled);
};
static_assert(offsetof(CEnvLightProbeVolume, m_bDisabled) == 0x1459, "m_bDisabled offset");

void CEnvLightProbeVolume::InputDisable(void* pInputData) {
    (void)pInputData;
    m_bDisabled = true;
}
