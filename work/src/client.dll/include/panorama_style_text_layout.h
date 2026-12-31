#pragma once
// The slots of the panel style and of the text layout that the panel debugger and the text entry use.
// src: call sites in client.dll:0xb87870, 0xb8ac10, 0xb698b0, 0xb6dad0. guess: method names.
#include "../../../include/source2/panorama/iuitextlayout.h"
#include "../../../include/source2/panorama/iuiengine.h"
#include "../../../include/source2/panorama/iuipanelstyle.h"
#include "../../../include/source2/panorama_fillcolor_p17.h"

struct VMatrix;

namespace panorama {

class CPanel2D;
class IImageSourceRef;

const int k_EUILengthFillParentFlow = 4; // name: public SDK uilength.h

// guess: name (public SDK: constructor CUILength(float, EUILengthTypes); the shared struct has no constructors).
inline CUILength MakeFillParentFlow(float flValue) {
    CUILength length;
    length.m_flValue = flValue;
    length.m_eType = k_EUILengthFillParentFlow;
    return length;
}

} // namespace panorama
