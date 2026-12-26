#pragma once
// The savers of the DAC ids, definition pointers (they write the id of the definition) and small classes

#include "dac_definitions.h"
#include "dac_player_slot.h"
#include "dac_shareddefs.h"
#include "dac_unit_state.h"
#include "kv3_transfer_save.h"

// guess: the id is unsigned here: server.dll:0xb87e0 does not share the constant with the bucket index -1 of the same function
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const ConstDACUnitDefPtrAlias& pUnitDef) {
    uint32_t nUnitID = pUnitDef ? static_cast<uint32_t>(pUnitDef->m_nID) : 0xffffffffu;
    KV3Save_ChangeType(pValue, KV3_TYPE_INT);
    pValue->m_nInt64 = static_cast<int>(nUnitID);
}

// The ids write their number, the other classes a table
template <class T> inline typename std::enable_if<std::is_class<T>::value>::type KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const T& object) {
    const T* pObject = &object;
    KV3Save_Class(pContext, pObject, pValue);
}
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const Vector& vector) { pValue->SetFloatArray(3, &vector.x); }
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const QAngle& angle) { pValue->SetFloatArray(3, &angle.x); }
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const UnderlordID_t& unUnderlordID) { KV3Save_Value(pContext, pValue, unUnderlordID.m_Value); }
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const PlayerSlot_t& unPlayerSlot) { KV3Save_Value(pContext, pValue, unPlayerSlot.m_Data); }
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const DACAbilityID_t& unItemID) {
    int64_t nItemID = unItemID.m_Value;
    KV3Save_ChangeType(pValue, KV3_TYPE_INT);
    pValue->m_nInt64 = nItemID;
}
