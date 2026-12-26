// Reconstructed Source 2 Translation Unit: engine_entityio_p23.cpp
// src: server.dll:0xb19140, 0xb191f0, 0xb192b0, 0xb15b40, 0xb15390,
//      0xb15bd0, 0xb1a310, 0xb18510, 0xb18d20, 0xb2d130, 0xbfc990 &
//      client.dll:0xa68240, 0xa682f0, 0xa683b0, 0xa6a580,
//      0xa6acd0, 0xa69410, 0xa67610, 0xa67e20, 0xa5a9b0, 0xc20970.
// Canonical recipe: area=engine/tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#define SOURCE2_UTLSYMBOLLARGE_LEGACY_AGGREGATE 1 // legacy: CUtlSymbolLarge locals filled through out-parameters (work/notes/legacy-header-users.md)
#include "source2/engine_entityio_p23.h"

void CEntityScriptIO::InvokeGlobalScript(const void* pInput) {
    CEntityScriptCallArgs args;
    ParseScriptInput(pInput, true, &args);
    if (!InvokeScriptFunction(1, args.m_pszFuncName, nullptr, args.m_hScope)) {
        if (LoggingSystem_IsChannelEnabled(g_nEntityIOLogChannel, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_nEntityIOLogChannel, static_cast<LoggingSeverity_t>(2), "Entity I/O attempted to invoke unknown global script function \"%s\"!\n", args.m_pszFuncName);
        }
    }
    IScriptVMRelease* pVM = g_pEntityScriptVM;
    pVM->ReleaseValue(args.m_hScope);
    pVM->ReleaseValue(args.m_hArgTable);
    if (args.m_pKeyValues) {
        CKeyValuesDeleteOps::DeleteKeyValues(args.m_pKeyValues);
    }
}

void CEntityScriptIO::InvokePrivateScript(const void* pInput) {
    CEntityScriptCallArgs args;
    ParseScriptInput(pInput, true, &args);
    if (!InvokeScriptFunction(0, args.m_pszFuncName, nullptr, args.m_hScope)) {
        if (LoggingSystem_IsChannelEnabled(g_nEntityIOLogChannel, static_cast<LoggingSeverity_t>(2))) {
            const char* pszEnt = GetIdentityDebugName(m_pEntity);
            LoggingSystem_Log(g_nEntityIOLogChannel, static_cast<LoggingSeverity_t>(2), "Entity I/O attempted to invoke unknown private script function \"%s\" on entity \"%s\"!\n", args.m_pszFuncName, pszEnt);
        }
    }
    IScriptVMRelease* pVM = g_pEntityScriptVM;
    pVM->ReleaseValue(args.m_hScope);
    pVM->ReleaseValue(args.m_hArgTable);
    if (args.m_pKeyValues) {
        CKeyValuesDeleteOps::DeleteKeyValues(args.m_pKeyValues);
    }
}

void CEntityScriptIO::InvokePrivateOrGlobalScript(const void* pInput) {
    if (!g_pEntityScriptVM) {
        return;
    }
    CEntityScriptCallArgs args;
    ParseScriptInput(pInput, true, &args);
    if (!InvokeScriptFunction(2, args.m_pszFuncName, nullptr, args.m_hScope)) {
        if (LoggingSystem_IsChannelEnabled(g_nEntityIOLogChannel, static_cast<LoggingSeverity_t>(2))) {
            const char* pszEnt = GetIdentityDebugName(m_pEntity);
            LoggingSystem_Log(g_nEntityIOLogChannel, static_cast<LoggingSeverity_t>(2), "Entity I/O attempted to invoke unknown private or global script function \"%s\" on entity \"%s\"!\n", args.m_pszFuncName, pszEnt);
        }
    }
    IScriptVMRelease* pVM = g_pEntityScriptVM;
    pVM->ReleaseValue(args.m_hScope);
    pVM->ReleaseValue(args.m_hArgTable);
    if (args.m_pKeyValues) {
        CKeyValuesDeleteOps::DeleteKeyValues(args.m_pKeyValues);
    }
}

uint64_t CEntityScriptIO::EnsureScriptInstance() {
    if (!m_pEntity->m_nReserved28) {
        m_pEntity->m_nReserved28 = CreateEntityScriptInstance(&g_EntityScriptRegistry, this, nullptr);
    }
    return m_pEntity->m_nReserved28;
}

void CEntityScriptIO::AttachScriptInstance(void* pArg) {
    m_pEntity->m_nReserved28 = CreateEntityScriptInstance(&g_EntityScriptRegistry, this, pArg);
}

void* CEntityScriptIO::QueryScriptHandle(void* pOut) {
    QueryIdentityHandle(&g_pEntityScriptHost->m_Handles, pOut, m_pEntity);
    return pOut;
}

int32_t CEntityIdentityLinkOps::LinkAndNotify(IEntityLinkCallback* pCallback) {
    RegisterEntityIdentityLink(g_pEntitySystemLinkOwner, this);
    int32_t nRes = pCallback->OnLinked(this, &g_EntityLinkNotifyTag);
    if (nRes == 0) {
        return 0;
    }
    CUtlSymbolLarge sym = { m_name };
    NotifyNameChanged(&sym, true);
    return nRes;
}

void CEntityIdentityLinkOps::ClearDataObjectType(int32_t nFlagBit) {
    uint32_t nBit = 1u << nFlagBit;
    if ((m_fDataObjectTypes & nBit) != 0) {
        OnEntityDataObjectCleared(g_pEntitySystemLinkOwner, nFlagBit, m_pInstance);
        m_fDataObjectTypes &= ~nBit;
    }
}

void CEntityIdentityLinkOps::SetEntityName(const char* pszName) {
    CUtlSymbolLarge sym;
    AllocEntityNameSymbol(g_pEntitySystemLinkOwner, &sym, pszName);
    CUtlSymbolLarge symCopy = sym;
    NotifyNameChanged(&symCopy, false);
}

void EnqueueEntityWorkNode(void* pTarget) {
    CEntityWorkNode* pNode = AllocEntityWorkNode(&g_EntityWorkPool);
    pNode->m_pTarget = pTarget;
    PushEntityWorkNode(&g_EntityWorkQueue, pNode);
}

void InitGlobalAllocatorSingleton() {
    g_pGlobalSingletonInstance = CreateGlobalSingletonImpl(&g_GlobalSingletonDescriptor);
}
