// src: RTTI C_DAC_Underlord, client.dll slot 7 at 0xe29848.
// src: schema C_DAC_Underlord, spawn fields at 0xa58..0xa64.
#include "source2/client_dac_underlord.h"
#include "source2/client_info_visibility_box.h"
#include "source2/client_dac_board_buddy.h"

static uint32_t ReadTeam(CEntityKeyValues* keys) {
    const auto& value = GetEntityKeyValue(keys, 0xf5845f3bu);
    uint32_t team = 0;
    EntityKeyValueToUInt(&value, &team);
    return team;
}

static uint32_t ReadSpawnUInt(CEntityKeyValues* keys, uint32_t hash, const int& fallback) {
    const auto& value = GetEntityKeyValue(keys, hash);
    uint32_t result;
    if (value.m_nType && EntityKeyValueToUInt(&value, &result))
        return result;
    return fallback;
}

// src: guess - the client think context is a 32-bit token (0x823c4b).
struct CUnderlordThinkList {
    void SetNextClientThink(CBaseHandle entity, CUtlStringToken context, void (*think)(), float time); // 0x823c30
};
extern CUnderlordThinkList g_UnderlordThinkList; // 0x10bda30

void C_DAC_Underlord::SpawnFromKeyValues(CEntityKeyValues* keys) {
    m_unUnderlord = UnderlordID_t();
    m_unTeamID = ReadTeam(keys);
    m_nUnkA61 = static_cast<uint8_t>(ReadSpawnUInt(keys, 0x4da903f2u, 0));
    m_unForcedUnderlord.m_Value = static_cast<uint8_t>(ReadSpawnUInt(keys, 0xea5a30b0u, 0));
    m_nIdleActivity = ReadSpawnUInt(keys, 0xc5dfd4aeu, m_nIdleActivity);

    UpdateUnderlordVisuals();
    C_BaseAnimating::SpawnFromKeyValues(keys);
    g_UnderlordThinkList.SetNextClientThink(GetEntityHandle(), CUtlStringToken{}, &BoardBuddy_ClientThinkThunk, -1293.0f);

    auto* skeleton = reinterpret_cast<IBoardBuddySceneNode*>(m_pGameSceneNode)->GetSkeleton();
    auto* controller = skeleton ? skeleton->m_pAnimController : nullptr;
    if (controller->m_bAnimFlag != true) {
        controller->m_bAnimFlag = true;
        controller->OnAnimFlagChanged();
    }
}
