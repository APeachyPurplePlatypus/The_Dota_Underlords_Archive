// src: str "none", ",\n" (client.dll:0xb32e20); CFillBrushCollection::FillBrush_t from str client.dll:0xcc4270
// guess: appends a fill-brush collection as style text, "none" when empty, brushes separated by ",\n" (name
// unknown; the fill/background colour properties' string method hands it their brush vector). Each brush goes
// through the fill-brush helper client.dll:0xb32640.
// Lean vector element access through operator[] const -> Base() const (own read accessors in
// w168_panorama_fillbrush.h; the frozen tier1/utlleanvector.h lacks them).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w168_panorama_fillbrush.h"

namespace panorama {

extern void FUN_00b32640(CFmtStr1024* pOut, const CFillBrush& brush); // src: client.dll:0xb32640

void FUN_00b32e20(CFmtStr1024* pOut, const CFillBrushCollection::CBrushVector& vecBrushes) {
    if (vecBrushes.Count() == 0) {
        pOut->Append("none");
        return;
    }
    for (int i = 0; i < vecBrushes.Count(); ++i) {
        if (i > 0)
            pOut->Append(",\n");
        FUN_00b32640(pOut, vecBrushes[i].m_Brush);
    }
}

} // namespace panorama
