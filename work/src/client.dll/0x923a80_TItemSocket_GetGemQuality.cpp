// src: RTTI (.?AV?$TItemSocket@VCProtoItemSocket_Empty@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_Autograph@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_Color@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_Effect@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_Spectator@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_Strange@@@@,
//            .?AV?$TItemSocket@VCProtoItemSocket_AssetModifier@@@@)
// Reconstructed Source 2 TItemSocket<T>::GetGemQuality()
// (client.dll:0x923a80 [326 B], 11 open twins across client.dll + server.dll).
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/legacy/econ_item_schema.h"

struct CEconItemDefinition {
    bool FindAttribute(const CEconItemAttributeDefinition* pAttrDef, uint32_t* pOutValue) const; // src: client.dll:0x924fe0
};

struct CEconItemSchemaWrapper {
    void* m_pVtable;
    CEconItemSchema m_Schema;
};
static_assert(offsetof(CEconItemSchemaWrapper, m_Schema) == 0x08, "m_Schema offset");

extern CEconItemSchemaWrapper* GetItemSchema(); // src: client.dll:0x918b80

class CSchemaAttributeDefHandle {
public:
    CSchemaAttributeDefHandle(const char* pszName) {
        m_pszName = pszName;
        m_pAttrDef = static_cast<const CEconItemAttributeDefinition*>(GetItemSchema()->m_Schema.GetAttributeDefinitionByName(m_pszName));
        m_nReloadCount = GetItemSchema()->m_Schema.m_nReloadCount;
        m_bReserved = false;
    }

    ~CSchemaAttributeDefHandle(); // triggers atexit registration

    const CEconItemAttributeDefinition* Get() const {
        if (!m_pszName) {
            return nullptr;
        }
        int32_t nCurReload = GetItemSchema()->m_Schema.m_nReloadCount;
        if (m_nReloadCount != nCurReload) {
            m_pAttrDef = static_cast<const CEconItemAttributeDefinition*>(GetItemSchema()->m_Schema.GetAttributeDefinitionByName(m_pszName));
            m_nReloadCount = nCurReload;
        }
        return m_pAttrDef;
    }

private:
    const char* m_pszName;
    mutable const CEconItemAttributeDefinition* m_pAttrDef;
    mutable int32_t m_nReloadCount;
    bool m_bReserved;
};

struct ItemDefIndex_t {
    uint32_t m_nValue;
    ItemDefIndex_t() : m_nValue(0) {}
};

class IItemSocket {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual ItemDefIndex_t GetGemDefIndex() const = 0; // slot 20 (+0xa0)
};

struct CProtoItemSocket_Empty {};

template <typename ProtoT>
class TItemSocket : public IItemSocket {
public:
    // client.dll:0x923a80 (326 B)
    virtual int32_t GetGemQuality() const {
        CEconItemSchema* pSchema = &GetItemSchema()->m_Schema;
        const CEconItemDefinition* pItemDef = pSchema->GetItemDefinition(GetGemDefIndex().m_nValue, false);
        if (!pItemDef) {
            return -1;
        }
        static CSchemaAttributeDefHandle s_AttrGemQuality("gem quality");
        uint32_t nQuality;
        if (pItemDef->FindAttribute(s_AttrGemQuality.Get(), &nQuality)) {
            return static_cast<int32_t>(nQuality);
        }
        return -1;
    }
};

template class TItemSocket<CProtoItemSocket_Empty>;
