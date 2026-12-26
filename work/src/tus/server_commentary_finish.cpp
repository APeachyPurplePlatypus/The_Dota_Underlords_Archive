// src: str "commentary_cvarsnotchanging\n"; public Source SDK game/server/commentarysystem.cpp (CPointCommentaryNode::FinishCommentary,
//      GetCommentaryPlayer); think context 0x8a4fff37 = the token of the SDK's s_pCommentaryUpdateViewThink "CommentaryUpdateViewThink".
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/client_entities.h"
#include "source2/server_commentary_system.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/server_entity_think.h"
#include "source2/server_point_commentary.h"
#include "include/server_gpglobals.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CPointCommentaryNode, m_bActive);

static const ThinkContextToken s_CommentaryUpdateViewThink(0x8a4fff37); // "CommentaryUpdateViewThink"

// src: public Source SDK util.cpp UTIL_PlayerByIndex; the null results stay apart (as in server.dll:0x96c820)
static inline CBasePlayer* PlayerByIndex(int nPlayer)
{
    if (gpGlobals->m_nMaxClients < nPlayer) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = IdentityByIndex(&g_pWorldEntitySystem->m_EntityList, nPlayer);
    return ToBasePlayer(pIdentity ? pIdentity->m_pInstance : nullptr);
}

static inline CBasePlayer* UTIL_GetLocalPlayer()
{
    if (gpGlobals->m_nMaxClients > 1) {
        return nullptr;
    }
    return PlayerByIndex(1);
}

static inline CBasePlayer* GetCommentaryPlayer()
{
    if (gpGlobals->m_nMaxClients <= 1) {
        return UTIL_GetLocalPlayer();
    }
    // only respond to the first player
    return PlayerByIndex(1);
}

// guess: name; public Source SDK ENTINDEX
static inline int PlayerEntIndex(const CBasePlayer* pPlayer)
{
    CEntityIndex nIndex = pPlayer->GetEntityIndex();
    return nIndex.Get();
}

static inline CBaseEntity* EntityFromHandle(const CBaseHandle& hEntity)
{
    return EntityInstanceFromHandle(g_pEntityList, hEntity);
}

// server.dll:0x80f900 (870 B)
void CPointCommentaryNode::FinishCommentary(bool bBlendOut)
{
    CBasePlayer* pPlayer = GetCommentaryPlayer();
    if (!pPlayer) {
        return;
    }

    if (m_iszPostCommands.m_pString) {
        g_pCommentarySystem->m_bCommentaryConvarsChanging = true;
        engine->ClientCommand(PlayerEntIndex(pPlayer), "%s", m_iszPostCommands.m_pString ? m_iszPostCommands.m_pString : "");
        engine->ClientCommand(PlayerEntIndex(pPlayer), "%s", "commentary_cvarsnotchanging\n");
    }

    m_flFinishedTime = CurTime();

    if (bBlendOut && HandleIdentity(g_pEntityList, m_hViewPositionMover)) {
        SetNetworkVar<CPointCommentaryNode_NetworkVar_m_bActive>(m_bActive, false);
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
        ISkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
        pController->SetPlaybackRate(1.0f);
        m_vecFinishOrigin = EntityFromHandle(m_hViewPositionMover)->m_pGameSceneNode->GetAbsOrigin();
        m_vecFinishAngles = EntityFromHandle(m_hViewPositionMover)->m_pGameSceneNode->GetAbsAngles();
        m_bPreventChangesWhileMoving = true;

        // We've moved away from the player's position. Move back to it before ending
        Entity_SetThink(this, static_cast<BASEPTR>(&CPointCommentaryNode::UpdateViewPostThink), CurTime(), s_CommentaryUpdateViewThink, nullptr);
        return;
    }

    CleanupPostCommentary();
}
