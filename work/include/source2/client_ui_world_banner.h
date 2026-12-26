#pragma once
// CDAC_UI_WorldBanner (client.dll): panel owning the banner objects shown over the board.
// src: RTTI .?AVCDAC_UI_WorldBanner@@ (vtable client.dll:0xe1e548; bases CPanel2D, IUIPanelClient), factory
//      client.dll:0x608210 (0x38 bytes), destructor client.dll:0x6082b0.
// p3 2026-11-28: was a stand-in on a filler base (CDAC_UI_WorldBannerBase) with a private vector class; now the
// canonical CPanel2D subclass with the shared CUtlVector.
#include <stddef.h>
#include <stdint.h>
#include "tier0_memalloc.h"
#include "tier1/utlvector.h"
#include "panorama_panel2d.h"

// guess: interface name and method name. The destructor calls slot 11 (+0x58) of every element; the element class is
// not identified yet, so only that slot has a name (slots 0..10 are numbered placeholders of this partial view).
class IWorldBannerItem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void Release(); // slot 11 (+0x58)
};

class CDAC_UI_WorldBanner : public panorama::CPanel2D {
public:
    CDAC_UI_WorldBanner(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID) {}
    virtual ~CDAC_UI_WorldBanner() override; // src: client.dll:0x6082b0

    CUtlVector<IWorldBannerItem*> m_vecItems; // +0x20..+0x38
};
static_assert(offsetof(CDAC_UI_WorldBanner, m_vecItems) == 0x20, "CDAC_UI_WorldBanner::m_vecItems");
static_assert(sizeof(CDAC_UI_WorldBanner) == 0x38, "CDAC_UI_WorldBanner size");
