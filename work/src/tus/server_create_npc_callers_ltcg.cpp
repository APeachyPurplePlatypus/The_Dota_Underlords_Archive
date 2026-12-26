// Link group around CDAC_NPC::CreateNPCByIndex (0x2ae870), which puts a unit on the board. It does not read its seventh argument, so shipped callers do
// not store it; the object build stores it. Its body is the best one known and does NOT match (operand order in EntityByIndex, home slots), so it has no
// row; nothing in it is chosen for a caller.
#define GAME_DLL
#include "../server.dll/include/dac_entity_spawner.h"
#include "source2/entity_spawner_dtor.h"
#include "source2/entity_handle_parts.h"
#include "source2/dac_game_manager.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_gamerules_w20.h"
#include "../server.dll/include/dac_ability_owner_handles.h"
#include "../server.dll/include/dac_item_test_swarm.h"
#include "../server.dll/include/dac_summon_unit.h"

#include "source2/client_command_args.h"
#include "source2/dac_definitions.h"
#include "source2/dac_item_dtors.h"
#include "source2/dac_pathfinder.h"
#include "source2/dac_unit_state.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_gamemodes.h"

extern const QAngle vec3_angle; // src: server.dll:0x12557b0
extern "C" __declspec(dllimport) int V_atoi(const char* pszNumber);

struct EKVVector3_t;
struct EKVQAngle_t;

// static string tokens of dac_npc.cpp; guess: names
extern CUtlStringToken g_tokUnitID;      // src: server.dll:0x1273ec8
extern CUtlStringToken g_tokUnitRank;    // src: server.dll:0x1273ecc
extern CUtlStringToken g_tokEntIndex;    // src: server.dll:0x1273f58
extern CUtlStringToken g_tokTeamNumber;  // src: server.dll:0x1273f5c
extern CUtlStringToken g_tokSummonOwner; // src: server.dll:0x1273fe8
extern CUtlStringToken g_tokUnitState;   // src: server.dll:0x1273fec

inline CUtlStringToken TokenFromHash(uint32_t nHash)
{
    CUtlStringToken token;
    token.m_nHashCode = nHash;
    return token;
}

// src: public Source 2 SDK CEntityInstance::GetRefEHandle
inline CBaseHandle RefHandleOf(CBaseEntity* pEntity)
{
    CBaseHandle hEntity;
    SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(hEntity), pEntity);
    return hEntity;
}

// src: public Source 2 SDK CEntityKeyValues::SetInt takes the value by value; the shipped code copies the unit index for each use
inline void SetInt(CEntityKeyValues* pKeyValues, CUtlStringToken key, int nValue)
{
    GetSpawnerKeyValues(pKeyValues)->SetScalarValue<int32_t, 5>(key, nValue);
}

