#pragma once
// src: RTTI (.?AVCStylePropertyFillColor@panorama@@ [vt 0xccd890 -> slot 0 client.dll:0xb4c900],
//            .?AVCStylePropertyBackgroundColor@panorama@@ [vt 0xcc5508 -> slot 0 client.dll:0xb3f0f0]);
//      str "panorama::CFillBrush::Purge" @ client.dll:0xcc3288,
//      str "C:\buildworker\dac_rel_win64\build\src\public\panorama\layout\fillbrush.h" @ client.dll:0xcc32b0,
//      str "CUtlLeanVectorFixedGrowableBase<struct panorama::CFillBrushCollection::FillBrush_t,1,short>::EnsureCapacity" @ client.dll:0xcc4270.
// Phase 17 Track B standalone panorama FillColor / BackgroundColor header
// (reads tier0_memalloc.h, tier1/utlleanvector.h, and panorama_style_border.h 100% read-only;
//  does not redefine CStylePropertyForegroundColor from panorama_style_p16.h).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlleanvector.h"
#include "source2/tier1/utlvector.h"
#include "source2/panorama_style_border.h"

namespace panorama {

class CGradientColorStop; // src: mac552 __PRETTY_FUNCTION__ "const CUtlVector<panorama::CGradientColorStop> &panorama::CFillBrush::AccessStopColors() const"

// guess: member names (public panorama uilength.h form: a value and its unit); 8 bytes each, copied as pairs by
// CFillBrush::GetStartAndEndPoints / GetRadialGradientValues (client.dll:0xb32640).
class CUILength {
public:
    // guess: name. Expanded in client.dll:0x23936b, 0x239392 and 0x16b1bf: the length is read after the vtable of the call that
    // takes it, which a plain member access does not give.
    float GetValue() const { return m_flValue; }

    float m_flValue;
    int32_t m_eType;
};
static_assert(sizeof(CUILength) == 0x08, "panorama::CUILength size");

// Gradient payloads a brush of type 1 / 2 points at. guess: struct and member names; the stop-colour vectors sit at
// +0x20 / +0x30 (CFillBrush::AccessStopColors client.dll:0xbaf490), behind four / six lengths
// (mac552 "void panorama::CFillBrush::GetStartAndEndPoints(CUILength &, CUILength &, CUILength &, CUILength &) const").
struct LinearGradient_t {
    CUILength m_StartX, m_StartY, m_EndX, m_EndY;      // +0x00..+0x20
    CUtlVector<CGradientColorStop> m_vecStopColors;    // +0x20
};
struct RadialGradient_t {
    CUILength m_CenterX, m_CenterY, m_OffsetX, m_OffsetY, m_RadiusX, m_RadiusY; // +0x00..+0x30
    CUtlVector<CGradientColorStop> m_vecStopColors;                             // +0x30
};

// src: str "panorama::CFillBrush::Purge" (fillbrush.h:0x31e, client.dll:0xb3d620)
struct CFillBrush {
    // guess: enumerator names (0 solid colour, 1 linear gradient, 2 radial gradient, 3 particle system)
    enum EFillType { k_EFillTypeSolid = 0, k_EFillTypeLinearGradient = 1, k_EFillTypeRadialGradient = 2, k_EFillTypeParticleSystem = 3 };

    uint32_t m_eType;     // +0x00
    uint32_t m_nReserved; // +0x04
    union {
        uint64_t m_pGradient;
        uint32_t m_nColor;
        CStyleColor m_Color;
        LinearGradient_t* m_pLinearGradient;
        RadialGradient_t* m_pRadialGradient;
    };                    // +0x08

    const CUtlVector<CGradientColorStop>& AccessStopColors() const; // src: client.dll:0xbaf490 str "panorama::CFillBrush::AccessStopColors"

    CFillBrush() : m_eType(0), m_nColor(0) {}
    ~CFillBrush() { Purge(); }
    void Purge(); // src: client.dll:0xb3d620
};
static_assert(sizeof(CFillBrush) == 0x10, "panorama::CFillBrush size");

// src: str "panorama::CFillBrushCollection::FillBrush_t" (client.dll:0xcc4270)
class CFillBrushCollection {
public:
    struct FillBrush_t {
        CFillBrush m_Brush;   // +0x00..+0x10
        float m_flOpacity;    // +0x10
        uint32_t m_nReserved; // +0x14
    };
    static_assert(sizeof(FillBrush_t) == 0x18, "panorama::CFillBrushCollection::FillBrush_t size");

    // src: client.dll:0xb4c900, 0xb3f0f0 (the destructor inlined in the CStylePropertyFillColor / BackgroundColor
    //      destructors), 0xb4c810 (RemoveAll: elements destroyed, count cleared, storage kept)
    class CBrushVector : public CUtlLeanVectorFixedGrowable<FillBrush_t, 1, short> {};
    static_assert(sizeof(CBrushVector) == 0x20, "panorama::CFillBrushCollection::CBrushVector size");
};

// guess: name. Appends the brushes parsed from a comma separated list ("gradient( ... )", colours) to the vector and
//        scales their opacity (src: client.dll:0xb386f0; its third argument's type is not known, both users pass zero).
bool BParseFillBrushList(CFillBrushCollection::CBrushVector* pBrushes, const char* pchString, const char* pchUnknown, float flOpacity);

// src: RTTI (.?AVCStylePropertyFillColor@panorama@@, vt client.dll:0xccd890, slot 0 client.dll:0xb4c900, 215 B, 5ch)
class CStylePropertyFillColor : public CStyleProperty {
public:
    CStylePropertyFillColor();
    explicit CStylePropertyFillColor(CStyleSymbol eSym);
    // forceinline: shipped deleting dtors inline ~CStylePropertyFillColor (client.dll:0xb4c900, 0xb3f0f0)
    __forceinline ~CStylePropertyFillColor() override {}

    bool BSetFromString(CStyleSymbol symParsedName, const char* pchString); // slot 6: client.dll:0xb4c810 (public panorama name)

    CFillBrushCollection::CBrushVector m_Brushes; // +0x10..+0x30
};
static_assert(offsetof(CStylePropertyFillColor, m_Brushes) == 0x10, "CStylePropertyFillColor::m_Brushes offset");
static_assert(sizeof(CStylePropertyFillColor) == 0x30, "CStylePropertyFillColor size");

// src: RTTI (.?AVCStylePropertyBackgroundColor@panorama@@, vt client.dll:0xcc5508, slot 0 client.dll:0xb3f0f0, 215 B, 5ch)
class CStylePropertyBackgroundColor : public CStylePropertyFillColor {
public:
    CStylePropertyBackgroundColor();
    explicit CStylePropertyBackgroundColor(CStyleSymbol eSym);

    float m_flOpacity; // +0x30
};
static_assert(offsetof(CStylePropertyBackgroundColor, m_flOpacity) == 0x30, "CStylePropertyBackgroundColor::m_flOpacity offset");
static_assert(sizeof(CStylePropertyBackgroundColor) == 0x38, "CStylePropertyBackgroundColor size");

} // namespace panorama
