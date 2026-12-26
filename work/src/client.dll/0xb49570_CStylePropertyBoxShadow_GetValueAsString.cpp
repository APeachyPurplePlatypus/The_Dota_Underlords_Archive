// src: RTTI (.?AVCStylePropertyBoxShadow@panorama@@ in client.dll), str "inset " @ 0xccb364, "fill " @ 0xccb36c, " " @ 0xd296f0
// client.dll:0xb49570 CStylePropertyBoxShadow::GetValueAsString (588 B): the shipped code tests the byte at +0x12 for
// "inset " and the byte at +0x11 for "fill " (the shared header names +0x10/+0x11/+0x12 m_bInset/m_bFill/m_bSet),
// then the four lengths each followed by a space, then the colour through FUN_00b325a0.
// Declared on a local ops class because the shared header is frozen.
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, panorama area, no extra flags)

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_style_props2_p20.h"

namespace panorama {

extern void FUN_00b325a0(CStyleBufferString* pOut, CStyleColor color); // src: client.dll:0xb325a0

class CStylePropertyBoxShadowStringOps : public CStylePropertyBoxShadow {
public:
    void GetValueAsString(CStyleBufferString* pOut); // src: client.dll:0xb49570
};

void CStylePropertyBoxShadowStringOps::GetValueAsString(CStyleBufferString* pOut) {
    if (m_bSet) {
        pOut->AppendInline("inset ");
    }
    if (m_bFill) {
        pOut->AppendInline("fill ");
    }
    pOut->AppendLength(m_HorizOffset);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_VertOffset);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_BlurRadius);
    pOut->AppendInline(" ");
    pOut->AppendLength(m_SpreadDistance);
    pOut->AppendInline(" ");
    FUN_00b325a0(pOut, m_Color);
}

} // namespace panorama
