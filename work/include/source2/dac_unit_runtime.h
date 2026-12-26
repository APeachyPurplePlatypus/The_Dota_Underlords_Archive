#pragma once
// Runtime state of a DAC unit (CDAC_NPC::m_pUnitData): what the unit does now, its path over the board and its timers.
// src: constructor server.dll:0x2c1c80, state change 0x2c3170 (compares and stores +0x28), 0x2c6a50; the class name is a guess
//      (the forward declaration of server_entities.h).
#include "server_entities.h"
#include "server_entity_handle_list.h"
#include "server_timers.h"
#include "dac_pathfinder.h"
#include "tier1/utlleanvector.h"

class CDAC_Modifier;

// The cells of the board a unit is going to visit. guess: names
struct DACUnitPath_t {
    DACUnitPath_t() {}
    // An empty path (one store of count 0 and capacity 12 at server.dll:0x2c406c and 0x2c82b4).
    explicit DACUnitPath_t(CDAC_NPC* pUnit) {
        m_vecCells.m_nCount = 0;
        m_vecCells.m_nAllocated = 12;
        m_hUnit = CHandle<CDAC_NPC>(HandleFromEntity(pUnit));
    }

    // Gives back every cell of the path that is reserved for the unit, then empties the path.
    void Clear(); // server.dll:0x2d29c0

    CDAC_PathfindingCell* GetCurrentCell() {
        return m_nCurrentCell < m_vecCells.Count() ? g_DACPathfinder.GetCellByIndex(m_vecCells[m_nCurrentCell]) : nullptr;
    }
    CDAC_PathfindingCell* GetLastCell() {
        const int nCells = m_vecCells.Count();
        return nCells >= 1 ? g_DACPathfinder.GetCellByIndex(m_vecCells[nCells - 1]) : nullptr;
    }

    CUtlLeanVectorFixedGrowable<uint8_t, 12> m_vecCells; // +0x00 cell indices (row * 8 + column)
    CHandle<CDAC_NPC> m_hUnit;                           // +0x10
    uint8_t m_nCurrentCell;                              // +0x14 index into m_vecCells
};
static_assert(sizeof(DACUnitPath_t) == 0x18, "DACUnitPath_t size");

// The other values of the state are not named yet (0x2c3170 handles 0..11). guess: names
enum EDACUnitActivity : int32_t {
    k_EDACUnitActivity_None = 0,
    k_EDACUnitActivity_Move = 1,    // on the way to an enemy (server.dll:0x2c42e0)
    k_EDACUnitActivity_Attack = 3,  // the enemy is in range (server.dll:0x2c42e0)
    k_EDACUnitActivity_CastAbility = 4, // CDAC_NPC::m_hAbility is set (server.dll:0x2c3850)
    k_EDACUnitActivity_Dead = 5,    // gives its cells back unless a modifier has MODIFIER_PROPERTY_HOLDS_CELL_ON_DEATH; only 9 and 10 follow (server.dll:0x2c3170)
    k_EDACUnitActivity_Unknown9 = 9,   // no other state follows (server.dll:0x2c3516)
    k_EDACUnitActivity_Unknown10 = 10, // may follow Dead (server.dll:0x2c352a)
    k_EDACUnitActivity_Vanish = 11, // the unit leaves the board unseen (server.dll:0x2c6a50)
    k_EDACUnitActivity_Fear = 12,   // the unit runs from CDAC_NPC::m_pScaryEnemy (server.dll:0x2c3568)
};

