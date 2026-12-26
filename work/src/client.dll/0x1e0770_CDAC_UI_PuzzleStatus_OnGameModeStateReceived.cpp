// src: RTTI .?AVCDAC_UI_PuzzleStatus@@ (handler registered by client.dll:0x1e0680); str "#dac_challenge_puzzle_%s_title",
//      "#dac_challenge_difficulty_%d"
#include "source2/dac_puzzle_def.h"
#include "source2/dac_game_manager.h"
#include "include/cdac_ui_puzzle_status.h"
#include "source2/tier1/fmtstr.h"

// client.dll:0x1e0770
bool CDAC_UI_PuzzleStatus::OnGameModeStateReceived(const CMsgGameModeState& msgState) {
    if (msgState.has_details_puzzle()) {
        const DACPuzzleDef* pPuzzleDef =
            static_cast<const DACPuzzleDef*>(g_pDACGameManager->FindPuzzleDef(msgState.details_puzzle().puzzle_id()));
        if (pPuzzleDef) {
            SetDialogVariableLocString("title", CFmtStr("#dac_challenge_puzzle_%s_title", pPuzzleDef->m_pszName));
            int nDifficulty = pPuzzleDef->m_pKVData->GetMemberInt(CKV3MemberName(0xb432660, "difficulty"), 0) > 3 ? 3
                            : pPuzzleDef->m_pKVData->GetMemberInt(CKV3MemberName(0xb432660, "difficulty"), 0) < 1
                                ? 1
                                : pPuzzleDef->m_pKVData->GetMemberInt(CKV3MemberName(0xb432660, "difficulty"), 0);
            SetDialogVariableLocString("difficulty", CFmtStr("#dac_challenge_difficulty_%d", nDifficulty));
        }
    }
    return true;
}
