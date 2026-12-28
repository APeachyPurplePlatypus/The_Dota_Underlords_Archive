// src: RTTI CBasePlayer, slot 14 (CBaseEntity::Save), server.dll:0x8ea4f0
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
#include "source2/csave_block_ops.h"

int CBasePlayer::Save(ISaveFull& save) {
    // src: guess - flag meanings inferred from the same save path in CSoundEventEntity.
    constexpr uint32_t hasNetworkOverride = 0x800u;
    constexpr uint32_t networkedFlag = 0x40u;
    constexpr uint32_t networkedEntryLimit = 0x4000u;

    datamap_t* saveMap = GetDataDescMap();
    bool isNetworked;
    if (m_pEntity->m_flags & hasNetworkOverride) {
        isNetworked = (m_pEntity->m_flags & networkedFlag) != 0;
    } else {
        isNetworked = GetRefEHandle().GetEntryIndex() < networkedEntryLimit;
    }

    save.SetNetworkedEntity(isNetworked);
    int result = m_pEntity->Save(save);
    if (result)
        result = save.WriteAll(this, saveMap);
    save.SetNetworkedEntity(false);
    return result != 0;
}