struct DACUnitRuntime {
    // guess: names
    void SetActivity(EDACUnitActivity eActivity); // server.dll:0x2c3170 (1,752 B)
    void StartAttack();                           // server.dll:0x2c5630 (1,465 B)
    void UpdateMotionModifier(bool bInactive);    // server.dll:0x2c2f50 (236 B)
    void StartGateWalk();                         // server.dll:0x2c78c0: puts the unit behind the gate and lets it walk to its cell
    void StartVanish();                           // server.dll:0x2c6a50
    void HeadForCurrentCell();                    // server.dll:0x2c3ae0: sets the goal and reserves the cells that are needed
    void UpdateFear();                            // server.dll:0x2c5060: one tick of the flight from CDAC_NPC::m_pScaryEnemy
    void MoveToCurrentEnemy();                    // server.dll:0x2c42e0
    void UpdateIdle();                            // server.dll:0x2c3850: leaves the idle state when there is something to do
    void ReserveOwnCell();                        // expanded inline (server.dll:0x2c3850); dac_unit_runtime_states.h
    bool CanMove();                               // expanded inline (server.dll:0x2c3850, 0x2c42e0); dac_unit_runtime_states.h
    CDAC_Ability* FindAbilityToCast();            // server.dll:0x2c2500: the last ability that can be cast now, with its target set
    void StartCast();                             // server.dll:0x2c6290: starts the ability in CDAC_NPC::m_hAbility
    void UpdateCast();                            // server.dll:0x2c6550: one tick of the cast
    bool HasValidCastTarget();                        // server.dll:0x2c2950 (1,521 B)
    bool CanStepToEffectCell();                   // server.dll:0x2c3ca0 (1,599 B): a free neighbour cell has an effect for the unit and the enemy stays in range

    bool m_bActive;                    // +0x00
    CDAC_NPC* m_pUnit;                 // +0x08
    DACUnitPath_t m_Path;              // +0x10
    EDACUnitActivity m_eActivity;      // +0x28
    uint64_t m_nReserved30;            // +0x30
    CountdownTimer m_ActivityLockTimer; // +0x38 while it runs only None, Dead and 10 can be set
    CountdownTimer m_Timer48;          // +0x48
    CountdownTimer m_Timer58;          // +0x58
    int32_t m_nValue68;                // +0x68 set to 0 when a unit starts to vanish
    float m_flGateWalkSpeed;           // +0x6c units of the world per second (server.dll:0x2c78c0)
    Vector m_vecGate;                  // +0x70 the place in front of the gate where the unit goes first
    Vector m_vecGateWalkEnd;           // +0x7c where the unit stood before the walk
    CountdownTimer m_GateWalkTimer;    // +0x88 runs until the unit has reached the gate
    CountdownTimer m_ActivityTimer;    // +0x98 runs while the unit vanishes
    Vector m_vecGoal;                  // +0xa8 where the unit moves to
    int32_t m_nValueB4;                // +0xb4 set to 0 with a new goal of a unit that is afraid (server.dll:0x2c55b2)
    uint64_t m_nReservedB8[3];         // +0xb8
    float m_flCastTime;                // +0xd0 how long the cast runs
    float m_flCastPoint;               // +0xd4 when the ability takes effect
    float m_flCastDuration;            // +0xd8 length of the cast animation
    bool m_bCastDone;                  // +0xdc
    CDAC_Modifier* m_pMotionModifier;  // +0xe0 the modifier that moves the unit now, chosen by 0x2c3040
};
static_assert(offsetof(DACUnitRuntime, m_vecGoal) == 0xa8, "DACUnitRuntime::m_vecGoal");
static_assert(offsetof(DACUnitRuntime, m_pMotionModifier) == 0xe0, "DACUnitRuntime::m_pMotionModifier");
static_assert(sizeof(DACUnitRuntime) == 0xe8, "DACUnitRuntime size"); // operator delete at server.dll:0x2af599

// Turns the unit towards its target. src: server.dll:0x2bab40 (difference of the two origins). guess: name
void FaceUnitTowards(CDAC_NPC* pUnit, CDAC_NPC* pTarget);
static_assert(offsetof(DACUnitRuntime, m_Path) == 0x10, "DACUnitRuntime::m_Path");
static_assert(offsetof(DACUnitRuntime, m_eActivity) == 0x28, "DACUnitRuntime::m_eActivity");
static_assert(offsetof(DACUnitRuntime, m_nValue68) == 0x68, "DACUnitRuntime::m_nValue68");
static_assert(offsetof(DACUnitRuntime, m_vecGate) == 0x70, "DACUnitRuntime::m_vecGate");
static_assert(offsetof(DACUnitRuntime, m_ActivityTimer) == 0x98, "DACUnitRuntime::m_ActivityTimer");
