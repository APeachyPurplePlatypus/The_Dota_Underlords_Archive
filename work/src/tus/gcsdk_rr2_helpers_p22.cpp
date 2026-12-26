// Reconstructed Source 2 Translation Unit: gcsdk_rr2_helpers_p22.cpp
// src: RTTI (.?AVCProtoBufPtrMsg@GCSDK@@, .?AVCProtoBufGCClientSendHandler@GCSDK@@);
//      verified across server.dll >= 0xb0fe80 and client.dll >= 0xa44650.
// Canonical recipe: area=gcsdk (`14.29.30037`, `--profile valve`,
//                   `/Iwork/include /Iwork/include/source2 /Iwork/vendor/protobuf-3.5.1/src /Iwork/protos/gen`).

#include "source2/gcsdk_rr2_helpers_p22.h"

bool CWildcardTreeNode::BMatchesSelf(const char* pszPattern) const {
    const char* pszName = m_pszName ? m_pszName : "";
    return V_CompareNameWithWildcards(pszPattern, pszName, false) == 0;
}

bool CEntityIdentityWildcard::BMatchesName(const char* pszPattern) const {
    if (pszPattern && pszPattern[0] == '!') {
        return g_pEntityNameLookup->FindEntityBySpecialName(pszPattern, nullptr, nullptr, nullptr) == m_pInstance;
    }
    const char* pszName = m_name ? m_name : "";
    return V_CompareNameWithWildcards(pszPattern, pszName, false) == 0;
}

CScriptScopeBindingSimple::CScriptScopeBindingSimple(void* pOwner)
    : m_pOwner(pOwner) {
    IScriptVMRegistrar* pVM = g_pScriptVMRegistrar;
    m_hScriptInstance = pVM->RegisterInstance(GetScriptSimpleBindingDesc(), this);
}

CScriptScopeBindingNamed::CScriptScopeBindingNamed(void* pOwner)
    : m_pszName(nullptr)
    , m_pszScope(nullptr)
    , m_pszExtra(nullptr)
    , m_bActive(false)
    , m_pOwner(pOwner) {
    IScriptVMRegistrar* pVM = g_pScriptVMRegistrar;
    m_hScriptInstance = pVM->RegisterInstance(GetScriptNamedBindingDesc(), this);
}

namespace GCSDK {

void CRTimeClockOps::UpdateRealTime() {
    uint32_t nPrev = g_nRTimeCurrent;
    uint32_t nNow = static_cast<uint32_t>(time(nullptr));
    g_nRTimeCurrent = nNow;
    if (nNow < nPrev) {
        g_SpewGroupSystem.EmitInfo(1, 1, "Warning: system time went backward by %d seconds\n", nPrev - nNow);
    }
    if (g_nRTimeCurrent - g_nRTimeLastFormatted >= 1u) {
        GCSDKSystemTime_t st;
        GetLocalTime(&st);
        GetTimeFormatA(0x400u, 0u, &st, "HH:mm:ss", g_szRTimeCurTime, 16);
        GetDateFormatA(0x400u, 0u, &st, "MM/dd/yy", g_szRTimeCurDate, 16);
        g_nRTimeLastFormatted = g_nRTimeCurrent;
    }
}

void SendProtoBufPtrMsg(void* pMsg, uint32_t eMsg) {
    CGCClientSOHandler* pClient = g_pGCClientPtrMsg;
    CProtoBufPtrMsg msg(eMsg, pMsg);
    CProtoBufGCClientSendHandler handler(pClient);
    SendProtoBufMsgBase(&msg, handler);
}

} // namespace GCSDK

namespace rr2 {

void CResponseRuleBuilder::CommitRule() {
    m_pDB->AddRule(m_pCurRule);
    m_pCurRule = nullptr;
}

void CResponseRuleBuilder::SetResponse(IResponseAction* pNewResponse) {
    ResponseRuleElem* pRule = m_pCurRule;
    if (pRule->m_pResponse) {
        delete pRule->m_pResponse;
    }
    pRule->m_pResponse = pNewResponse;
}

} // namespace rr2
