// src: RTTI .?AVCEconItem@@ (CSharedObject slots 2, 6, 8), .?AVCSOEconItem@@; public Source SDK 2013 econ_item.cpp (method names and
//      bodies).
//   server.dll:0x9976c0  CEconItem::BParseFromMessage
//   server.dll:0x9978a0  CEconItem::BAddDestroyToMessage
//   server.dll:0x9979d0  CEconItem::Dump
// The generated file is part of this unit: the shipped code has the CSOEconItem constructor inline.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_custom_data.h"
#include "source2/gcsdk_pbso_p18.h"
#include "source2/tier0/vprof.h"
#include "source2/tier0/basetypes.h"
#include "source2/server_econ_item_view.h" // CEconAttrItemID
#include "source2/tier1/utlbuffer.h"
#include "../../protos/gen/base_gcmessages.pb.cc"

// server.dll:0x9976c0 (258 B)
bool CEconItem::BParseFromMessage(GCSDK::CSOID owner, CUtlBuffer& buf) {
    CSOEconItem msgItem;
    if (!msgItem.ParseFromArray(buf.Base(), buf.TellMaxPut())) {
        return false;
    }

    DeserializeFromProtoBufItem(msgItem);
    return true;
}

// server.dll:0x9978a0 (261 B)
bool CEconItem::BAddDestroyToMessage(std::string* pOut) const {
    CSOEconItem msgItem;
    msgItem.set_id(GetID().m_ulID);
    return msgItem.SerializeToString(pOut);
}

// server.dll:0x9979d0 (226 B)
void CEconItem::Dump() const {
    CSOEconItem msgItem;
    SerializeToProtoBufItem(msgItem);
    GCSDK::CProtoBufSharedObjectBase::Dump(msgItem);
}

// server.dll:0x997e30 (794 B)
void CEconItem::DeserializeFromProtoBufItem(const CSOEconItem& msgItem) {
    VPROF_BUDGET("CEconItem::DeserializeFromProtoBufItem()", "Steam");

    delete m_pCustomData;
    m_dirtyBits.m_bHasEquipSingleton = false;
    m_dirtyBits.m_bHasAttribSingleton = false;
    m_pCustomData = nullptr;

    m_ulID = msgItem.id();
    if (msgItem.has_original_id()) {
        SetOriginalID(msgItem.original_id());
    }
    m_unAccountID = msgItem.account_id();
    m_unDefIndex = msgItem.def_index();
    m_unQuality = msgItem.quality();
    m_unInventory = msgItem.inventory();
    m_unFlags = msgItem.flags();
    m_unOrigin = msgItem.origin();
    m_unStyle = msgItem.has_style() ? style_index_t(msgItem.style()) : INVALID_STYLE_INDEX;
    m_unLevel = Max(1u, msgItem.level());
    m_unQuantity = Max(1u, msgItem.quantity());

    for (int i = 0; i < msgItem.attribute_size(); ++i) {
        const CSOEconItemAttribute& msgAttr = msgItem.attribute(i);
        if (msgAttr.has_value() || !msgAttr.has_value_bytes()) {
            continue;
        }

        const CEconItemAttributeDefinition* pAttrDef = GetItemSchema()->GetAttributeDefinition(msgAttr.def_index());
        if (!pAttrDef) {
            continue;
        }
        pAttrDef->m_pAttrType->LoadByteStreamToEconAttributeValue(this, pAttrDef, msgAttr.value_bytes());
    }

    if (msgItem.has_interior_item()) {
        EnsureCustomDataExists();
        m_pCustomData->m_pInteriorItem = new CEconItem();
        m_pCustomData->m_pInteriorItem->DeserializeFromProtoBufItem(msgItem.interior_item());
    }

    if (m_dirtyBits.m_bHasEquipSingleton) {
        m_dirtyBits.m_bHasEquipSingleton = false;
    } else if (m_pCustomData) {
        m_pCustomData->m_vecEquipped.Purge();
    }

    for (int i = 0; i < msgItem.equipped_state_size(); ++i) {
        const CSOEconItemEquipped& msgEquipped = msgItem.equipped_state(i);
        Equip(msgEquipped.new_class(), msgEquipped.new_slot());
    }
}
