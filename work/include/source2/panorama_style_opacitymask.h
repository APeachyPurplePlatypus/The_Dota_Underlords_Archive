#pragma once
// src: RTTI (.?AVCStylePropertyOpacityMask@panorama@@, .?AVCStyleProperty@panorama@@ in client.dll)
//      str "none" @ 0xd1bf00, " " @ 0xd296f0, "%f" @ 0xd78ad0
// Canonical Source 2 panorama::CStylePropertyOpacityMask header (reads panorama_style_border.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama/iuiimagemanager.h"
#include "panorama_style_border.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: tier0.dll!V_stricmp_fast
}

namespace panorama {

struct CStyleImageString {
    char* m_pString; // +0x00

    CStyleImageString() : m_pString(nullptr) {}
    ~CStyleImageString() {
        if (m_pString) {
            Purge();
        }
    }

    void Purge();                                              // src: client.dll:0xaf4d00
    CStyleImageString& operator=(const CStyleImageString& rhs); // src: client.dll:0xbf6490
};
static_assert(sizeof(CStyleImageString) == 0x08, "CStyleImageString size");

extern bool BParseStyleImageUrl(CStyleImageString* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb3be30
extern bool BParseStyleFloat(float* pOut, const char* pszText, const char** ppEnd);                // src: client.dll:0xb3a290

class CStylePropertyOpacityMask : public CStyleProperty {
public:
    IImageSourceRef* m_pImage;     // +0x10
    IImageSourceRef* m_pImageSub1; // +0x18
    IImageSourceRef* m_pImageSub2; // +0x20
    IImageSourceRef* m_pImageSub3; // +0x28
    float m_flOpacity;                     // +0x30
    float m_flOpacitySub1;                 // +0x34
    float m_flOpacitySub2;                 // +0x38
    float m_flOpacitySub3;                 // +0x3c
    CStyleImageString m_strUrl;            // +0x40
    CStyleImageString m_strUrlSub1;        // +0x48
    CStyleImageString m_strUrlSub2;        // +0x50
    CStyleImageString m_strUrlSub3;        // +0x58
    bool m_bDirty;                         // +0x60

    ~CStylePropertyOpacityMask() override;
    void MarkDirtyIfNotDefault();
    void CopyTo(CStylePropertyOpacityMask* pTarget);
    void Interpolate(void* pPanel, const CStylePropertyOpacityMask* pTarget, float flProgress);
    bool BParseSubMask(const char* pszValue, float* pflOpacity, IImageSourceRef** ppImg, CStyleImageString* pUrl);
    void GetValueAsString(CStyleBufferString* pOut);
    void LoadImages(IUIPanel* pPanel); // src: client.dll:0xb432c0 guess: name
};
static_assert(offsetof(CStylePropertyOpacityMask, m_pImage) == 0x10, "CStylePropertyOpacityMask::m_pImage");
static_assert(offsetof(CStylePropertyOpacityMask, m_flOpacity) == 0x30, "CStylePropertyOpacityMask::m_flOpacity");
static_assert(offsetof(CStylePropertyOpacityMask, m_strUrl) == 0x40, "CStylePropertyOpacityMask::m_strUrl");
static_assert(offsetof(CStylePropertyOpacityMask, m_bDirty) == 0x60, "CStylePropertyOpacityMask::m_bDirty");
static_assert(sizeof(CStylePropertyOpacityMask) == 0x68, "CStylePropertyOpacityMask size");

} // namespace panorama
