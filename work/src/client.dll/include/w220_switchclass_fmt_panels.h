#pragma once
// src: RTTI .?AVCDAC_UI_UnderlordConfig@@ (constructor client.dll 0x229520, "dac_ui_underlord_config.xml"),
//      .?AVCDAC_DB_Page_Loadout@@ (constructor client.dll 0x0cba30, "dac_db_page_loadout.xml")
// Panel handlers that switch a class slot to a formatted class name. They call the panorama CPanel2D
// inline SwitchClass forwarder (arguments are evaluated before m_pPanel is read) with a CFmtStr
// temporary (the buffer address comes from the constructor's return value). The panel interface and
// its SwitchClass slot 160 (+0x500) come from the frozen client_panorama_switchclass_handlers.h; CFmtStr
// from w162_fmtstr.h. Only m_pPanel is declared; handler names are unknown: FUN_<rva>.
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/client_panorama_switchclass_handlers.h"
#include "w162_fmtstr.h"

class CDAC_UI_UnderlordConfig {
public:
    virtual ~CDAC_UI_UnderlordConfig();

    // CPanel2D::SwitchClass (inline forwarder of the panorama base class)
    void SwitchClass(const char* pszAttribute, const char* pszClass) { m_pPanel->SwitchClass(pszAttribute, pszClass); }

    IPanoramaSwitchClassStringPanel* m_pPanel; // +0x08 (CPanel2D::m_pPanel)

    bool FUN_0022a4e0(int nTab); // src: str "TabSelected%d", "TabSelected"
};
static_assert(offsetof(CDAC_UI_UnderlordConfig, m_pPanel) == 0x08, "CDAC_UI_UnderlordConfig::m_pPanel offset");

class CDAC_DB_Page_Loadout {
public:
    virtual ~CDAC_DB_Page_Loadout();

    // CPanel2D::SwitchClass (inline forwarder of the panorama base class)
    void SwitchClass(const char* pszAttribute, const char* pszClass) { m_pPanel->SwitchClass(pszAttribute, pszClass); }

    IPanoramaSwitchClassStringPanel* m_pPanel; // +0x08 (CPanel2D::m_pPanel)

    bool FUN_000ccdf0(const char* pszCategory); // src: str "Show%s", "CurrentCategory"
};
static_assert(offsetof(CDAC_DB_Page_Loadout, m_pPanel) == 0x08, "CDAC_DB_Page_Loadout::m_pPanel offset");
