// CDACPlayerState: the spawns of a combat. src: callers 0x1be87f, 0x1beb33 (CDACGameRules::SetupCombat) and 0x388f3b;
//      str "modifier_upgraded_rank"; std::function target vtable server.dll:0xdbeac0 (call operator 0x3799a0)
#include "source2/server_gamemodes.h"
#include "source2/dac_combat_spawner.h"
#include "source2/dac_npc_modifiers.h"

static const int DAC_BENCH_ROW = -1;       // guess: name
static const int DAC_TEAM_SECOND = 3;      // guess: name; the side that sees the board turned round (server.dll:0x33135b)

static inline DACBoardPosition_t TurnedPosition(DACBoardPosition_t position)
{
    position.x = DAC_BOARD_ROW_LENGTH - 1 - position.x;
    position.y = DAC_BOARD_ROW_LENGTH - 1 - position.y;
    return position;
}

// Recorded from this source: server.dll:0x3799a0 (270 B), the call operator of the lambda.
// Not matched: server.dll:0x331240 (802 B), the function around it (work/notes/PARKED.md).
void CDACPlayerState::QueueCombatSpawns(CCombatSpawner* pSpawner, int nTeam)
{
    CUtlVector<CDACUnitState*> vecRankTwo;
    CUtlVector<CDACUnitState*> vecRankThree;
    CollectUpgradedUnits(&vecRankTwo, &vecRankThree);

    for (CDACUnitState* pUnit : m_vecUnits) {
        if (pUnit->m_Position.y == DAC_BENCH_ROW)
            continue;

        int nOwnRank = pUnit->m_nRank;
        bool bUpgraded = false;
        if (vecRankTwo.HasElement(pUnit)) {
            pUnit->m_nRank = 2;
            bUpgraded = true;
        }
        if (vecRankThree.HasElement(pUnit)) {
            pUnit->m_nRank = 3;
            bUpgraded = true;
        }

        DACBoardPosition_t position = pUnit->m_Position;
        if (nTeam == DAC_TEAM_SECOND)
            position = TurnedPosition(position);

        pSpawner->QueueSpawn(position, [=]() {
            CDAC_NPC* pNPC = pUnit->CreateCombatUnit(this, nTeam);
            EnableUnitAbilities(pNPC);
            if (bUpgraded) {
                KeyValues kv("modifier_upgraded_rank");
                pNPC->AddNewModifier(pNPC, nullptr, "modifier_upgraded_rank", &kv, false);
            }
            pUnit->m_nRank = nOwnRank;
        });
    }
}
