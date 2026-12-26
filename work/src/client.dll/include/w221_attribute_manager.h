#pragma once
// src: RTTI .?AVCAttributeManager@@ (client.dll); schema work/schemas/client.dll.json CAttributeManager (size 0x68):
//      m_Providers +0x08, m_Receivers +0x20, m_iReapplyProvisionParity +0x38, m_hOuter +0x3c,
//      m_bPreventLoopback +0x40, m_ProviderType +0x44, m_CachedResults +0x48.
// The non-networked int at +0x60 is m_iOldReapplyProvisionParity (public Source SDK attribute_manager.h; it is compared
// with m_iReapplyProvisionParity in client.dll:0x8dc290 and copied from it afterwards).

#include "w193_entity_lookup.h"

struct cached_attribute_float_t; // src: Source SDK attribute_manager.h (element of m_CachedResults)

class CAttributeManager {
public:
    virtual ~CAttributeManager();

    void OnDataChanged(int updateType); // src: client.dll:0x8dc290 (Source SDK CAttributeManager::OnDataChanged)
    void ClearCache();                  // src: client.dll:0x8dc820 (Source SDK CAttributeManager::ClearCache)

    C_BaseEntity* GetOuter() { return EntityFromHandle(m_hOuter); }

    CUtlVector<CHandle> m_Providers;                        // +0x08
    CUtlVector<CHandle> m_Receivers;                        // +0x20
    int m_iReapplyProvisionParity;                          // +0x38
    CHandle m_hOuter;                                       // +0x3c
    bool m_bPreventLoopback;                                // +0x40
    uint32_t m_ProviderType;                                // +0x44 (attributeprovidertypes_t)
    CUtlVector<cached_attribute_float_t*> m_CachedResults;  // +0x48
    int m_iOldReapplyProvisionParity;                       // +0x60
};
static_assert(offsetof(CAttributeManager, m_iReapplyProvisionParity) == 0x38, "m_iReapplyProvisionParity");
static_assert(offsetof(CAttributeManager, m_hOuter) == 0x3c, "m_hOuter");
static_assert(offsetof(CAttributeManager, m_CachedResults) == 0x48, "m_CachedResults");
static_assert(offsetof(CAttributeManager, m_iOldReapplyProvisionParity) == 0x60, "m_iOldReapplyProvisionParity");
static_assert(sizeof(CAttributeManager) == 0x68, "CAttributeManager size");
