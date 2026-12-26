#pragma once
// src: RTTI (.?AVCUI_Popup_Generic@@, .?AVCPanel2D@panorama@@ in client.dll:0x93fe00)
// Canonical Source 2 CUI_Popup_Generic header (reads panorama_event.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama_event.h"

class IPopupGenericPanelOps {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void LoadLayout(const char* pszLayout, bool bOverride, bool bPartial); // slot 12 (+0x60)
};

struct CPopupGenericEventType {
    uint16_t m_nValue;
    CPopupGenericEventType() : m_nValue(0xFFFF) {}
    CPopupGenericEventType(const CPopupGenericEventType& rhs) : m_nValue(rhs.m_nValue) {}
};
static_assert(sizeof(CPopupGenericEventType) == 0x02, "CPopupGenericEventType size");

class IPopupGenericUIEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void RegisterEventHandler(CPopupGenericEventType eventType, void* pPanel, panorama::CUtlAbstractDelegate del); // slot 40 (+0x140)
};

extern IPopupGenericUIEngine* g_pPopupGenericUIEngine; // src: client.dll:0x1121670
extern CPopupGenericEventType g_PopupGenericCancelEvent; // src: client.dll:0x104ceec
extern void PopupGeneric_OnCancelHandler(void* pObj);  // src: client.dll:0x940540

class CUI_Popup_Generic {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81();
    virtual const char* GetLayoutFile(); // slot 82 (+0x290)

    IPopupGenericPanelOps* m_pPanelOps; // +0x08
    uint8_t m_Opaque10[0x58];           // +0x10..+0x68 // RULE-EXCEPTION: filler-member, opaque popup base fields before m_bInitialized (+0x68)
    bool m_bInitialized;                // +0x68

    void EnsureInitialized(); // src: client.dll:0x93fe00
};
static_assert(offsetof(CUI_Popup_Generic, m_pPanelOps) == 0x08, "CUI_Popup_Generic::m_pPanelOps");
static_assert(offsetof(CUI_Popup_Generic, m_bInitialized) == 0x68, "CUI_Popup_Generic::m_bInitialized");