// guess: names. The identity first, then the instance; the handle is tested against both special values
inline CEntityIdentity* IdentityFromHandle(const CConcreteEntityListView* pList, const CBaseHandle& hEntity)
{
    if (!hEntity.IsValid() || hEntity.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int nEntry = HandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = pList->m_pChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

template <typename T>
inline T* SpawnEntity(CEntitySpawner<T>& spawner)
{
    CHandle<T> hEntity = spawner.Spawn();
    CEntityIdentity* pIdentity = IdentityFromHandle(g_pEntityList, hEntity);
    return pIdentity ? static_cast<T*>(pIdentity->m_pInstance) : nullptr;
}

// server.dll:0x2ae870 (1147 B). Does not match (operand order in EntityByIndex, home slots). The seventh argument is not read; callers do not store it
CDAC_NPC* CDAC_NPC_CreateNPCByIndex(int nUnitID, int nEntIndex, int nRank, int nTeam, const Vector* pOrigin, const QAngle* pAngles,
                                            const CUtlVector<int>* pItems, CDAC_NPC* pSummonOwner, const CDACUnitState* pUnitState)
{
    CEntitySpawner<CDAC_NPC> spawner;
    SetSpawnerClassName(spawner, g_pDACGameManager->FindUnitDefinition(nUnitID)->m_strBaseClass.Get());

    SetInt(spawner.m_pEntityKeyValues, g_tokUnitID, nUnitID);
    SetInt(spawner.m_pEntityKeyValues, g_tokEntIndex, nEntIndex);
    SetInt(spawner.m_pEntityKeyValues, g_tokUnitRank, nRank);
    SetInt(spawner.m_pEntityKeyValues, g_tokTeamNumber, nTeam);
    if (pSummonOwner)
        GetSpawnerKeyValues(spawner.m_pEntityKeyValues)->SetScalarValue<CBaseHandle, 13>(g_tokSummonOwner, RefHandleOf(pSummonOwner));
    if (pUnitState)
        GetSpawnerKeyValues(spawner.m_pEntityKeyValues)->SetScalarValue<uint64_t, 33>(g_tokUnitState, reinterpret_cast<uint64_t>(pUnitState));

    spawner.m_nForcedEntityIndex = AllocateCombatS2EntityIndex();
    GetSpawnerKeyValues(spawner.m_pEntityKeyValues)->SetPoolVectorValue<EKVVector3_t, 3>(TokenFromHash(0xe4200216), reinterpret_cast<const EKVVector3_t&>(*pOrigin));  // "origin"
    GetSpawnerKeyValues(spawner.m_pEntityKeyValues)->SetPoolVectorValue<EKVQAngle_t, 39>(TokenFromHash(0xba98dacf), reinterpret_cast<const EKVQAngle_t&>(*pAngles)); // "angles"
    GetSpawnerKeyValues(spawner.m_pEntityKeyValues)->SetScalarValue<CBaseHandle, 13>(TokenFromHash(0xbe26849f), CBaseHandle()); // "owner"

    CDAC_NPC* pNPC = SpawnEntity(spawner);
    AssertTextAt(pNPC, "pNPC", "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\dac_npc.cpp", 79);
    return pNPC;
}

// server.dll:0x2aecf0 (288 B)
CDAC_NPC* SummonUnit(int nUnitID, int nRank, int nTeam, const Vector& vecOrigin, const QAngle& angFacing, CDAC_NPC* pSummonOwner)
{
    static CUtlVector<int> s_vecNoItems;
    return CDAC_NPC_CreateNPCByIndex(nUnitID, AllocateEphemeralServerEntIndex(), nRank, nTeam, &vecOrigin, &angFacing, &s_vecNoItems, pSummonOwner, nullptr);
}

static const int DAC_BOARD_LAST_CELL = 7; // guess: name
static const int DAC_BOARD_OWN_ROWS = 4;  // guess: name
static const int DAC_BENCH_ROW = -1;      // guess: name
static const int DAC_TEAM_SECOND = 3;     // guess: name; the side that sees the board turned round (server.dll:0x33135b)

static inline int ClampToBoard(int nCell)
{
    return nCell > DAC_BOARD_LAST_CELL ? DAC_BOARD_LAST_CELL : nCell < 0 ? 0 : nCell;
}

static inline DACBoardPosition_t ClampedBoardPosition(int nX, int nY)
{
    DACBoardPosition_t position;
    position.x = ClampToBoard(nX);
    position.y = ClampToBoard(nY);
    return position;
}

// server.dll:0x2c0040 (449 B). src: console command "dac_create_test_npc" "DAC: Create a test NPC"; unit id, team, position
void CC_DAC_CreateTestNPC(const CCommandContext& context, const CCommand& args)
{
    if (args.ArgC() < 5)
        return;
    Vector vecOrigin = BoardPositionToWorld(ClampedBoardPosition(V_atoi(args[3]), V_atoi(args[4])));
    SummonUnit(V_atoi(args[1]), 1, V_atoi(args[2]), vecOrigin, vec3_angle, nullptr);
}

// guess: name; units on the bench stand a little closer to the middle. The same code in server.dll:0x1bdc60
static inline Vector UnitPositionToWorld(int nX, int nY)
{
    Vector vecWorld;
    vecWorld.x = (float)(nX * 128 - 448);
    vecWorld.y = (float)(nY * 128 - 448);
    vecWorld.z = 0.0f;
    if (nY == DAC_BENCH_ROW)
        vecWorld.x *= 0.85f;
    return vecWorld;
}

// guess: name; both sides look at each other. The same code in server.dll:0x1bdc60
static inline QAngle FacingOfTeam(int nTeam)
{
    return nTeam == DAC_TEAM_SECOND ? QAngle(0.0f, 270.0f, 0.0f) : QAngle(0.0f, 90.0f, 0.0f);
}

// guess: name. The angles by value: the copy comes after the unit id is read, here and in server.dll:0x1bdc60
// The argument for the items is not visible in shipped code (0x2ae870 does not read it): nullptr is a guess.
static inline CDAC_NPC* CreateUnitOnBoard(int nUnitID, int nEntIndex, int nRank, int nTeam, const Vector& vecOrigin, QAngle angFacing, const CDACUnitState* pUnitState)
{
    return CDAC_NPC_CreateNPCByIndex(nUnitID, nEntIndex, nRank, nTeam, &vecOrigin, &angFacing, nullptr, nullptr, pUnitState);
}

// guess: name
static inline int TurnedForTeam(int nCell, int nTeam)
{
    return nTeam == DAC_TEAM_SECOND ? DAC_BOARD_LAST_CELL - nCell : nCell;
}

static inline bool IsOwnHalf(int nX, int nY)
{
    return nX >= 0 && nX <= DAC_BOARD_LAST_CELL && nY >= 0 && nY < DAC_BOARD_OWN_ROWS;
}

static inline bool IsEquippable(const DACItemDef* pItemDef)
{
    return (pItemDef->m_eType >= 1 && pItemDef->m_eType <= 3) || pItemDef->m_eType == 9;
}

static inline DACAbilityID_t ItemIDOf(const DACItemDef* pItemDef)
{
    DACAbilityID_t unItemID;
    unItemID.m_Value = pItemDef->m_nID;
    return unItemID;
}

void CDAC_NPC_EquipItem(CDAC_NPC* pUnit, CDAC_Item* pItem); // server.dll:0x2bd170; src: str "CDAC_NPC::EquipItem" "pItem != nullptr"
CDAC_Item* CDAC_Item_CreateItem(int nTeam, DACAbilityID_t unItemID, const char* pszName); // server.dll:0x2204f0; src: mac552 "static CDAC_Item *CDAC_Item::CreateItem(int, DACAbilityID_t, const char *)"

// server.dll:0x325300 (479 B, here 473 B). Does not match: the unit id is loaded after the copy of the angles, shipped loads it before, and nTeam is in
// another register. Cause known only so far: with the body of 0x2ae870 left out the load is at the shipped place. No row
CDAC_NPC* CDACUnitState::CreateCombatUnit(CDACPlayerState* pPlayer, int nTeam)
{
    if (!pPlayer || !m_pUnitDef)
        return nullptr;

    int nX = m_Position.x;
    int nY = m_Position.y;
    if (!IsOwnHalf(nX, nY))
        return nullptr;

    Vector vecOrigin = UnitPositionToWorld(TurnedForTeam(nX, nTeam), TurnedForTeam(nY, nTeam));
    CDAC_NPC* pUnit = CreateUnitOnBoard(m_pUnitDef->m_nID, m_nEntIndex, m_nRank, nTeam, vecOrigin, FacingOfTeam(nTeam), this);
    pUnit->m_pUnitState = this;

    for (const DACItemSlot& slot : pPlayer->m_pItemSlots->m_vecItemSlots) {
        if (slot.m_pItemDef && slot.m_nAssignedUnitEntIndex == m_nEntIndex && IsEquippable(slot.m_pItemDef))
            CDAC_NPC_EquipItem(pUnit, CDAC_Item_CreateItem(nTeam, ItemIDOf(slot.m_pItemDef), slot.m_pItemDef->m_pszName));
    }

    pUnit->m_flTotalKills = m_flKills;
    pUnit->m_nKillStreak = m_unKillStreak;
    pUnit->m_nDuelBonusDamage = m_unDuelBonusDamage;
    return pUnit;
}

__declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal);                   // src: imp:vstdlib.dll!RandomFloat
void VectorAngles(const Vector& vecForward, const Vector& vecPseudoUp, QAngle& angles);     // src: public SDK mathlib_base.cpp; server.dll:0xb8ee50
void DACGameRules_RecordSummonedUnit(CDACGameRules* pRules, CDAC_NPC* pSummoner, CDAC_NPC* pUnit); // server.dll:0x1c17e0; guess: name

// server.dll:0x3a4080 (22 B, a leaf without .pdata, so it cannot have a row). src: public SDK CBaseEntity::GetMoveParent
CBaseEntity* MoveParentOf(const CBaseEntity* pEntity)
{
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

// server.dll:0xcc320 (117 B, a leaf without .pdata, so it cannot have a row): the caster of an ability
CDAC_NPC* CasterOfAbility(const CDAC_Ability* pAbility)
{
    return GetOwnerUnit(pAbility);
}

// src: public SDK mathlib/vector.h Vector::operator-() const
static inline Vector operator-(const Vector& vec)
{
    return Vector(-vec.x, -vec.y, -vec.z);
}

static const float DAC_BOARD_EDGE = 576.0f;                // guess: name; four and a half cells

// src: public SDK mathlib.h template Lerp, for vectors
static inline Vector Lerp(float flPercent, const Vector& vecFrom, const Vector& vecTo)
{
    return vecFrom + (vecTo - vecFrom) * flPercent;
}

// guess: name; walks round the board, one side for each unit of the random number
static inline Vector RandomPointOnBoardEdge()
{
    Vector vecLowerLeft(-DAC_BOARD_EDGE, -DAC_BOARD_EDGE, 0.0f);
    Vector vecUpperLeft(-DAC_BOARD_EDGE, DAC_BOARD_EDGE, 0.0f);
    Vector vecUpperRight(DAC_BOARD_EDGE, DAC_BOARD_EDGE, 0.0f);
    Vector vecLowerRight(DAC_BOARD_EDGE, -DAC_BOARD_EDGE, 0.0f);

    float flSide = RandomFloat(0.0f, 4.0f);
    if (flSide <= 1.0f)
        return Lerp(flSide, vecLowerLeft, vecUpperLeft);
    if (flSide <= 2.0f)
        return Lerp(flSide - 1.0f, vecUpperLeft, vecUpperRight);
    if (flSide <= 3.0f)
        return Lerp(flSide - 2.0f, vecUpperRight, vecLowerRight);
    return Lerp(flSide - 3.0f, vecLowerRight, vecLowerLeft);
}

static const int TEST_SWARM_UNITS_PER_CALL = 1; // guess: name

// server.dll:0x252c10 (797 B, here 791 B). Does not match: shipped negates the z component at run time, here it is folded to -0.0f. Why it is not folded
// in shipped is not known. No row
void CDAC_Item_TestSwarm::SpawnSwarm()
{
    for (int i = 0; i < TEST_SWARM_UNITS_PER_CALL; ++i) {
        if (m_nUnitID <= 0)
            return;

        Vector vecOrigin = RandomPointOnBoardEdge();
        QAngle angFacing;
        VectorAngles(-vecOrigin, Vector(0.0f, 0.0f, 1.0f), angFacing);
        angFacing.x = 0.0f;
        angFacing.z = 0.0f;

        int nTeam = MoveParentOf(this)->m_iTeamNum;
        CDAC_NPC* pUnit = SummonUnit(m_nUnitID, 0, nTeam, vecOrigin, angFacing, CasterOfAbility(this));
        if (pUnit)
            DACGameRules_RecordSummonedUnit(DACGameRules(), CasterOfAbility(this), pUnit);
    }
}
