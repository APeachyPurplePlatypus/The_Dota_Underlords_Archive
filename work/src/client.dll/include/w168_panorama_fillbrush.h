#pragma once
// src: str "CUtlLeanVectorFixedGrowableBase<struct panorama::CFillBrushCollection::FillBrush_t,1,short>::EnsureCapacity"
//      (client.dll:0xcc4270), "C:\buildworker\dac_rel_win64\build\src\public\panorama\layout\fillbrush.h",
//      "panorama::CFillBrush::GetStartAndEndPoints" / "GetRadialGradientValues" / "AccessStopColors".
// Read-side declarations for the fill-brush text helpers (client.dll:0xb32640, 0xb32e20).
// The frozen work/include/source2/tier1/utlleanvector.h has only a non-const Base() and no element accessors; the
// shipped brush-list loop (0xb32e20) inlines operator[] const -> Base() const, which an out-of-line-only Base()
// call cannot reproduce, so this header declares the lean vector read accessors itself (same layout as the frozen
// header). Do not include together with tier1/utlleanvector.h or panorama_fillcolor_p17.h.

#include <type_traits>

#include "w162_fmtstr.h"
#include "w168_style_format.h"

template <class T, int N, class I = short>
class CUtlLeanVectorFixedGrowableBase {
public:
    typedef typename std::make_unsigned<I>::type UnsignedI;

    struct RawElem_t {
        union {
            T m_Val;
        };
        RawElem_t() {}
        ~RawElem_t() {}
    };

    CUtlLeanVectorFixedGrowableBase() {}
    ~CUtlLeanVectorFixedGrowableBase() {}

    T* Base() {
        if (m_nAllocated == 0)
            return nullptr;
        return ((UnsignedI)m_nAllocated <= (UnsignedI)N) ? &m_Fixed[0].m_Val : m_pElements;
    }
    const T* Base() const {
        if (m_nAllocated == 0)
            return nullptr;
        return ((UnsignedI)m_nAllocated <= (UnsignedI)N) ? &m_Fixed[0].m_Val : m_pElements;
    }

    I m_nCount;     // +0x00
    I m_nAllocated; // +0x02
    union {
        RawElem_t m_Fixed[N]; // inline storage while m_nAllocated <= N
        T* m_pElements;       // heap storage otherwise
    };
};

template <class B, class T, class I>
class CUtlLeanVectorImpl : public B {
public:
    int Count() const { return this->m_nCount; }
    const T& operator[](int i) const { return this->Base()[i]; }

    T* begin() { return this->Base(); }
    T* end() { return this->Base() + Count(); }
};

template <class T, int N, class I = short>
class CUtlLeanVectorFixedGrowable : public CUtlLeanVectorImpl<CUtlLeanVectorFixedGrowableBase<T, N, I>, T, I> {};

namespace panorama {

struct LinearGradient_t; // gradient payloads (layout in the fill-brush string helper notes, client.dll:0xb32640)
struct RadialGradient_t;

// src: str "panorama::CFillBrush::Purge" (client.dll:0xb3d620); type at +0x00 (0 solid, 1 linear gradient,
//      2 radial gradient, 3 particle system), colour or gradient payload pointer at +0x08.
struct CFillBrush {
    void Purge(); // src: client.dll:0xb3d620

    uint32_t m_eType; // +0x00
    union {
        Color m_Color;                       // solid
        LinearGradient_t* m_pLinearGradient; // linear gradient
        RadialGradient_t* m_pRadialGradient; // radial gradient
    };                                       // +0x08
};
static_assert(sizeof(CFillBrush) == 0x10, "panorama::CFillBrush size");

class CFillBrushCollection {
public:
    struct FillBrush_t { // src: str "panorama::CFillBrushCollection::FillBrush_t" (client.dll:0xcc4270)
        CFillBrush m_Brush; // +0x00
        float m_flOpacity;  // +0x10
    };
    static_assert(sizeof(FillBrush_t) == 0x18, "panorama::CFillBrushCollection::FillBrush_t size");

    class CBrushVector : public CUtlLeanVectorFixedGrowable<FillBrush_t, 1, short> {
    public:
        void RemoveAllElements(); // src: client.dll:0xb4f2f0
        CBrushVector& operator=(const CBrushVector& other); // src: client.dll:0xb4e2b0
    };
    static_assert(sizeof(CBrushVector) == 0x20, "panorama::CFillBrushCollection::CBrushVector size");
};

} // namespace panorama
