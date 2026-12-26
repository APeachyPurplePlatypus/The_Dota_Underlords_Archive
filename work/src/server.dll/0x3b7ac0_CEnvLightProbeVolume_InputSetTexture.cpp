// src: RTTI (.?AVCEnvLightProbeVolume@@, server.dll:0x3b7ac0, 160 B)
#define GAME_DLL
#include "source2/networkvar.h"

struct CVariant_3b7ac0 {
    const char* m_pszValue;
    uint16_t m_nType;
    void ToString(char* pBuf, int32_t nBufSize) const;
};

struct CResourceSystem_3b7ac0 {
    void FindOrCreateResource(uint64_t* pOut, const char* pszName);
};

extern char g_szVariantTempBuf[0x200];
extern CResourceSystem_3b7ac0* g_pResourceSystem;

class CEnvLightProbeVolume_3b7ac0 {
public:
    using ThisClass = CEnvLightProbeVolume_3b7ac0;
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    void InputSetTexture(void* pActivator, void* pCaller, int32_t nOutputId, const CVariant_3b7ac0* pValue);

    uint64_t m_aEntityFields[(0x1430 - 8) / 8];
    CNetworkVar(uint64_t, m_hTexture);
};
static_assert(offsetof(CEnvLightProbeVolume_3b7ac0, m_hTexture) == 0x1430, "m_hTexture offset");

void CEnvLightProbeVolume_3b7ac0::InputSetTexture(void* pActivator, void* pCaller, int32_t nOutputId, const CVariant_3b7ac0* pValue) {
    (void)pActivator;
    (void)pCaller;
    (void)nOutputId;
    const char* pszName;
    if (pValue->m_nType == 0x1e) {
        pszName = pValue->m_pszValue;
    } else if (pValue->m_nType == 2) {
        pszName = pValue->m_pszValue ? pValue->m_pszValue : "";
    } else {
        pValue->ToString(g_szVariantTempBuf, 0x200);
        pszName = g_szVariantTempBuf;
    }
    uint64_t hRes;
    g_pResourceSystem->FindOrCreateResource(&hRes, pszName);
    uint64_t hVal = hRes;
    m_hTexture = hVal;
}
