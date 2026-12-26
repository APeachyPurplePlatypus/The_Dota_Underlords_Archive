#pragma once
// src: schema CDACUnitState (server.dll class binding 0x113d860, sizeof 0x50, 19 fields), DACBoardPosition_t (8 B);
//      str "DACBoardPosition_t", "ConstDACUnitDefPtrAlias" (schema class ops server.dll:0x0b8640, op 0);
//      default values from the inline constructor in the same function (ops 2 and 4).
// DAC per-unit state record (one per unit of a player's board / bench).

#include <stddef.h>
#include <stdint.h>

class ISchemaSystemTypeScope; // schemasystem/schemasystem.h
struct CDACPlayerState;       // server_gamemodes.h
struct DACUnitDef;            // dac_definitions.h; RTTI .?AUDACUnitDef@@ (host.dll); the schema atomic is "ConstDACUnitDefPtrAlias"

// src: schema atomic name (size 8, align 8): the declared type of CDACUnitState::m_pUnitDef
typedef const DACUnitDef* ConstDACUnitDefPtrAlias;

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;

struct DACBoardPosition_t {
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // inlined in server.dll:0xb92d0. guess: name
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // inlined in server.dll:0xb87e0. guess: name
    DACBoardPosition_t() : x(0), y(0) {}
    DACBoardPosition_t(int32_t nX, int32_t nY) : x(nX), y(nY) {} // expanded in server.dll:0x2e85b0 and 0x2e8b90 with -1, -1
    int32_t x; // +0x00
    int32_t y; // +0x04
};
static_assert(sizeof(DACBoardPosition_t) == 0x08, "DACBoardPosition_t size");

struct CDACUnitState {
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // server.dll:0xb92d0. guess: name
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // server.dll:0xb87e0. guess: name
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess name; inlined into the class ops 0x0b8640 (op 0)

    // server.dll:0x325300 (479 B): creates the unit on the combat board, for team 3 on the mirrored cell. guess: name
    class CDAC_NPC* CreateCombatUnit(CDACPlayerState* pPlayer, int nTeam);

    int32_t m_nEntIndex = 0;                    // +0x00
    DACBoardPosition_t m_Position;              // +0x04
    int32_t m_nRank = 0;                        // +0x0c
    float m_flHealth = 0.0f;                    // +0x10
    float m_flMana = 0.0f;                      // +0x14
    int32_t m_nUnitsConsumed = 1;               // +0x18
    int32_t m_nGoldConsumed = 0;                // +0x1c
    float m_flKills = 0.0f;                     // +0x20
    uint32_t m_unKillStreak = 0;                // +0x24
    uint32_t m_unDuelBonusDamage = 0;           // +0x28
    int32_t m_nUnitCapCost = 1;                 // +0x2c
    bool m_bIsPlaceableItem = false;            // +0x30
    bool m_bBotIgnore = false;                  // +0x31
    bool m_bCanMoveToBench = true;              // +0x32
    bool m_bCanBeSold = true;                   // +0x33
    float m_flScoreForAutoPosition = 0.0f;      // +0x34
    bool m_bRecommendedForPlacement = false;    // +0x38
    float m_flTimePlaced = 0.0f;                // +0x3c
    ConstDACUnitDefPtrAlias m_pUnitDef = nullptr; // +0x40
    // guess: not a schema field; the owning player state (server_dac_item_divine_rapier.h reads m_nGold +0x58,
    //        m_pPlayerBot +0x1f0, m_unUnderlordBuildId +0x298 through it = CDACPlayerState offsets)
    CDACPlayerState* m_pPlayerState = nullptr;  // +0x48
};
static_assert(offsetof(CDACUnitState, m_nUnitCapCost) == 0x2c, "CDACUnitState::m_nUnitCapCost");
static_assert(offsetof(CDACUnitState, m_pUnitDef) == 0x40, "CDACUnitState::m_pUnitDef");
static_assert(sizeof(CDACUnitState) == 0x50, "CDACUnitState size");
