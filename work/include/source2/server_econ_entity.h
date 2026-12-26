#pragma once
// src: RTTI (.?AVCEconEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEconEntity 0x988 [3 fields], base CBaseFlex 0x838 + IHasAttributes 0x08);
//      str ("Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CEconEntity header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_econ_item_view.h"

class ISchemaSystemTypeScope;

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class IEconEntityPrecacher {
public:
    virtual void Ep0(); virtual void Ep1();
    virtual void AddParticleSystem(const char* pszName); // slot 2 (+0x10)
    virtual void Ep3(); virtual void Ep4();
    virtual bool IsComplete();                           // slot 5 (+0x28)
};

struct CEconEntityPrecacheCtx {
    void* m_pKeyValues;                 // +0x00
    void* m_pReserved08;                // +0x08
    IEconEntityPrecacher* m_pPrecacher; // +0x10
};
static_assert(offsetof(CEconEntityPrecacheCtx, m_pPrecacher) == 0x10, "CEconEntityPrecacheCtx::m_pPrecacher");

struct CEconEntitySystem {
    void* m_pReserved00;                // +0x00
    IEconEntityPrecacher* m_pPrecacher; // +0x08
};
static_assert(offsetof(CEconEntitySystem, m_pPrecacher) == 0x08, "CEconEntitySystem::m_pPrecacher");

// src: RTTI .?AVIHasAttributes@@ (6 slots: CEconEntity vtable 0xf9a160 at +0x838); the same interface as the client's
//      (client_entities.h; one definition per TU through the guard below). Source SDK ihasattributes.h names.
#ifndef SOURCE2_IHASATTRIBUTES_DEFINED
#define SOURCE2_IHASATTRIBUTES_DEFINED
class IAttributeManager;
class IHasAttributes {
public:
    virtual void v0(); // slot 0: the destructor
    virtual IAttributeManager* GetAttributeManager();   // slot 1 (+0x08): called at client.dll:0x8dce34, server.dll:0x994434
    virtual IAttributeManager* GetAttributeContainer(); // slot 2 (+0x10)
    virtual class CBaseEntity* GetAttributeOwner();     // slot 3 (+0x18): called at client.dll:0x8dcf2c, server.dll:0x99452c
    virtual void v4();                                  // slot 4: GetAttributeList
    virtual void ReapplyProvision(); // slot 5 (+0x28): CEconEntity 0x9957c0
};
static_assert(sizeof(IHasAttributes) == 0x08, "IHasAttributes size");
#endif
typedef IHasAttributes IEconHasAttributes; // older spelling of this header

extern CEconEntitySystem* g_pEconEntitySystem; // src: server.dll:0x12538a0

void Server_EconEntityBasePrecache(CEntityInstance* pSelf, CEconEntityPrecacheCtx* pCtx); // src: server.dll:0xb19690

// ---- CAttributeContainer (schema server.dll.json: CAttributeContainer 0x140 = CAttributeManager 0x68 + CEconItemView 0xd8) ----
// server_entities.h also brings in the client attribute types.
namespace server {
class CAttributeManager {
public:
    virtual ~CAttributeManager();   // +0x00 (polymorphic CAttributeManager vtable)
    virtual void Am1();
    virtual void Am2();
    virtual void Am3();
    virtual void Am4();
    virtual void Am5();
    virtual void Am6();
    virtual void Am7();
    virtual void OnAttributeValuesChanged() { ClearCache(); } // src: guess - slot 8, server.dll:0x9db260
    void ClearCache(); // src: guess - server.dll:0x993df0, guarded by m_bPreventLoopback

    CUtlVectorRaw m_Providers;           // +0x08 (schema: m_Providers)
    CUtlVectorRaw m_Receivers;           // +0x20 (schema: m_Receivers)
    int32_t m_iReapplyProvisionParity;   // +0x38 (schema: m_iReapplyProvisionParity)
    CBaseHandle m_hOuter;                // +0x3c (schema: m_hOuter)
    uint32_t m_bPreventLoopback;         // +0x40 (schema: m_bPreventLoopback)
    uint32_t m_ProviderType;             // +0x44 (schema: m_ProviderType)
    CUtlVectorRaw m_CachedResults;       // +0x48 (schema: m_CachedResults, span 32)
    uint64_t m_nCachedResultsTail;       // +0x60
};
static_assert(sizeof(CAttributeManager) == 0x68, "CAttributeManager size");

} // namespace server
using CEconEntityAttrManager = server::CAttributeManager;

class CEconEntityAttrList {
public:
    virtual ~CEconEntityAttrList();      // +0x00 (CAttributeList vtable)
    CUtlVectorRaw m_vecAttributes;       // +0x08
    void* m_pAttrListManager;            // +0x20
    CUtlVectorRaw m_vecDynamicAttrs;     // +0x28
    CUtlVectorRaw m_vecStaticAttrs;      // +0x40
    CUtlVectorRaw m_vecNetworkedAttrs;   // +0x58
    uint64_t m_nAttrListFlags0;          // +0x70
    uint64_t m_nAttrListFlags1;          // +0x78
};
static_assert(sizeof(CEconEntityAttrList) == 0x80, "CEconEntityAttrList size");

namespace server {
class CAttributeContainer : public CAttributeManager {
public:
    void OnAttributeValuesChanged() override; // server.dll:0x9db220
    CEconItemView m_Item;          // +0x68..+0x140 (schema: m_Item)
};
static_assert(sizeof(CAttributeContainer) == 0x140, "CAttributeContainer size");

} // namespace server
using CEconEntityAttrContainer = server::CAttributeContainer;
using CEconEntityItemView = CEconItemView;

// ---- CEconEntity (schema server.dll.json: sizeof 0x988, 3 fields, base CBaseFlex 0x838 + IEconHasAttributes 0x08) ----
class CEconEntity : public CBaseFlex, public IHasAttributes {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CEconEntity(); // server.dll:0x9955a0 (schema class ops 0x995c50)
    const char* GetParticleEffectName() override; // slot 253 (+0x7e8), a CBaseAnimating slot (server_entities.h)

    void Precache(CEconEntityPrecacheCtx* pCtx); // server.dll:0x6f2df0 (170 B)

    CEconEntityAttrContainer m_AttributeManager; // +0x840..+0x980
    CBaseHandle m_hOldProvidee;                  // +0x980
    int32_t m_iOldOwnerClass;                    // +0x984
};
static_assert(offsetof(CEconEntity, m_AttributeManager) == 0x840, "CEconEntity::m_AttributeManager");
static_assert(offsetof(CEconEntity, m_hOldProvidee) == 0x980, "CEconEntity::m_hOldProvidee");
static_assert(offsetof(CEconEntity, m_iOldOwnerClass) == 0x984, "CEconEntity::m_iOldOwnerClass");
static_assert(sizeof(CEconEntity) == 0x988, "CEconEntity size");
// src: RTTI .?AVCBaseAttributableItem@@; schema (sizeof 0x988, no fields); schema class ops 0x995c50
class CBaseAttributableItem : public CEconEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
