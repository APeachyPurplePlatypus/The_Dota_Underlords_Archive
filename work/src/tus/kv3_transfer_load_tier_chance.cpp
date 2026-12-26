// The KV3 loader of a vector of tier chances. The callers do not pass its fourth parameter, which it does not read:
// it was removed at link time, so the function is built with /GL and linked
// src: schema TierChancePerHeroRank; server.dll:0xc3f00

#include "source2/kv3_transfer_load.h"
#include "source2/game_vector_element_types.h"

template <int N> struct CKV3TransferValHelper<float[N], void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, float (&out)[N], const KeyValues3* pValue) { KV3_ReadFloats(pValue, N, out); }
};
template <> struct CKV3TransferValHelper<TierChancePerHeroRank, void> : KV3LoadStructHelper<TierChancePerHeroRank> {};

inline void TierChancePerHeroRank::KV3TransferLoad(CKV3TransferLoadContext* pContext) {
    int nBucket = 0;
    KV3Load_Member(pContext, CKV3MemberName(0x5e9ade42, "flHeroTierChance"), flHeroTierChance, &nBucket);
}

template int CUtlVector<TierChancePerHeroRank>::InsertMultipleBefore(int, int);
template void KV3Load_Vector<TierChancePerHeroRank>(CKV3TransferLoadContext*, const KeyValues3*, CUtlVector<TierChancePerHeroRank>&, KV3LoadHelperBase<TierChancePerHeroRank>::Type*);
