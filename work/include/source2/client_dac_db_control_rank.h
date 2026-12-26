#pragma once
// src: RTTI (.?AVCDAC_DB_Control_Rank@@, .?AVCPanel2D@panorama@@ in client.dll:0x09e5c0)
//      str "noheader" @ 0xd11218
// Canonical Source 2 CDAC_DB_Control_Rank header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

class CDacRankControlPanelBase : public panorama::CPanel2D {
public:
    bool BSetPropertyBase(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0xaf6260
};

class CDAC_DB_Control_Rank : public CDacRankControlPanelBase {
public:
    bool m_bNoHeader; // +0x20

    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x09e5c0
    bool OnEventDataUpdated(class EventID_t nEventID); // src: client.dll:0x9e9c0 event "DACEventDataUpdated"
};
static_assert(offsetof(CDAC_DB_Control_Rank, m_bNoHeader) == 0x20, "CDAC_DB_Control_Rank::m_bNoHeader");
