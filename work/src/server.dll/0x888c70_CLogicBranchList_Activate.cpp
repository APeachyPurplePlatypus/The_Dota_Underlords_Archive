// src: RTTI (.?AVCLogicBranchList@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_logic_branch.h);
//      str ("logic_branch", "logic_branchlist %s refers to entity %s, which is not a logic_branch\n");
//      imp (tier0.dll!DevWarning);
//      public Source SDK game/server/logicentities.cpp CLogicBranchList::Activate.
// Reconstructed Source 2 server CLogicBranchList::Activate (server.dll:0x888c70, 680 B).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_logic_branch.h"
#include "source2/server_entity_name_search.h"
#include "source2/entity_identity_match.h"
#include "source2/entity_spawner.h"

// src: public Source SDK game/server/entitylist.cpp CGlobalEntityList::FindEntityGeneric
inline CBaseEntity* FindEntityGeneric(CBaseEntity* pStart, CUtlSymbolLarge iszName, CBaseEntity* pSearchingEntity,
                                      CBaseEntity* pActivator = nullptr, CBaseEntity* pCaller = nullptr)
{
    const char* pszName = iszName.String();
    CBaseEntity* pEntity = FindEntityByName(pStart, pszName, pSearchingEntity, pActivator, pCaller);
    if (!pEntity) {
        CEntityByClassnameIterator classIter(pStart, pszName, 0, 0);
        pEntity = classIter.Next();
        if (pEntity) {
            return pEntity;
        }
        pEntity = nullptr;
        if (g_pGameRules) {
            pEntity = g_pGameRules->FindNamedEntity(pStart, pszName, pSearchingEntity, pActivator, pCaller);
        }
    }
    return pEntity;
}

// server.dll:0x888c70 (680 B)
void CLogicBranchList::Activate(int nActivateType)
{
    for (int i = 0; i < 16; ++i) {
        CBaseEntity* pEntity = nullptr;
        while ((pEntity = FindEntityGeneric(pEntity, m_nLogicBranchNames[i], this)) != nullptr) {
            if (IdentityClassMatches(pEntity->m_pEntity, "logic_branch")) {
                CLogicBranch* pBranch = static_cast<CLogicBranch*>(pEntity);
                pBranch->AddListener(this);
                CHandle<CBaseEntity> hBranch;
                hBranch.m_Index = GetEntityRefEHandle(pEntity).m_Index;
                m_LogicBranchList.AddToTail(hBranch);
            } else {
                DevWarning("logic_branchlist %s refers to entity %s, which is not a logic_branch\n",
                           LogicBranchDetail::EntityIdentityGetDebugName(m_pEntity),
                           LogicBranchDetail::EntityIdentityGetDebugName(pEntity->m_pEntity));
            }
        }
    }

    CBaseEntity::Activate(nActivateType);
}
