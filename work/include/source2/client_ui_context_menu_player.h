#pragma once
// src: RTTI (.?AVCDAC_UI_ContextMenu_Player@@, .?AVCGameEventListener@@ in client.dll:0x11b3f0)
//      str "EntranceAnimation" @ 0xd241b0
// Canonical Source 2 CDAC_UI_ContextMenu_Player header (reads gameeventlistener.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventlistener.h"

struct CContextMenuPanoramaSymbol {
    uint16_t m_nValue;
    explicit CContextMenuPanoramaSymbol(const char* pszName); // src: client.dll:0xaff4f0
    CContextMenuPanoramaSymbol(const CContextMenuPanoramaSymbol& other) : m_nValue(other.m_nValue) {}
};
static_assert(sizeof(CContextMenuPanoramaSymbol) == 2, "CContextMenuPanoramaSymbol size");

class IContextMenuPanel {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void AddClass(CContextMenuPanoramaSymbol sym);    // slot 135 (+0x438)
    virtual void v136(); virtual void v137(); virtual void v138();
    virtual void RemoveClass(CContextMenuPanoramaSymbol sym); // slot 139 (+0x458)
};

class CDAC_UI_ContextMenuRoot {
public:
    virtual ~CDAC_UI_ContextMenuRoot(); // src: client.dll:0xb64900

    IContextMenuPanel* m_pPanel; // +0x08
    uint8_t m_Opaque10[0x40];    // +0x10..+0x50 // RULE-EXCEPTION: filler-member, opaque CUI_ContextMenu_Script body before CGameEventListener (+0x50)
};
static_assert(sizeof(CDAC_UI_ContextMenuRoot) == 0x50, "CDAC_UI_ContextMenuRoot size");

// src: RTTI (.?AVCUI_ContextMenu_Base@@, vtable client.dll:0xebd020)
class CUI_ContextMenu_Base : public CDAC_UI_ContextMenuRoot {
public:
    virtual ~CUI_ContextMenu_Base() override {}
};
static_assert(sizeof(CUI_ContextMenu_Base) == 0x50, "CUI_ContextMenu_Base size");

using CDAC_UI_ContextMenuPanelBase = CUI_ContextMenu_Base;

extern void ContextMenuPlayer_BaseOnLayoutTraverse(CUI_ContextMenu_Base* pMenu); // src: client.dll:0xb65880

class CDAC_UI_ContextMenu_Player : public CUI_ContextMenu_Base, public CGameEventListener {
public:
    uint64_t m_nReserved60;     // +0x60
    bool m_bPlayEntranceAnim;   // +0x68
    uint8_t m_nAlign69[7];      // +0x69..+0x70

    virtual ~CDAC_UI_ContextMenu_Player() override;        // src: client.dll:0x11ac00 (140 B)
    void OnLayoutTraverse(float flWidth, float flHeight); // src: client.dll:0x11b3f0
};
static_assert(offsetof(CDAC_UI_ContextMenu_Player, m_bRegisteredForEvents) == 0x58, "CDAC_UI_ContextMenu_Player::m_bRegisteredForEvents");
static_assert(offsetof(CDAC_UI_ContextMenu_Player, m_bPlayEntranceAnim) == 0x68, "CDAC_UI_ContextMenu_Player::m_bPlayEntranceAnim");
static_assert(sizeof(CDAC_UI_ContextMenu_Player) == 0x70, "CDAC_UI_ContextMenu_Player size");
