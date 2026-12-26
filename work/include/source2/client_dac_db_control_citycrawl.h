#pragma once
// src: RTTI (.?AVCDAC_DB_Control_CityCrawl@@, .?AVCPanel2D@panorama@@ in client.dll:0x09c460)
//      str "localplayer" @ 0xd10dc0
// Canonical Source 2 CDAC_DB_Control_CityCrawl header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

class CDacCityCrawlPanelBase : public panorama::CPanel2D {
public:
    bool BSetPropertyBase(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0xaf6260
};

class CDAC_DB_Control_CityCrawl : public CDacCityCrawlPanelBase {
public:
    void SetLocalPlayer(); // src: client.dll:0x09c520
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x09c460
};
