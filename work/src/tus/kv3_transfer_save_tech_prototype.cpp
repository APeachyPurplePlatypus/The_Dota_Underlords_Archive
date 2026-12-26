// Writes the state of the technical prototype game mode to KV3
// src: schema CDAC_GM_TechPrototypeA; str "m_nRoundsRemaining", "m_unHumanPlayerSlot", "m_unEnemyPlayerSlot"

#include "source2/server_gm_techprototypea.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_save.h"

void CDAC_GM_TechPrototypeA::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    CDACGameMode::KV3TransferSave(pContext);
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0xa0f9abeb, "m_nRoundsRemaining"));
    KV3Save_Value(pContext, pMember, m_nRoundsRemaining);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x84033003, "m_unHumanPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_unHumanPlayerSlot);
    pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x2c4724a4, "m_unEnemyPlayerSlot"));
    KV3Save_Value(pContext, pMember, m_unEnemyPlayerSlot);
}
