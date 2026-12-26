#pragma once
// src: RTTI (.?AVCSteamAccountIDAttributeCollector@@, .?AVCVisibleAttributeDisplayer@@ in client.dll)
//      disasm (client.dll:0x8e6bd0, 0x8f0960); CEconItemAttributeDefinition (+0x1a m_bStoredAsInteger verified in econ_tools_g10.h:163)
// Client econ attribute collectors (Steam account ID & visible attribute displayer)
// (reads frozen econ_item_attributes.h and tier1/utlvector.h 100% read-only; 0 filler arrays, 0 manual vtable fields, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#include "source2/econ_item_attributes.h"
#include "source2/tier1/utlvector.h"

struct CClientEconAttrDefView : public CEconItemAttrDef {
    bool m_bHidden;
    bool m_bForceOutputDescription;
    bool m_bStoredAsInteger;
    bool m_bInstanceData;
    int32_t m_nAssetClassExport;
    int32_t m_nDescriptionFormat;
    int32_t m_nEffectType;
    int32_t m_nAttrValueType;
};
static_assert(offsetof(CClientEconAttrDefView, m_bHidden) == 0x18,
              "CClientEconAttrDefView::m_bHidden offset");
static_assert(offsetof(CClientEconAttrDefView, m_nAttrValueType) == 0x28,
              "CClientEconAttrDefView::m_nAttrValueType offset");

class CClientSteamAccountIDCollector {
public:
    virtual ~CClientSteamAccountIDCollector();
    bool OnIterateAttributeValue(const CClientEconAttrDefView* pAttrDef,
                                 uint32_t unAccountID); // src: client.dll:0x8e6bd0 (ch=7, 234 B)

    CUtlVector<uint32_t> m_AccountIDs;
};
static_assert(offsetof(CClientSteamAccountIDCollector, m_AccountIDs) == 0x08,
              "CClientSteamAccountIDCollector::m_AccountIDs offset");

struct ClientVisibleAttrEntry_t {
    const CClientEconAttrDefView* m_pAttrDef;
    uint32_t m_unValue;
};
static_assert(offsetof(ClientVisibleAttrEntry_t, m_unValue) == 0x08,
              "ClientVisibleAttrEntry_t::m_unValue offset");
static_assert(sizeof(ClientVisibleAttrEntry_t) == 0x10, "ClientVisibleAttrEntry_t size");

class CClientVisibleAttributeDisplayer {
public:
    virtual ~CClientVisibleAttributeDisplayer();
    bool OnIterateAttributeValue(const CClientEconAttrDefView* pAttrDef,
                                 uint32_t unValue); // src: client.dll:0x8f0960 (ch=7, 241 B)

    CUtlVector<ClientVisibleAttrEntry_t> m_VisibleAttrs;
};
static_assert(offsetof(CClientVisibleAttributeDisplayer, m_VisibleAttrs) == 0x08,
              "CClientVisibleAttributeDisplayer::m_VisibleAttrs offset");
