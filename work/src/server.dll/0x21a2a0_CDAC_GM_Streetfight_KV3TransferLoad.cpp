// src: RTTI (.?AVCDAC_GM_Streetfight@@), schema (CDAC_GM_Streetfight: m_unUnderlord, m_unPlayerSlot,
//      m_unBotSlot, m_unStreetfightID, m_unPrestigeLevel), strings in server.dll:0x21a2a0 (483 B).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_gamemodes.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/kv3_transfer_load.h"

extern template void KV3Load_Member<uint8_t>(CKV3TransferLoadContext* pContext, const CKV3MemberName& name, uint8_t& out, int* pBucket);
extern template void KV3Load_Member<uint32_t>(CKV3TransferLoadContext* pContext, const CKV3MemberName& name, uint32_t& out, int* pBucket);

// server.dll:0x21a2a0 (483 B)
void CDAC_GM_Streetfight::KV3TransferLoad(CKV3TransferLoadContext* pContext)
{
    CDAC_GM_Normal::KV3TransferLoad(pContext);

    int nBucket = 0;
    KV3Load_Member<uint8_t>(pContext, CKV3MemberName(0xa0dba153u, "m_unUnderlord"), m_unUnderlord, &nBucket);
    KV3Load_Member<uint8_t>(pContext, CKV3MemberName(0x0865eaa4u, "m_unPlayerSlot"), m_unPlayerSlot, &nBucket);
    KV3Load_Member<uint8_t>(pContext, CKV3MemberName(0xe82d7cd5u, "m_unBotSlot"), m_unBotSlot, &nBucket);

    if (const KeyValues3* pValue = KV3Load_FindMember(pContext, CKV3MemberName(0x69a63d24u, "m_unStreetfightID"), &nBucket))
    {
        m_unStreetfightID = KV3_GetNumber<uint32_t>(pValue);
    }
    else
    {
        KeyValues3 nullVal(static_cast<uint8_t>(KV3_TYPE_NULL));
        m_unStreetfightID = KV3_GetNumber<uint32_t>(&nullVal);
    }

    KV3Load_Member<uint32_t>(pContext, CKV3MemberName(0xa1d860dbu, "m_unPrestigeLevel"), m_unPrestigeLevel, &nBucket);
}
