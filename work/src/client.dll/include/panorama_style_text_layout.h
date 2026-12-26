#pragma once
// The slots of the panel style and of the text layout that the panel debugger and the text entry use.
// src: call sites in client.dll:0xb87870, 0xb8ac10, 0xb698b0, 0xb6dad0. guess: method names.
#include "../../../include/source2/mathlib_types.h"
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

// src: call sites in client.dll:0xb8ac10, 0xb6dad0. guess: method names.
class IUITextLayout {
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0;
    virtual void GetSize(float* pflWidth, float* pflHeight) = 0; // slot 11 (+0x58)
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0;
    // slot 15 (+0x78): the character at a point; pbTrailing when the point is on its far half
    virtual void HitTestPoint(const Vector2D& point, uint32_t* pnIndex, bool* pbTrailing, bool* pbInside) = 0;
};

} // namespace panorama
