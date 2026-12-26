// src: RTTI (7 server.dll <=64B RTTI classes, 7 RVAs / 246 B, 1 exact-refs);
//      reads existing frozen headers read-only (0 frozen-header edits, 0 shadow structs).
// Reconstructed Source 2 server <=64B RTTI leaf methods.
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_rtti_leaves_ops.h"

using namespace ServerRTTILeavesDetail;

// server.dll:0x92ba70 (58 B, exact-refs) - CPVSManager::MergePVSExt
void CPVSManagerOps::MergePVSExt(uint32_t nWorldId, void* pArg1, void* pArg2, int32_t nFlags) {
    IPVS* pPvs = GetPVS(nWorldId);
    if (pPvs) {
        static_cast<IPVSExt*>(pPvs)->MergePVSExt(pArg1, pArg2, nFlags);
    }
}

// server.dll:0x220ca0 (31 B) - CDAC_Item_AnessixsGift::EndAbility
void CDAC_Item_AnessixsGiftOps::EndAbility() {
    RefreshIntrinsicModifier();
    LeafAnessixBaseEnd(this);
}

// server.dll:0x29d6c0 (31 B) - CDAC_Modifier_Poison::OnDestroy
void CDAC_Modifier_PoisonOps::OnDestroy() {
    P27();
    LeafPoisonFinishDestroy(this);
}

// server.dll:0x3b8700 (31 B) - CFuncNavObstruction::Spawn
void CFuncNavObstructionOps::Spawn() {
    BaseSpawn();
    Server_WearableUpdateCollisionBounds(&m_Collision);
}

// server.dll:0x7223d0 (21 B) - CGameJobSystem::Shutdown
void CServerGameJobSystemOps::Shutdown() {
    LeafFlushJobQueue(LeafGetJobQueue());
}

// server.dll:0x99aee0 (21 B) - CInventoryManager::ResetSubsystem
void CInventoryManagerOps::ResetSubsystem() {
    LeafResetInventorySubsystem(LeafGetInventorySubsystem());
}

// server.dll:0x2a4eb0 (53 B) - CTalentFactoryDictionary::LookupFactoryName
const char* CTalentFactoryDictionaryOps::LookupFactoryName(const char* pszName) {
    uint16_t nSymOut;
    uint16_t nSym = *LeafSymTableFind(&m_Factories.m_SymbolTable, &nSymOut, pszName);
    return LeafSymTableString(&m_Factories.m_SymbolTable, &nSym);
}
