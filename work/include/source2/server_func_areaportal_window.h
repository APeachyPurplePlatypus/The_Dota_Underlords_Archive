#pragma once
// src: RTTI (.?AVCFuncAreaPortalWindow@@, .?AVCFuncAreaPortalBase@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFuncAreaPortalBase 0x648 [3 fields], CFuncAreaPortalWindow 0x668 [5 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CFuncAreaPortalBase / CFuncAreaPortalWindow header.

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "server_entities.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

struct CAreaPortalResourceBinding {
    uint64_t m_nBinding00;
    uint64_t m_nBinding08;
    uint32_t m_nFlags;      // +0x10 (bit 0x20 tracked)
    uint32_t m_nPad14;      // +0x14
    // volatile: atomic reference count modified via _InterlockedDecrement in CStrongHandle release
    volatile long m_nRefCount; // +0x18
};
static_assert(offsetof(CAreaPortalResourceBinding, m_nFlags) == 0x10, "CAreaPortalResourceBinding::m_nFlags");
static_assert(offsetof(CAreaPortalResourceBinding, m_nRefCount) == 0x18, "CAreaPortalResourceBinding::m_nRefCount");

class IAreaPortalResourceSystem {
public:
    virtual void Rs0();
    virtual void Rs1();
    virtual void ReleaseResource(const CAreaPortalResourceBinding* pBinding); // slot 2 (+0x10)
    virtual void Rs3();
    virtual void UnregisterHandle(const CAreaPortalResourceBinding* pBinding, int32_t nType, const CAreaPortalResourceBinding** ppHandle); // slot 4 (+0x20)
};

extern IAreaPortalResourceSystem* g_pAreaPortalResourceSystem; // src: server.dll:0x1254368

struct CAreaPortalStrongHandle {
    const CAreaPortalResourceBinding* m_pBinding;

    ~CAreaPortalStrongHandle() {
        if (m_pBinding) {
            if (g_pAreaPortalResourceSystem) {
                if (m_pBinding->m_nFlags & 0x20u) {
                    g_pAreaPortalResourceSystem->UnregisterHandle(m_pBinding, 2, &m_pBinding);
                }
                _InterlockedDecrement(&const_cast<CAreaPortalResourceBinding*>(m_pBinding)->m_nRefCount);
                if (g_pAreaPortalResourceSystem && m_pBinding->m_nRefCount == 0) {
                    g_pAreaPortalResourceSystem->ReleaseResource(m_pBinding);
                }
                m_pBinding = nullptr;
            }
        }
    }
};
static_assert(sizeof(CAreaPortalStrongHandle) == 0x08, "CAreaPortalStrongHandle size");

// ---- CFuncAreaPortalBase (schema server.dll.json: sizeof 0x648, 3 fields, base CBaseModelEntity 0x638) ----
class CFuncAreaPortalBase : public CBaseModelEntity {
public:
    CFuncAreaPortalBase(); // server.dll:0x83f690 (schema class ops 0x83f5c0, 0x43c030)
    ~CFuncAreaPortalBase(); // src: server.dll:0x83f820

    // slot 215 (+0x6b8), public Source SDK func_areaportalbase.h: lets the entity close its portal for the given view points
    virtual bool UpdateVisibility(const CUtlVector<Vector>& vOrigins, float fovDistanceAdjustFactor, bool& bIsOpenOnClient);

    uint32_t m_portalNumber;       // +0x638
    int32_t m_iPortalVersion;      // +0x63c
    uint16_t m_AreaPortalsElement; // +0x640, CUtlLinkedList index stored by server.dll:0x83f7c6
};
static_assert(offsetof(CFuncAreaPortalBase, m_portalNumber) == 0x638, "CFuncAreaPortalBase::m_portalNumber");
static_assert(sizeof(CFuncAreaPortalBase) == 0x648, "CFuncAreaPortalBase size");

// ---- CAreaPortal (schema server.dll.json: sizeof 0x650, 1 field; RTTI vtable 0xf1aa70) ----
class CAreaPortal : public CFuncAreaPortalBase {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    int32_t m_state = 1; // +0x648 (AREAPORTAL_OPEN from the inline constructor in the schema class ops 0x83f5c0)
};
static_assert(offsetof(CAreaPortal, m_state) == 0x648, "CAreaPortal::m_state");
static_assert(sizeof(CAreaPortal) == 0x650, "CAreaPortal size");

// ---- CFuncAreaPortalWindow (schema server.dll.json: sizeof 0x668, 5 fields, base CFuncAreaPortalBase 0x648) ----
class CFuncAreaPortalWindow : public CFuncAreaPortalBase {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    virtual ~CFuncAreaPortalWindow(); // server.dll:0x83fdb0 (174 B scalar deleting dtor)
    bool UpdateVisibility(const CUtlVector<Vector>& vOrigins, float fovDistanceAdjustFactor, bool& bIsOpenOnClient) override; // server.dll:0x8401e0
    bool IsWindowOpen(const CUtlVector<Vector>& vOrigins, float fovDistanceAdjustFactor); // public Source SDK func_areaportalwindow.cpp; expanded in 0x8401e0

    float m_flFadeStartDist = 0.0f;                 // +0x648
    float m_flFadeDist = 0.0f;                      // +0x64c
    float m_flTranslucencyLimit = 0.0f;             // +0x650
    CUtlSymbolLarge m_iBackgroundBModelName = { nullptr }; // +0x658 // +0x658 // +0x658
    CAreaPortalStrongHandle m_iBackgroundModelIndex = { nullptr }; // +0x660
};
static_assert(offsetof(CFuncAreaPortalWindow, m_flFadeStartDist) == 0x648, "CFuncAreaPortalWindow::m_flFadeStartDist");
static_assert(offsetof(CFuncAreaPortalWindow, m_iBackgroundModelIndex) == 0x660, "CFuncAreaPortalWindow::m_iBackgroundModelIndex");
static_assert(sizeof(CFuncAreaPortalWindow) == 0x668, "CFuncAreaPortalWindow size");
