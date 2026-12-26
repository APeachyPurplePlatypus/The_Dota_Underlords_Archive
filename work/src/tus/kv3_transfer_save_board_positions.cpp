// Writes a list of board positions to KV3
// src: the callers save CDAC_PB_Bot2::m_vecBoardPriority_Melee, _Ranged and _Assassin (server.dll:0x2eb920)

#include "source2/dac_unit_state.h"
#include "source2/kv3_transfer_save_dac.h"

template <> struct KV3SaveClassMode<const DACBoardPosition_t> { enum { Value = KV3_SAVE_VALUE }; };

inline void DACBoardPosition_t::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    int position[2] = { x, y };
    KV3_WriteInts(reinterpret_cast<KeyValues3*>(pContext->m_pRoot), 2, position);
}

// server.dll:0x3751c0 (394 B)
template void KV3Save_Member<CUtlVector<DACBoardPosition_t> >(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<DACBoardPosition_t>&);
