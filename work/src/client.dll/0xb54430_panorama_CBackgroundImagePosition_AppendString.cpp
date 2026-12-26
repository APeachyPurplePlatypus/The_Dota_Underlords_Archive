// src: str " " (client.dll:0xb54430); keyword lookups client.dll:0xb3d450 (x origin) / 0xb3d540 (y origin)
// guess: appends a background-position value "[x-origin] [x] [y-origin] [y]" (name unknown; called by
// CBackgroundImageLayer::GetValueAsString, client.dll:0xb541a0). Parts that are unset are skipped; a space goes
// before every part once the buffer has grown past its starting length.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w162_panorama_style_strings.h"

namespace panorama {

// Background position origin keywords (names unknown).
extern const char* FUN_00b3d450(uint8_t eOrigin); // src: client.dll:0xb3d450
extern const char* FUN_00b3d540(uint8_t eOrigin); // src: client.dll:0xb3d540

void FUN_00b54430(const CBackgroundImagePosition* pPosition, CFmtStr1024* pOut) {
    const int nStartLength = pOut->Length();
    if (pPosition->m_ePosXOrigin != 0)
        pOut->Append(FUN_00b3d450(pPosition->m_ePosXOrigin));
    if (pPosition->m_PosX.m_eUnits != 0) {
        if (pOut->Length() != nStartLength)
            pOut->Append(" ");
        FUN_00b337d0(pOut, pPosition->m_PosX);
    }
    if (pPosition->m_ePosYOrigin != 0) {
        if (pOut->Length() != nStartLength)
            pOut->Append(" ");
        pOut->Append(FUN_00b3d540(pPosition->m_ePosYOrigin));
    }
    if (pPosition->m_PosY.m_eUnits != 0) {
        if (pOut->Length() != nStartLength)
            pOut->Append(" ");
        FUN_00b337d0(pOut, pPosition->m_PosY);
    }
}

} // namespace panorama
