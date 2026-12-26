#pragma once
// src: RTTI (.?AVCEconItem@@, .?AVIEconItemInterface@@, .?AVIEconItemAttributeIterator@@,
//            .?AVISchemaAttributeType@@, .?AVCEconItemSchema@@, .?AVCEconItemDefinition@@);
//      disasm server.dll:0x9972f0 / client.dll:0x8e3650 (475 B x2).
// ISchemaAttributeType; the schema and its attribute map are in econ_item_schema.h.

#include <stddef.h>
#include <stdint.h>

#include "econ_item.h"
#include "tier1/utlmemory.h"

struct CEconItemAttrDef;
class CEconItemAttributeDefinition; // econ_item_attribute.h

// src: public SDK 2013 econ_item_schema.h; slot order confirmed by the calls in server.dll:0x9964b0 (3, 6), 0x9961f0 (8), 0x9972f0 (9)
class ISchemaAttributeType {
public:
    virtual ~ISchemaAttributeType() {}                        // slot 0: server.dll:0x9b1ec0
    virtual unsigned int GetTypeUniqueIdentifier() const = 0; // slot 1: server.dll:0x9c8ca0 family
    virtual void LoadEconAttributeValue(CEconItem* pTargetItem, const CEconItemAttributeDefinition* pAttrDef, const attribute_data_union_t& value) const = 0; // slot 2
    virtual void ConvertEconAttributeValueToByteStream(const attribute_data_union_t& value, std::string* out_psBytes) const = 0; // slot 3
    virtual bool BConvertStringToEconAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const char* pszValue, attribute_data_union_t* out_pValue, bool bEnableTerribleBackwardsCompatibilitySchemaParsingCode) const = 0; // slot 4
    virtual void ConvertEconAttributeValueToString(const CEconItemAttributeDefinition* pAttrDef, const attribute_data_union_t& value, std::string* out_ps) const = 0; // slot 5
    virtual void LoadByteStreamToEconAttributeValue(CEconItem* pTargetItem, const CEconItemAttributeDefinition* pAttrDef, const std::string& sBytes) const = 0; // slot 6
    virtual void InitializeNewEconAttributeValue(attribute_data_union_t* out_pValue) const = 0; // slot 7
    virtual void UnloadEconAttributeValue(attribute_data_union_t* out_pValue) const = 0; // slot 8
    virtual bool OnIterateAttributeValue(IEconItemAttributeIterator* pIterator, const CEconItemAttributeDefinition* pAttrDef, const attribute_data_union_t& value) const = 0; // slot 9
    virtual bool BSupportsGameplayModificationAndNetworking() const { return false; } // slot 10
};

struct CEconItemAttrDef {
    virtual ~CEconItemAttrDef();       // +0x00 (vptr)
    void* m_pSchemaRef;                // +0x08
    ISchemaAttributeType* m_pAttrType; // +0x10
};
static_assert(offsetof(CEconItemAttrDef, m_pAttrType) == 0x10, "CEconItemAttrDef::m_pAttrType");
