// src: RTTI (.?AVCPropVRHand@@ in server.dll),
//      disasm server.dll:0x918d90..0x918f7b (491 B); calls CPropVRTrackedObject::Precache (0x920ba0) and
//      PrecacheModel (0x3ac580) three times with key hash 0xc8bfbc06 from CEntityKeyValues.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entity_key_values.h"
#include "source2/fieldtype.h"

class IEntityResourceManifest;

struct CEntityPrecacheContext {
    CEntityKeyValues* m_pKeyValues;               // +0x00
    void* m_pField08;                             // +0x08
    IEntityResourceManifest* m_pResourceManifest; // +0x10
};
static_assert(offsetof(CEntityPrecacheContext, m_pResourceManifest) == 0x10, "CEntityPrecacheContext::m_pResourceManifest");

void PrecacheModel(const char* pszModelName, IEntityResourceManifest* pManifest); // src: server.dll:0x3ac580

static inline const char* GetEntityKeyValueString(CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(pKV, nKeyHash);
    if (kv.m_nType == FIELD_CSTRING) {
        const char* pszVal = static_cast<const char*>(kv.m_pValue);
        if (pszVal && pszVal[0] != '\0') {
            return pszVal;
        }
    }
    return pszDefault;
}

class CPropVRTrackedObject {
public:
    virtual void Precache(CEntityPrecacheContext* pContext); // src: server.dll:0x920ba0
};

class CPropVRHand : public CPropVRTrackedObject {
public:
    // src: RTTI CPropVRHand; precaches base tracked object and hand model keyvalues (server.dll:0x918d90, 491 B)
    void Precache(CEntityPrecacheContext* pContext) override;
};

void CPropVRHand::Precache(CEntityPrecacheContext* pContext) {
    CPropVRTrackedObject::Precache(pContext);
    PrecacheModel(GetEntityKeyValueString(pContext->m_pKeyValues, 0xc8bfbc06u, ""), pContext->m_pResourceManifest);
    PrecacheModel(GetEntityKeyValueString(pContext->m_pKeyValues, 0xc8bfbc06u, ""), pContext->m_pResourceManifest);
    PrecacheModel(GetEntityKeyValueString(pContext->m_pKeyValues, 0xc8bfbc06u, ""), pContext->m_pResourceManifest);
}
