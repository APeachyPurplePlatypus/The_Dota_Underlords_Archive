#pragma once
// panorama::IUIPanelStyle, returned by IUIPanel::AccessIUIStyle. Partial: only the slots with known callers have names.
// src: call sites in client.dll:0xb87870, 0xb8ac10, 0xb698b0, 0xb6dad0, 0xb10ba0, 0x1a2160. guess: method names.
#include <stddef.h>
#include "iuiengine.h"
#include "panorama_types.h"
#include "../panorama_fillcolor_p17.h"
#include "../panorama_style_border.h"
#include "../tier1/utlvector.h"

struct VMatrix;

namespace panorama {
struct PanelVec3_t;

class IImageSourceRef;
struct TransitionProperties_t; // transition_properties.h

// guess: names. One layer of a "background-image" style. Partial: only the image is known (client.dll:0xaf7730).
class CBackgroundImageLayer {
public:
    uint8_t m_Opaque00[0x48]; // +0x00..+0x48 // RULE-EXCEPTION: filler-member, opaque layer state before the image (+0x48)
    IImageSourceRef* m_pImage;   // +0x48
};
static_assert(offsetof(CBackgroundImageLayer, m_pImage) == 0x48, "CBackgroundImageLayer::m_pImage");

class IUIPanelStyle {
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0;
    virtual bool HasProperty(CStyleSymbol symProperty) = 0; // slot 2 (+0x10) client.dll:0xaf7763
    // slots 3, 5, 6: public SDK panel2d.h names; client.dll:0x21a5e0, 0x65cae0 and 0xb863d0. guess: the suffix of slot 6
    virtual void GetPosition(CUILength* pX, CUILength* pY, CUILength* pZ, bool bIncludeUIScaleFactor) = 0;
    virtual void Slot4() = 0;
    virtual void SetPosition(CUILength x, CUILength y, CUILength z, bool bPreScaledByUIScaleFactor) = 0;
    virtual void SetPositionWithoutTransition(CUILength x, CUILength y, CUILength z, bool bPreScaledByUIScaleFactor) = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0;
    virtual void GetPerspective(float* pflPerspective) = 0; // slot 11 (+0x58) guess: name (the percent basis of z, client.dll:0xb45e10)
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0;
    virtual void GetMouseTransform(VMatrix* pMatrix) = 0; // slot 19 (+0x98) client.dll:0xafc101
    virtual void Slot20() = 0;
    virtual void GetOpacity(float* pflOpacity) = 0; // slot 21 (+0xa8) guess: name (compared with 0.1 at client.dll:0x1d20bc)
    virtual void SetOpacity(float flOpacity) = 0;   // slot 22 (+0xb0) client.dll:0xafef40
    virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0;
    virtual void SetRotation(float flDegrees) = 0; // src: guess - slot 26, client.dll:0x2190b0 positions XP dividers around a circle
    virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void GetOpacityMaskImage(IImageSourceRef** ppImage, float* pflOpacity) = 0; // slot 40 (+0x140) client.dll:0xaf75a3
    virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    // slot 53 (+0x1a8) client.dll:0xb8ac6a
    virtual void GetFont(const char** ppchFont, float* pflSize, EFontStyle* peStyle, EFontWeight* peWeight, EFontStretch* peStretch) = 0;
    virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void GetLineHeight(float* pflLineHeight) = 0;  // slot 56 (+0x1c0)
    virtual void GetTextAlign(ETextAlign* peAlign) = 0;    // slot 57 (+0x1c8)
    virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void GetTextTransform(char* peTransform) = 0;  // slot 60 (+0x1e0) guess: name; client.dll:0xb13120
    virtual void GetLetterSpacing(int* pnSpacing) = 0;     // slot 61 (+0x1e8)
    virtual void Slot62() = 0;
    virtual void GetWidth(CUILength* pWidth) = 0;          // slot 63 (+0x1f8) client.dll:0xb03809
    virtual void SetWidth(CUILength width) = 0;            // slot 64 (+0x200)
    virtual void Slot65() = 0;
    virtual void GetHeight(CUILength* pHeight) = 0;        // slot 66 (+0x210) client.dll:0x1a2232 (next to SetHeight)
    virtual void SetHeight(CUILength height) = 0;          // slot 67 (+0x218) client.dll:0xb04856
    virtual void Slot68() = 0;
    virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0; virtual void Slot72() = 0;
    virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0; virtual void Slot76() = 0;
    virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0; virtual void Slot80() = 0;
    virtual void SetScale(const PanelVec3_t& scale) = 0; // slot 81, src: guess - narrow window adjustment at client.dll:0x943e4e
    virtual void Slot82() = 0; virtual void Slot83() = 0; virtual void Slot84() = 0;
    virtual void SetVisible(bool bVisible) = 0; // src: guess - slot 85, client.dll:0x2190b0 hides excess XP dividers
    virtual void GetFlowChildren(uint8_t* peFlow) = 0;     // slot 86 (+0x2b0) client.dll:0xb1b6d5 guess: name
    virtual void Slot87() = 0; virtual void Slot88() = 0;
    virtual void GetTextWrap(bool* pbWrap) = 0;            // slot 89 (+0x2c8)
    virtual void GetTextOverflow(uint8_t* peOverflow) = 0; // slot 90 (+0x2d0)
    virtual void GetPaddingAndBorder(float flWidth, float flHeight, bool bIncludeMargin, float* pflLeft, float* pflTop, float* pflRight,
                                     float* pflBottom) = 0; // slot 91 (+0x2d8)
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0;
    virtual void GetMargin(CUILength* pLeft, CUILength* pTop, CUILength* pRight, CUILength* pBottom) = 0; // slot 95 (+0x2f8) client.dll:0xb18b27
    virtual void Slot96() = 0;
    virtual CUtlVector<CBackgroundImageLayer*>* GetBackgroundImageLayers() = 0; // slot 97 (+0x308) client.dll:0xaf777e
    virtual void Slot98() = 0; virtual void Slot99() = 0; virtual void Slot100() = 0; virtual void Slot101() = 0;
    virtual void Slot102() = 0; virtual void Slot103() = 0; virtual void Slot104() = 0; virtual void Slot105() = 0;
    virtual void Slot106() = 0;
    virtual bool GetContextMenuPosition(uint8_t* pOrder) = 0; // slot 107 (+0x358) client.dll:0xb659eb; guess: name
    virtual void Slot108() = 0;
    virtual bool GetContextMenuArrowPosition(CUILength* pX, CUILength* pY) = 0; // slot 109 (+0x368) client.dll:0xb65a01; guess: name
    virtual void Slot110() = 0;
    virtual bool GetContextMenuBodyPosition(CUILength* pX, CUILength* pY) = 0; // slot 111 (+0x378) client.dll:0xb65a17; guess: name
    // slot 112 (+0x380) client.dll:0xb65eb1: the style "clip: radial( x y, start, angle )". guess: names
    virtual void SetClipRadial(bool bUnk, const CUILength& centerX, const CUILength& centerY, float flStartAngle, float flAngle) = 0;
    virtual void Slot113() = 0; virtual void Slot114() = 0; virtual void Slot115() = 0; virtual void Slot116() = 0;
    virtual void Slot117() = 0; virtual void Slot118() = 0; virtual void Slot119() = 0; virtual void Slot120() = 0;
    virtual bool BIsVisibilityCollapsed() = 0; // slot 121 (+0x3c8) client.dll:0x077850 guess: name
    virtual void Slot122() = 0; virtual void Slot123() = 0; virtual void Slot124() = 0;
    virtual const TransitionProperties_t* GetTransitionProperties(CStyleSymbol symProperty) = 0; // slot 125 (+0x3e8) client.dll:0xbab590
    virtual void Slot126() = 0; virtual void Slot127() = 0;
    virtual bool BHasOwnProperty(CStyleSymbol symProperty) = 0; // slot 128 (+0x400) client.dll:0xaf63a0 guess: name
    virtual void ClearProperty(CStyleSymbol symProperty) = 0;   // slot 129 (+0x408) client.dll:0xaf63a0 guess: name
    // src: guess - slot 130 (+0x410), client.dll:0xba09d7 applies this to the position property before reading its current value.
    virtual void FinishPropertyTransition(CStyleSymbol property, bool bImmediate) = 0;
};

} // namespace panorama
