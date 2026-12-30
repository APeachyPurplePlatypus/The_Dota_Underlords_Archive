// src: RTTI (.?AVCDebugPanelStyle@panorama@@, vtable client.dll:0xcd6f90, dtor client.dll:0xb91cd0, 186 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: event handler and symbol names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/debug_panel_style.h"

namespace panorama {

CDebugPanelStyle* CreateDebugPanelStyle(CPanel2D* pParent, const char* pchID) {
    return new CDebugPanelStyle(pParent, pchID);
}

} // namespace panorama
