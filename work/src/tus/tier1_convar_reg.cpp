// src: src/tier1/convar.cpp (`host.dll:0x2a24d0`, `0x2a2b00` 3-ch, `0x2a2c30`, `0x2a7bb0` — 3-DLL shared)
// Reconstructed Source 2 Translation Unit: tier1/convar_reg.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/tier1_convar_reg.h"

static uint64_t s_nCVarFlagTier1;                           // src: host.dll:0x3a90e0
static bool s_bCVarRegisteredTier1;                         // src: host.dll:0x3a90e8
static int s_nCVarDLLIdentifierTier1;                       // src: host.dll:0x397768
static ConCommandRegBase* s_pConCommandBasesTier1;          // src: host.dll:0x3a8fb0
static IConCommandBaseAccessor* s_pConCommandAccessorTier1; // src: host.dll:0x3a8fb8
static DeferredConVarRefNode_t* s_pDeferredConVarRefsTier1; // src: host.dll:0x3a8fc0

bool CDefaultAccessor::RegisterConCommandBase(ConCommandRegBase* pVar) { // src: host.dll:0x2a24d0 (24B x3)
    g_pCVarTier1->RegisterConCommand(pVar);
    return true;
}

void ConVar_RegisterTier1(uint64_t nCVarFlag, IConCommandBaseAccessor* pAccessor) { // src: host.dll:0x2a2b00 (295B 3-ch x3)
    if (!g_pCVarTier1 || s_bCVarRegisteredTier1) {
        return;
    }
    s_nCVarFlagTier1 = nCVarFlag;
    s_bCVarRegisteredTier1 = true;
    s_nCVarDLLIdentifierTier1 = g_pCVarTier1->AllocateDLLIdentifier();
    s_pConCommandAccessorTier1 = pAccessor ? pAccessor : &s_DefaultAccessorTier1;

    ConCommandRegBase* pCur = s_pConCommandBasesTier1;
    while (pCur) {
        ConCommandRegBase* pNext = pCur->m_pNext;
        pCur->AddFlags(s_nCVarFlagTier1);
        pCur->Init();
        pCur = pNext;
    }

    g_pCVarTier1->ProcessQueuedMaterialThreadConVarSets();
    g_pCVarTier1->RegisterConCommandCallbacks();

    DeferredConVarRefNode_t* pRefNode = s_pDeferredConVarRefsTier1;
    s_pConCommandBasesTier1 = nullptr;
    s_pDeferredConVarRefsTier1 = nullptr;
    while (pRefNode) {
        DeferredConVarRefNode_t* pNextRef = pRefNode->m_pNext;
        if (pRefNode->m_pRef != nullptr) {
            const char* pszName = pRefNode->m_Name.m_pString ? pRefNode->m_Name.m_pString : "";
            pRefNode->m_pRef->Init(pszName, pRefNode->m_bIgnoreMissing);
        }
        delete pRefNode;
        pRefNode = pNextRef;
    }
}

void ConVar_UnregisterTier1() { // src: host.dll:0x2a2c30 (81B x3)
    if (!g_pCVarTier1 || !s_bCVarRegisteredTier1) {
        return;
    }
    g_pCVarTier1->UnregisterConCommandCallbacks(s_nCVarDLLIdentifierTier1);
    g_pCVarTier1->UnregisterConCommands(s_nCVarDLLIdentifierTier1);
    s_nCVarDLLIdentifierTier1 = -1;
    s_bCVarRegisteredTier1 = false;
}

void RegisterSchemaModuleOnceTier1() { // src: host.dll:0x2a7bb0 (42B x3)
    if (g_pSchemaSystemTier1 && !s_bSchemaModuleRegisteredTier1) {
        RegisterSchemaModuleInternal(g_pSchemaSystemTier1);
        s_bSchemaModuleRegisteredTier1 = true;
    }
}
