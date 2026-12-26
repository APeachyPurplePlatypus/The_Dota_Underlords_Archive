#pragma once
// ============================================================================================================
// CDAC_NPC / CDAC_ModifierManager helpers below the modifier handlers and ability bodies (callee layer).
// Owner: callee-layer lane (nc1, 2026-11-29). Include after dac_modifier_events.h.
// All names are guesses unless a line says otherwise: build 552 keeps no name for these functions (no string, no
// RTTI); on mac552 they are out-of-line CDAC_NPC / CDAC_ModifierManager members, here they are declared in the
// lane's free-function form FUN_<rva>(CDAC_NPC*, ...) like the declarations of w189_dac_modifier_decls.h.
// ============================================================================================================
#include "dac_modifier_events.h"
#include "../../../include/source2/server_dac_underlord_thinker.h"
#include "../../../include/source2/server_dac_ability_cast.h"
#include "h4_dac_board_cell.h"
#include "w189_dac_modifier_decls.h"

// Does any modifier of the manager's unit give truesight to nTeam? The answer is cached per team in two bit sets
// (schema CDAC_ModifierManager::m_nHasTruesightForTeam / m_nHasTruesightForTeamValid; one bit per team number).
// guess: name; inline member of the manager in the shipped source, expanded in server.dll:0x2bb410
//        (0x2bb45c..0x2bb500: valid-bit test, clear, modifier loop calling slot 87 with the team, set).
inline bool HasTruesightForTeam(CDAC_ModifierManager* pManager, int nTeam)
{
    int16_t nTeamBit = (int16_t)(1 << nTeam);
    if (!(pManager->m_nHasTruesightForTeamValid & nTeamBit)) {
        pManager->m_nHasTruesightForTeam &= ~nTeamBit;
        int nCount = pManager->m_modifierlist.Count();
        for (int i = 0; i < nCount; ++i) {
            CDAC_Modifier* pModifier = DAC_GetModifier(pManager, i, false);
            if (pModifier && pModifier->ProvidesTruesightOnTeam(nTeam)) {
                pManager->m_nHasTruesightForTeam |= nTeamBit;
                break;
            }
        }
        pManager->m_nHasTruesightForTeamValid |= nTeamBit;
    }
    return (pManager->m_nHasTruesightForTeam & nTeamBit) != 0;
}

// server.dll:0x2bb410 (278 B): is pUnit invisible to pViewer? False for the same team and when the viewer's team
// has truesight on a unit that is not truesight-immune; otherwise MODIFIER_STATE_INVISIBLE.
// Callers: server.dll:0x106b60, 0x15fbf0, 0x160910, 0x2f0a30 (rcx = unit, rdx = viewing unit).
bool FUN_2bb410(CDAC_NPC* pUnit, CDAC_NPC* pViewer);

// Board cell -> world position of the cell (cells are 128 units apart; 448 = 3.5 cells, the board is centred on
// the origin; z = 0). Inverse of WorldToBoardCell (h4_dac_board_cell.h).
// guess: name; inline, expanded in server.dll:0x2bac80 (`shl r,7; sub r,0x1c0; cvtdq2ps`).
inline Vector BoardCellToWorld(const DACBoardCell_t& cell)
{
    Vector vecWorld;
    vecWorld.x = (float)(cell.m_nColumn * 128 - 448);
    vecWorld.y = (float)(cell.m_nRow * 128 - 448);
    vecWorld.z = 0.0f;
    return vecWorld;
}

// src: public Source SDK CBaseEntity::SetAbsOrigin(const Vector&); in this build the entity forwards to its scene
//      node (server.dll:0x759bd0, rcx = m_pGameSceneNode, rdx = &origin). Free-function form because the shared
//      CBaseEntity does not declare the member; the reference parameter is what lets a temporary be passed
//      (server.dll:0x2bac80 builds the vector in the stack slot of an earlier temporary).
inline void SetAbsOrigin(CBaseEntity* pEntity, const Vector& vecOrigin)
{
    FUN_759bd0(pEntity->m_pGameSceneNode, &vecOrigin);
}

// server.dll:0x2bac80 (334 B): moves the unit to the centre of the board cell it stands in.
// Callers: server.dll:0x384000, 0x386ff0, 0x387f20 (rcx = unit).
void FUN_2bac80(CDAC_NPC* pUnit);

// ---- Declarations of callees whose bodies are not reconstructed yet (work/notes/PARKED.md, nc1 lines). The
//      parameter lists are evidenced; they let callers be built and their references checked by address. ----

// server.dll:0x2b0a60 (900 B, 37 open callers): the unit's attack range in board cells:
// (m_nAttackRange + sum ATTACK_RANGE_BONUS + max ATTACK_RANGE_BONUS_UNIQUE) * ATTACK_RANGE_BONUS_PERCENTAGE factor,
// at least max MAX_ATTACK_RANGE, clamped to [0, 8]. mac552 0x56c510 reads rdi only and returns an int.
int FUN_2b0a60(CDAC_NPC* pUnit);

// server.dll:0x2bb530 (425 B): src: str "Attack speed is <= 0 in GetAttackSpeed()! ..." (mac552 0x579f60, same
// string): 1 + max(sum ATTACKSPEED_BONUS_CONSTANT / 100, -0.8), replaced by the lowest non-zero
// ATTACKSPEED_BASE_OVERRIDE when one exists, else clamped to [dota_min_haste, dota_max_haste].
float FUN_2bb530(CDAC_NPC* pUnit); // CDAC_NPC::GetAttackSpeed

// server.dll:0x2a7900 (349 B; callers 0x298c50 = CDAC_ModifierManager::FindModifierByName and two more): first
// live modifier created by pFactory (CDAC_Modifier::m_pFactory), optionally of one caster; when the modifier
// answers slot 76 its m_class name must equal pszModifierName as well. rcx = manager, rdx = factory, r8 = name,
// r9 = caster or null.
CDAC_Modifier* FUN_2a7900(CDAC_ModifierManager* pManager, IModifierFactory* pFactory, const char* pszModifierName, CBaseEntity* pCaster);
