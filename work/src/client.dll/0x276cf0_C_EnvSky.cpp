// src: RTTI (.?AVC_EnvSky@@ in client.dll:0x276cf0, 0x276dc0, 0x276f90)
// Reconstructed C_EnvSky methods: ~C_EnvSky, OnPostData, OnSpawn.

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_env_sky.h"

static inline CEnvSkyRenderComponent* GetEnvSkyRenderComponent(CEntityIdentity* pIdent, int32_t nSlot) {
    CEnvSkyEntityIdentityView* pView = static_cast<CEnvSkyEntityIdentityView*>(static_cast<void*>(pIdent));
    uint8_t* pBase = pView->m_pComponentBase;
    if (pBase) {
        uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[nSlot];
        if (nOffset != 0xFFFFu) {
            return *static_cast<CEnvSkyRenderComponent**>(static_cast<void*>(pBase + nOffset));
        }
    }
    return nullptr;
}

C_EnvSky::~C_EnvSky() {}

void C_EnvSky::OnPostData() {
    BaseModelOnPostData();

    CEnvSkyDelegate fn;
    fn.m_pFunction = &EnvSky_OnRenderCallback;
    fn.m_pObject = DacInputGetPanelHandle(this);

    CEnvSkyRenderComponent* pRender = GetEnvSkyRenderComponent(m_pEntity, g_nEnvSkyRenderComponentIdx);
    m_hRenderCallback = pRender->RegisterRenderCallback(&fn, 0);
}

void C_EnvSky::OnSpawn(CEntityKeyValues* pKV) {
    EnvSky_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
    bool bEnabled = !m_bStartDisabled;
    if (m_bEnabled != bEnabled) {
        m_bEnabled = bEnabled;
    }
}
