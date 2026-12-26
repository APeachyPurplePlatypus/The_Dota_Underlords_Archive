#pragma once
// CUI_Page and CDAC_DB_Page (client.dll): the page base classes of the dashboard page manager.
// src: RTTI .?AVCUI_Page@@ (vtable client.dll:0xd0fa48, 93 slots), .?AVCDAC_DB_Page@@ (vtable 0xd0f758); both
//      constructors are inlined into every page factory (e.g. client.dll:0x0c65e0, 0x0b7f10, 0x0b6cd0).
// p4 2026-11-28: moved out of client_dac_postgame.h; the +0x20 member is the 32-bit value the constructor zeroes
// (was declared as a pointer) and both classes gain their inline constructors.
#include <float.h>
#include <stddef.h>
#include <stdint.h>
#include "panorama_panel2d.h"

class CUI_Page : public panorama::CPanel2D {
public:
    CUI_Page(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID), m_nPageState(0)
    {
        m_pPanel->SetTabIndex(FLT_MAX);
        m_pPanel->SetAcceptsFocus(true);
    }
    virtual ~CUI_Page() {} // runs CPanel2D::~CPanel2D (client.dll:0xaf5df0) after the CUI_Page vtable store

    bool BIsClientPanelEvent(panorama::CPanoramaSymbol symEvent) override; // slot 24, client.dll:0x93d160

    // Slots 79..91 of the 93-slot vtable (client.dll:0xd0fa48); one-instruction base bodies, meanings unknown.
    virtual bool Unk_79() { return true; }
    virtual void Unk_80() {}
    virtual void Unk_81() {}
    virtual void Unk_82() {}
    virtual void Unk_83() {}
    virtual int32_t Unk_84() { return 0; }
    virtual bool Unk_85() { return false; }
    virtual bool Unk_86() { return false; }
    virtual void Unk_87() {}
    // guess: names of slots 88 to 91 (the page manager's step forward, client.dll:0x182c60, asks the page first)
    virtual bool BHasOwnHistory() { return false; }
    virtual bool BCanGoForward() { return false; }
    virtual void GoForward() {}
    virtual bool BBlocksNavigation() { return false; }
    // slot 92 (+0x2e0) guess: name. CUI_PageManager::EnsurePage warns "created page that doesn't auto-delete" when false.
    virtual bool BAutoDelete() { return false; }

    int32_t m_nPageState; // +0x20 guess: name (zeroed by the constructor)
};
static_assert(sizeof(CUI_Page) == 0x28, "CUI_Page size");

class CDAC_DB_Page : public CUI_Page {
public:
    CDAC_DB_Page(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Page(pParent, pchPanelID)
    {
        m_pPanel->SetTabIndex(FLT_MAX);
        m_pPanel->SetAcceptsFocus(true);
    }
};
static_assert(sizeof(CDAC_DB_Page) == 0x28, "CDAC_DB_Page size");
