// src: RTTI (.?AVCEconEntity@@, .?AVIHasAttributes@@, .?AVCAttributeManager@@, .?AVCAttributeContainer@@, .?AVCEconItemView@@)
//      schema (work/schemas/server.dll.json: CEconEntity sizeof 0x988, CAttributeManager sizeof 0x68, CAttributeContainer sizeof 0x140)
//      disasm (server.dll:0x9955a0)
#define GAME_DLL
// server_entities.h pulls in client_entities.h, which defines client-side CAttributeManager and
// CAttributeContainer in the global namespace; scope those client definitions while including
// server_entities.h so server CAttributeManager / CAttributeContainer match global server RTTI.
#define CAttributeManager Client_CAttributeManager
#define CAttributeContainer Client_CAttributeContainer
#include "source2/server_entities.h"
#undef CAttributeContainer
#undef CAttributeManager
#include "source2/networkvar.h"
#include "source2/server_econ_item_view.h"
#include "source2/tier1/utlvector.h"

#include <stddef.h>
#include <stdint.h>

class CAttributeManager {
public:
    typedef CAttributeManager ThisClass;

    struct cached_attribute_float_t {
        float flIn;
        CUtlSymbolLarge iAttribHook;
        float flOut;
    };

    CAttributeManager() {
        m_iReapplyProvisionParity = 0;
        m_bPreventLoopback = false;
        m_ProviderType = 0;
        m_iOldReapplyProvisionParity = 0;
    }

    virtual void* Schema_DynamicBinding();
    virtual void Am1();
    virtual void NetworkStateChanged(uint32_t nOffset, int nIndex, ChangeAccessorFieldPathIndex_t path);
    virtual void Am3();
    virtual void Am4();
    virtual void Am5();
    virtual void InitializeAttributes(CBaseEntity* pEntity);
    virtual float ApplyAttributeFloat(float flValue, CBaseEntity* pInitiator, CUtlSymbolLarge iszAttribHook,
                                      CUtlVector<CBaseEntity*>* pItemList);
    virtual void OnAttributeValuesChanged();

    CUtlVector<CHandle<CBaseEntity> > m_Providers;        // +0x08
    CUtlVector<CHandle<CBaseEntity> > m_Receivers;        // +0x20
    CNetworkVar(int, m_iReapplyProvisionParity);          // +0x38
    CHandle<CBaseEntity> m_hOuter;                        // +0x3c
    bool m_bPreventLoopback;                              // +0x40
    CNetworkVar(int, m_ProviderType);                     // +0x44
    CUtlVector<cached_attribute_float_t> m_CachedResults; // +0x48
    int m_iOldReapplyProvisionParity;                     // +0x60
};

static_assert(offsetof(CAttributeManager, m_iReapplyProvisionParity) == 0x38, "m_iReapplyProvisionParity");
static_assert(offsetof(CAttributeManager, m_hOuter) == 0x3c, "m_hOuter");
static_assert(offsetof(CAttributeManager, m_bPreventLoopback) == 0x40, "m_bPreventLoopback");
static_assert(offsetof(CAttributeManager, m_ProviderType) == 0x44, "m_ProviderType");
static_assert(offsetof(CAttributeManager, m_CachedResults) == 0x48, "m_CachedResults");
static_assert(offsetof(CAttributeManager, m_iOldReapplyProvisionParity) == 0x60, "m_iOldReapplyProvisionParity");
static_assert(sizeof(CAttributeManager) == 0x68, "CAttributeManager size");

class CAttributeContainer : public CAttributeManager {
public:
    class NetworkVar_m_Item : public CEconItemView {
    public:
        void NetworkStateChanged() override;
    };

    CAttributeContainer() {}

    NetworkVar_m_Item m_Item; // +0x68
};

static_assert(offsetof(CAttributeContainer, m_Item) == 0x68, "CAttributeContainer::m_Item");
static_assert(sizeof(CAttributeContainer) == 0x140, "CAttributeContainer size");

class CEconEntity : public CBaseFlex, public IHasAttributes {
public:
    class NetworkVar_m_AttributeManager : public CAttributeContainer {
    public:
        void NetworkStateChanged(uint32_t nOffset, int nIndex, ChangeAccessorFieldPathIndex_t path) override;
    };

    CEconEntity();

    NetworkVar_m_AttributeManager m_AttributeManager; // +0x840
    CHandle<CBaseEntity> m_hOldProvidee;              // +0x980
    int32_t m_iOldOwnerClass;                         // +0x984
};

static_assert(offsetof(CEconEntity, m_AttributeManager) == 0x840, "CEconEntity::m_AttributeManager");
static_assert(offsetof(CEconEntity, m_hOldProvidee) == 0x980, "CEconEntity::m_hOldProvidee");
static_assert(offsetof(CEconEntity, m_iOldOwnerClass) == 0x984, "CEconEntity::m_iOldOwnerClass");
static_assert(sizeof(CEconEntity) == 0x988, "CEconEntity size");

CEconEntity::CEconEntity() {
    m_iOldOwnerClass = 0;
}
