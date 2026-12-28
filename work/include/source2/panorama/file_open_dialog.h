#pragma once
// panorama::CFileOpenDialog (panorama.lib inside client.dll).
// src: RTTI .?AVCFileOpenDialog@panorama@@ (vtable client.dll:0xcdcc20; ctor 0xbb4330, sizeof 0x4e0 from 0xb80ffc).
#include "panel2d.h"

namespace panorama {

class CFileOpenDialog : public CPanel2D {
public:
    CFileOpenDialog(IUIWindow* pParent, const char* pchPanelID, int32_t nMode); // src: client.dll:0xbb4330
    void AddFilter(const char* pchPattern, const char* pchLabel, bool bDefault, const char* pchExtra); // src: client.dll:0xbb46b0; guess: name

    uint8_t m_Opaque20[0x4c0]; // +0x20..+0x4e0 // RULE-EXCEPTION: filler-member, opaque CFileOpenDialog body (sizeof 0x4e0)
};
static_assert(sizeof(CFileOpenDialog) == 0x4e0, "CFileOpenDialog size");

} // namespace panorama
