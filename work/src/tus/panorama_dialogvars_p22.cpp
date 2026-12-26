// Reconstructed Source 2 Translation Unit: panorama_dialogvars_p22.cpp
// src: client.dll:0xafe340..0xafe8a0 (7 CPanel2D::SetDialogVariable* VProf-instrumented overloads).
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/panorama_dialogvars_p22.h"

namespace panorama {

static inline IUIEngineDialogVarAccess* GetDialogVarEngine() {
    return static_cast<IUIEngineDialogVarAccess*>(static_cast<void*>(g_pUIEngine));
}

void CPanel2DDialogVarOps::SetDialogVariable(const char* pszVar, const char* pszVal) {
    int nVProf = g_VProfCurrentProfile.m_nEnabled;
    if (nVProf) {
        g_VProfCurrentProfile.EnterScope("CPanel2D::SetDialogVariable - char *", 0, "PanoramaUI", false, 4);
    }
    IDialogVariableStore* pStore = GetDialogVarEngine()->GetDialogVariableStore();
    pStore->SetDialogVariableString(UIPanel(), pszVar, pszVal);
    if (nVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

void CPanel2DDialogVarOps::SetDialogVariable(const char* pszVar, const CUtlString& sVal) {
    const char* pszVal = sVal.m_pString ? sVal.m_pString : "";
    int nVProf = g_VProfCurrentProfile.m_nEnabled;
    if (nVProf) {
        g_VProfCurrentProfile.EnterScope("CPanel2D::SetDialogVariable - char *", 0, "PanoramaUI", false, 4);
    }
    IDialogVariableStore* pStore = GetDialogVarEngine()->GetDialogVariableStore();
    pStore->SetDialogVariableString(UIPanel(), pszVar, pszVal);
    if (nVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

void CPanel2DDialogVarOps::SetDialogVariable(const char* pszVar, int32_t nVal) {
    int nVProf = g_VProfCurrentProfile.m_nEnabled;
    if (nVProf) {
        g_VProfCurrentProfile.EnterScope("CPanel2D::SetDialogVariable - int", 0, "PanoramaUI", false, 4);
    }
    IDialogVariableStore* pStore = GetDialogVarEngine()->GetDialogVariableStore();
    pStore->SetDialogVariableInt32(UIPanel(), pszVar, nVal);
    if (nVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

void CPanel2DDialogVarOps::SetDialogVariableTime(const char* pszVar, int64_t nTime) {
    int nVProf = g_VProfCurrentProfile.m_nEnabled;
    if (nVProf) {
        g_VProfCurrentProfile.EnterScope("CPanel2D::SetDialogVariable - time", 0, "PanoramaUI", false, 4);
    }
    IDialogVariableStore* pStore = GetDialogVarEngine()->GetDialogVariableStore();
    pStore->SetDialogVariableTime(UIPanel(), pszVar, nTime);
    if (nVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

void CPanel2DDialogVarOps::SetDialogVariableFloat(const char* pszVar, float flVal) {
    int nVProf = g_VProfCurrentProfile.m_nEnabled;
    if (nVProf) {
        g_VProfCurrentProfile.EnterScope("CPanel2D::SetDialogVariableFloat", 0, "PanoramaUI", false, 4);
    }
    IDialogVariableStore* pStore = GetDialogVarEngine()->GetDialogVariableStore();
    pStore->SetDialogVariableFloat(UIPanel(), pszVar, flVal);
    if (nVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

void CPanel2DDialogVarOps::SetDialogVariableInt(const char* pszVar, int64_t nVal) {
    int nVProf = g_VProfCurrentProfile.m_nEnabled;
    if (nVProf) {
        g_VProfCurrentProfile.EnterScope("CPanel2D::SetDialogVariableInt", 0, "PanoramaUI", false, 4);
    }
    IDialogVariableStore* pStore = GetDialogVarEngine()->GetDialogVariableStore();
    pStore->SetDialogVariableInt64(UIPanel(), pszVar, nVal);
    if (nVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

void CPanel2DDialogVarOps::SetDialogVariableUint(const char* pszVar, uint64_t nVal) {
    int nVProf = g_VProfCurrentProfile.m_nEnabled;
    if (nVProf) {
        g_VProfCurrentProfile.EnterScope("CPanel2D::SetDialogVariableUint", 0, "PanoramaUI", false, 4);
    }
    IDialogVariableStore* pStore = GetDialogVarEngine()->GetDialogVariableStore();
    pStore->SetDialogVariableUint64(UIPanel(), pszVar, nVal);
    if (nVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

} // namespace panorama
