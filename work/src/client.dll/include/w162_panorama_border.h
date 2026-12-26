#pragma once
// src: RTTI (.?AVCStylePropertyBorder@panorama@@ in client.dll); layout as asserted in the frozen
//      work/include/source2/panorama_style_border.h, whose CStylePropertyBorder carries only the parse methods.
// Own full declaration of panorama::CStylePropertyBorder with its string method; the frozen class is renamed
// on include so this one can carry the extra member (same layout, same base).
// The style string buffer is tier1 CFmtStr1024 (vtable, bool, char[1024] at +0x09, length at +0x40c): its inline
// Append must be the tier1 body (w162_fmtstr.h); the frozen CStyleBufferString::AppendInline gives other
// register allocation.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#define CStylePropertyBorder CStylePropertyBorderFrozenDecl
#include "../../../include/source2/panorama_style_border.h"
#undef CStylePropertyBorder

#include "w162_fmtstr.h"

namespace panorama {

// Style value -> text helpers (names unknown).
extern void FUN_00b337d0(CFmtStr1024* pOut, const CStyleLength& len); // src: client.dll:0xb337d0
extern void FUN_00b325a0(CFmtStr1024* pOut, CStyleColor color);       // src: client.dll:0xb325a0

class CStylePropertyBorder : public CStyleProperty {
public:
    uint8_t m_eBorderStyle[4];    // +0x10..+0x14 (0=none, 1=solid)
    CStyleLength m_Width[4];      // +0x14..+0x34
    bool m_bHasColor[4];          // +0x34..+0x38
    CStyleColor m_Color[4];       // +0x38..+0x48

    void GetValueAsString(CFmtStr1024* pOut) const; // vtable slot 7, src: client.dll:0xb3fc60
};
static_assert(offsetof(CStylePropertyBorder, m_eBorderStyle) == 0x10, "CStylePropertyBorder::m_eBorderStyle");
static_assert(offsetof(CStylePropertyBorder, m_Width) == 0x14, "CStylePropertyBorder::m_Width");
static_assert(offsetof(CStylePropertyBorder, m_bHasColor) == 0x34, "CStylePropertyBorder::m_bHasColor");
static_assert(offsetof(CStylePropertyBorder, m_Color) == 0x38, "CStylePropertyBorder::m_Color");

} // namespace panorama
