// Writes the tier chances per hero rank to KV3
// src: schema TierChancePerHeroRank; str "flHeroTierChance"; server.dll:0xbffc0

#include "source2/game_vector_element_types.h"
#include "source2/kv3_transfer_save.h"

template <int N> inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const float (&values)[N]) { pValue->SetFloatArray(N, values); }
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const TierChancePerHeroRank& chances) {
    const TierChancePerHeroRank* pChances = &chances;
    KV3Save_Class(pContext, pChances, pValue);
}

inline void TierChancePerHeroRank::KV3TransferSave(CKV3TransferSaveContext* pContext) const {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, CKV3MemberName(0x5e9ade42, "flHeroTierChance"));
    KV3Save_Value(pContext, pMember, flHeroTierChance);
}

// server.dll:0xbffc0 (501 B)
template void KV3Save_Member<CUtlVector<TierChancePerHeroRank> >(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<TierChancePerHeroRank>&);
