// src: RTTI (.?AVCDAC_GM_Puzzle@@), schema (CDAC_GM_Puzzle: m_bUnclaimedChallenge, m_pPuzzleDef,
//      m_unHumanPlayerSlot, m_unEnemyPlayerSlot), strings in server.dll:0x216420 (590 B).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_load.h"

namespace {

inline void LoadPuzzleDef(void*& pOutPuzzleDef, const KeyValues3* pValue)
{
    uint32_t unPuzzleID = KV3_GetNumber<uint32_t>(pValue);
    pOutPuzzleDef = g_pDACGameManager->FindPuzzleDef(unPuzzleID);
}

inline void LoadGameModeBase(CDACGameMode* pMode, CKV3TransferLoadContext* pCtx)
{
    int32_t nDefault = 0;
    DAC_KV3LoadInt32(
        pCtx,
        CDAC_KV3MemberName{ 0x811ca399u, "m_nGameModeStateUpdateNumber" },
        &pMode->m_nGameModeStateUpdateNumber,
        &nDefault);

    CDAC_KV3Value* pMember = pCtx->m_pRoot->FindMember(
        CDAC_KV3MemberName{ 0x5b5cf83au, "m_bGameModeForceRewards" },
        &nDefault);
    if (pMember)
    {
        pMode->m_bGameModeForceRewards = pMember->GetBool();
    }
    else
    {
        CDAC_KV3Value defaultVal(true);
        pMode->m_bGameModeForceRewards = defaultVal.GetBool();
    }
}

} // namespace

// server.dll:0x216420 (590 B)
void CDAC_GM_Puzzle::KV3TransferLoad(CKV3TransferLoadContext* pContext)
{
    LoadGameModeBase(this, pContext);

    int32_t nBucket = 0;
    CDAC_KV3Value* pChallenge = pContext->m_pRoot->FindMember(
        CDAC_KV3MemberName{ 0x06799065u, "m_bUnclaimedChallenge" },
        &nBucket);
    if (pChallenge)
    {
        m_bUnclaimedChallenge = pChallenge->GetBool();
    }
    else
    {
        CDAC_KV3Value defaultVal(true);
        m_bUnclaimedChallenge = defaultVal.GetBool();
    }

    if (const KeyValues3* pPuzzle = KV3Load_FindMember(
            pContext,
            CKV3MemberName(0x77875d04u, "m_pPuzzleDef"),
            &nBucket))
    {
        LoadPuzzleDef(m_pPuzzleDef, pPuzzle);
    }
    else
    {
        KeyValues3 nullVal(static_cast<uint8_t>(KV3_TYPE_NULL));
        LoadPuzzleDef(m_pPuzzleDef, &nullVal);
    }

    uint32_t* pSlotBucket = reinterpret_cast<uint32_t*>(&nBucket);
    DAC_KV3LoadUint8(
        pContext,
        CDAC_KV3MemberName{ 0x84033003u, "m_unHumanPlayerSlot" },
        &m_unHumanPlayerSlot,
        pSlotBucket);
    DAC_KV3LoadUint8(
        pContext,
        CDAC_KV3MemberName{ 0x2c4724a4u, "m_unEnemyPlayerSlot" },
        &m_unEnemyPlayerSlot,
        pSlotBucket);
}
