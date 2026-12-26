#pragma once
// src: RTTI (.?AVCUI_TooltipContents@@, .?AVCPanel2D@panorama@@ in client.dll:0x945b70)
//      str "ontooltiploaded" @ 0xebe388, "onshowtooltip" @ 0xebe378, "onhidetooltip" @ 0xebe398
// Canonical Source 2 CUI_TooltipContents header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

class CUITooltipContentsBase : public panorama::CPanel2D {
public:
    bool BHasEventPropertyBase(panorama::CPanoramaSymbol symName); // src: client.dll:0x074440
};

class CUI_TooltipContents : public CUITooltipContentsBase {
public:
    bool BHasEventProperty(panorama::CPanoramaSymbol symName); // src: client.dll:0x945b70
};
