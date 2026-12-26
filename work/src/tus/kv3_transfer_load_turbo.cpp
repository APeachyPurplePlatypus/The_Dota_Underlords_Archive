// Reads the turbo shop offers of a player from KV3
// src: str "m_vecKeywords", "m_vecUnits"; the member types are those of server_gamemodes.h

#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_load.h"

template <int MAX_SIZE> struct CKV3TransferValHelper<CUtlVectorFixed<int, MAX_SIZE>, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, CUtlVectorFixed<int, MAX_SIZE>& out, const KeyValues3* pValue) {
        out.SetCountNonDestructively(pValue->GetType() == KV3_TYPE_ARRAY ? pValue->GetArrayElementCount() : 0);
        if (out.Count() > 0)
            KV3_ReadInts(pValue, out.Count(), out.Base());
    }
};
template <> struct CKV3TransferValHelper<CDACTurboShopOfferingState, void> : KV3LoadStructHelper<CDACTurboShopOfferingState> {};
typedef CUtlVectorFixed<EUnitKeyword, 4> UnitKeywords_t;
template <> void KV3Load_Member<UnitKeywords_t>(CKV3TransferLoadContext*, const CKV3MemberName&, UnitKeywords_t&, int*); // server.dll:0xc0be0

inline void CDACTurboShopOfferingState::KV3TransferLoad(CKV3TransferLoadContext* pContext) {
    int nBucket = 0;
    KV3Load_Member(pContext, CKV3MemberName(0x94b973ec, "m_vecKeywords"), m_vecKeywords, &nBucket);
    KV3Load_Member(pContext, CKV3MemberName(0x3075eddc, "m_vecUnits"), m_vecUnits, &nBucket);
}

// server.dll:0xc5860 (441 B)
template void KV3Load_StructElements<CDACTurboShopOfferingState>(CKV3TransferLoadContext*, const KeyValues3*, int, CDACTurboShopOfferingState*);
