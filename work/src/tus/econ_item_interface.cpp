// src: public Source SDK 2013 econ_item_interface.cpp and econ_item.cpp; RTTI .?AVIEconItemInterface@@ (vtable server.dll:0xf99508),
//      .?AVCEconItem@@ (vtable server.dll:0xf99420). CEconItem overrides slots 4 and 5 with functions that use the statics of the
//      base bodies (server.dll:0x1307e08, 0x1307e28): the base functions are expanded in them.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_attribute_socket.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // tier0.dll

// guess: which public SDK econ_item_constants.h flag each bit is; values from the shipped tests
enum {
    kEconItemFlag_CannotTrade = 1 << 1,
    kEconItemFlag_CannotBeUsedInCrafting = 1 << 3
};

// guess: name. Bit 29 of the inventory token; items with it can be neither crafted nor deleted (server.dll:0x99aacb, 0x99ac91).
inline bool IsReservedPosition(uint32_t unInventoryToken) {
    return (unInventoryToken >> 29) & 1;
}

// server.dll:0x99a7e0 (408 B)
bool IEconItemInterface::IsCommodity() const {
    if (!GetItemDefinition()) {
        return false;
    }

    static CSchemaAttributeDefHandle pAttrib_IsCommodity("is commodity");
    if (pAttrib_IsCommodity && FindAttribute(this, pAttrib_IsCommodity)) {
        return true;
    }
    return false;
}

// server.dll:0x99a980 (427 B)
bool IEconItemInterface::IsUsableInCrafting() const {
    if (!GetItemDefinition()) {
        return false;
    }

    static CSchemaAttributeDefHandle pAttrib_CannotCraft("cannot craft");
    if (FindAttribute(this, pAttrib_CannotCraft)) {
        return false;
    }
    if (GetFlags() & kEconItemFlag_CannotTrade) {
        return false;
    }
    if (IsReservedPosition(GetInventoryToken())) {
        return false;
    }

    switch (GetOrigin()) {
    case -1:
    case 5:
    case 14:
    case 17:
    case 18:
        return false;
    }

    if (GetQuality() >= 5 && GetQuality() <= 7) {
        return false;
    }
    if (GetFlags() & kEconItemFlag_CannotBeUsedInCrafting) {
        return false;
    }
    return true;
}

// server.dll:0x99a620 (445 B)
uint32_t IEconItemInterface::GetExpirationDate() const {
    // dynamic attributes, if present, override a static expiration timer
    static CSchemaAttributeDefHandle pAttrib_ExpirationDate("expiration date");
    unsigned int unExpirationDate;
    if (pAttrib_ExpirationDate && FindAttribute(this, pAttrib_ExpirationDate, &unExpirationDate)) {
        return unExpirationDate;
    }

    return GetItemDefinition() ? GetItemDefinition()->GetExpirationDate() : 0;
}

// server.dll:0x99ac00 (487 B)
bool IEconItemInterface::CanBeDeleted() const {
    const CEconItemDefinition* pItemDef = GetItemDefinition();
    if (!pItemDef || pItemDef->IsDefaultItem()) {
        return false;
    }

    const char* pszRarity = GetItemSchema()->GetRarityName(pItemDef->GetRarity());
    if (!V_stricmp_fast(pszRarity ? pszRarity : "unknown", "arcana")) {
        return false;
    }
    if (IsReservedPosition(GetInventoryToken())) {
        return false;
    }

    static CSchemaAttributeDefHandle pAttrib_CannotDelete("cannot delete");
    return !FindAttribute(this, pAttrib_CannotDelete);
}

// server.dll:0x997150 (411 B)
bool CEconItem::IsCommodity() const {
    return IEconItemInterface::IsCommodity();
}

// server.dll:0x9974d0 (460 B)
bool CEconItem::IsUsableInCrafting() const {
    return IEconItemInterface::IsUsableInCrafting();
}

// guess: name. The two functions below are its users.
inline const char* GetStringAttribute(const CEconItem* pItem, const CEconItemAttributeDefinition* pAttrDef) {
    if (!pAttrDef) {
        return nullptr;
    }

    const char* pszValue;
    return FindAttribute_UnsafeBitwiseCast<CAttribute_String>(pItem, pAttrDef, &pszValue) ? pszValue : nullptr;
}

// server.dll:0x996890 (321 B)
const char* CEconItem::GetCustomName() const {
    static CSchemaAttributeDefHandle pAttrib_CustomName("custom name attr");
    return GetStringAttribute(this, pAttrib_CustomName);
}

// server.dll:0x996be0 (321 B)
const char* CEconItem::GetCustomDesc() const {
    static CSchemaAttributeDefHandle pAttrib_CustomDesc("custom desc attr");
    return GetStringAttribute(this, pAttrib_CustomDesc);
}

// server.dll:0x996e70 (734 B)
bool CEconItem::GetSocketInfo(EconItemSocketInfo_t* pInfo) const {
    if (!(GetItemDefinition()->m_nCapabilities & 0x1000000)) {
        return false;
    }

    CAttribute_Socket socket;
    static CSchemaAttributeDefHandle pAttrib_Socket1("socket 1");
    if (!FindAttribute(this, pAttrib_Socket1, &socket)) {
        return false;
    }

    static CSchemaAttributeDefHandle pAttrib_GemNotRemovable("gem not removable");
    unsigned int unGemNotRemovable;
    pInfo->m_bGemNotRemovable = FindAttribute(this, pAttrib_GemNotRemovable, &unGemNotRemovable);
    pInfo->m_bHasSocket = true;
    pInfo->m_nGemDefIndex = socket.GetSocket()->GetGemDefIndex();
    if (!pInfo->m_nGemDefIndex) {
        pInfo->m_nGemDefIndex = -1;
    }
    pInfo->m_nSocketType = socket.GetSocket()->GetSocketType();
    pInfo->m_nStrangeType = pInfo->m_nSocketType == 3 ? socket.GetSocket()->GetGemInt("strange_type") : -1;
    return true;
}
