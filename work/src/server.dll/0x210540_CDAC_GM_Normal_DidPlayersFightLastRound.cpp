// src: RTTI (.?AVCDAC_GM_Normal@@), schema (work/schemas/server.dll.json: CDAC_GM_Normal 0x98,
//      m_mapPlayerSlotToPreviousPlayerOpponentSlot at +0x30),
//      disasm (server.dll:0x210540..0x210685, 325 B multi-chunk chained function,
//      called by CDAC_GM_Normal::CalculateCombatAssignments 0x211054 and CDAC_GM_Turbo 0x21c9da/0x21ca15).
#include <stddef.h>
#include <stdint.h>

#include "source2/dac_player_slot.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlvector.h"

class CDACGameMode {
public:
    virtual void* Schema_DynamicBinding();
    virtual void SaveToKV3(void* pCtx);
    virtual void LoadFromKV3(void* pCtx);
    virtual ~CDACGameMode() {}

    int32_t m_nGameModeStateUpdateNumber; // +0x08 schema
    bool m_bGameModeForceRewards;         // +0x0c schema
};
static_assert(sizeof(CDACGameMode) == 0x10, "CDACGameMode size");

class CDAC_GM_Normal : public CDACGameMode {
public:
    // src: guess - checks m_mapPlayerSlotToPreviousPlayerOpponentSlot for a previous-round pairing
    bool DidPlayersFightLastRound(const PlayerSlot_t& unSlot1, const PlayerSlot_t& unSlot2, bool bCheckReverse) const;

    PlayerSlot_t m_nLastOddPlayerSlot;                                                    // +0x10 schema
    CUtlVector<PlayerSlot_t> m_vecOddPlayerSlots;                                         // +0x18..+0x30
    CUtlHashMapLarge<PlayerSlot_t, PlayerSlot_t> m_mapPlayerSlotToPreviousPlayerOpponentSlot; // +0x30..+0x88 schema
    int32_t m_nNextFinalPlace;                                                            // +0x88 schema
    uint32_t m_rtGameStartTime;                                                           // +0x8c schema
    bool m_bRoundIsNeutralFight;                                                          // +0x90 schema
};
static_assert(offsetof(CDAC_GM_Normal, m_mapPlayerSlotToPreviousPlayerOpponentSlot) == 0x30, "CDAC_GM_Normal map offset");
static_assert(sizeof(CDAC_GM_Normal) == 0x98, "CDAC_GM_Normal size");

bool CDAC_GM_Normal::DidPlayersFightLastRound(const PlayerSlot_t& unSlot1, const PlayerSlot_t& unSlot2, bool bCheckReverse) const
{
    int iFound = m_mapPlayerSlotToPreviousPlayerOpponentSlot.Find(unSlot1);
    PlayerSlot_t unPrevOpponent = (iFound != m_mapPlayerSlotToPreviousPlayerOpponentSlot.InvalidIndex())
        ? m_mapPlayerSlotToPreviousPlayerOpponentSlot.Element(iFound)
        : PlayerSlot_t();
    if (unPrevOpponent == unSlot2) {
        return true;
    }
    if (bCheckReverse && DidPlayersFightLastRound(unSlot2, unSlot1, false)) {
        return true;
    }
    return false;
}
