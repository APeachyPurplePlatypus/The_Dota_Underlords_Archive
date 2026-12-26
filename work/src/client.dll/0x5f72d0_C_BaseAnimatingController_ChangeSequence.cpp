// src: RTTI (.?AVC_BaseAnimatingController@@), schema (C_BaseAnimatingController),
//      str "%s:  %f tick(%d) curtime(%f) OnNetworkSequenceChanged seq %d=[%s]\n",
//      "Not Found!", "No model!", "CL", "FCVAR_NEVER_AS_STRING";
//      client.dll:0x5f72d0 (504 B, 3 chunks)
#include "source2/client_base_animating_controller.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier1/convar.h"

extern "C" {
__declspec(dllimport) double Plat_FloatTime(); // src: imp:tier0.dll!Plat_FloatTime
}
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSub); // src: imp:tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z

class CStudioHdr {
public:
    const char* pszName() const; // src: client.dll:0x07bce0
};

extern const char* GetSequenceName(CStudioHdr* pStudioHdr, HSequence hSequence); // src: client.dll:0xaf03f0

extern ConVar g_cvShowAnimState;           // src: client.dll:0x1153b70
extern ConVar g_cvShowAnimStateLog;        // src: client.dll:0x1153c00
extern ConVar g_cvAnimDebugModel;          // src: client.dll:0x1153ca0
extern int32_t g_nClientGeneralLogChannel; // src: client.dll:0x115ac8c

static const LoggingSeverity_t LOG_SEVERITY_MESSAGE = static_cast<LoggingSeverity_t>(1);

static inline CStudioHdr* GetControllerStudioHdr(const C_BaseAnimatingController* pCtrl) {
    const ResourceBindingBase_t* pModel =
        static_cast<const ResourceBindingBase_t*>(pCtrl->m_pSkeletonInstance->m_modelState.m_hModel);
    return pModel ? static_cast<CStudioHdr*>(pModel->m_pData) : nullptr;
}

static inline const char* GetControllerSequenceName(const C_BaseAnimatingController* pCtrl, HSequence hSequence) {
    if (hSequence.m_Value == -1)
        return "Not Found!";
    CStudioHdr* pHdr = GetControllerStudioHdr(pCtrl);
    if (!pHdr)
        return "No model!";
    return GetSequenceName(pHdr, hSequence);
}

static inline bool ShouldLogAnimState(const C_BaseAnimatingController* pCtrl) {
    EntIndex_t entIndex = pCtrl->GetOwner()->GetEntityIndex();
    if (g_cvShowAnimState.GetInt() == entIndex.m_nValue || g_cvShowAnimStateLog.GetInt() == entIndex.m_nValue)
        return true;
    const char* pszFilter = g_cvAnimDebugModel.GetString();
    if (pszFilter && pszFilter[0]) {
        CStudioHdr* pHdr = GetControllerStudioHdr(pCtrl);
        if (pHdr && V_stristr_fast(pHdr->pszName(), pszFilter))
            return true;
    }
    return false;
}

// client.dll:0x5f72d0 (504 B, 3 chunks)
void C_BaseAnimatingController::ChangeSequence(HSequence hSequence) {
    if (ShouldLogAnimState(this)) {
        if (LoggingSystem_IsChannelEnabled(g_nClientGeneralLogChannel, LOG_SEVERITY_MESSAGE)) {
            const char* pszSeqName = GetControllerSequenceName(this, hSequence);
            float flCurTime = ReadClientCurTime();
            LoggingSystem_Log(
                g_nClientGeneralLogChannel,
                LOG_SEVERITY_MESSAGE,
                "%s:  %f tick(%d) curtime(%f) OnNetworkSequenceChanged seq %d=[%s]\n",
                "CL",
                Plat_FloatTime(),
                g_pClientGlobalVars->m_nTickCount,
                flCurTime,
                hSequence.m_Value,
                pszSeqName);
        }
    }

    SetSequence(hSequence, 1);
    m_flCachedSequenceCycleRate = -1.0f;
    m_flCachedGroundSpeed = -1.0f;
    m_flCachedOneMinusLastVisibleCycle = -1.0f;
}
