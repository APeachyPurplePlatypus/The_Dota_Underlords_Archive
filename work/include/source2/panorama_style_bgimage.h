#pragma once
// src: RTTI (.?AVCStylePropertyBackgroundImage@panorama@@, .?AVCStyleProperty@panorama@@ in client.dll)
//      str ", " @ 0xd4b124
// Canonical Source 2 panorama::CStylePropertyBackgroundImage header
// (reads panorama_style_border.h & tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "panorama_style_border.h"
#include "tier1/smartptr.h"
#include "tier0_memalloc.h"
#include "tier1/utlvector.h"

namespace panorama {

class IUIPanel;
class IImageSourceRef;
class CPanoramaVideoPlayer;

struct CBackgroundImageUrl {
    const char* m_pString; // +0x00

    const char* Get() const { return m_pString ? m_pString : ""; }
    bool operator==(const CBackgroundImageUrl& other) const; // src: client.dll:0xbf6610
    void CopyFrom(const CBackgroundImageUrl& other);         // src: client.dll:0xbf6490 guess: name
    void Set(const char* pszUrl);                            // src: client.dll:0xbf6550
    void Purge();                                            // src: client.dll:0xbf6cc0
};
static_assert(sizeof(CBackgroundImageUrl) == 0x08, "CBackgroundImageUrl size");

struct CBackgroundImagePosition {
    uint8_t m_ePosXOrigin; // +0x00 (+0x0c in layer)
    CStyleLength m_PosX;   // +0x04 (+0x10 in layer)
    uint8_t m_ePosYOrigin; // +0x0c (+0x18 in layer)
    CStyleLength m_PosY;   // +0x10 (+0x1c in layer)

    CBackgroundImagePosition(); // src: client.dll:0xb53910
    bool BParse(const char* pszText, const char** ppEnd); // src: client.dll:0xb33c60 guess: name
    bool BIsSet() const {
        return m_ePosXOrigin != 0 && m_PosX.m_eUnits != 0 && m_ePosYOrigin != 0 && m_PosY.m_eUnits != 0;
    }
};
static_assert(sizeof(CBackgroundImagePosition) == 0x18, "CBackgroundImagePosition size");

struct CBackgroundImageRepeat {
    uint8_t m_eX; // +0x00 (+0x38 in layer)
    uint8_t m_eY; // +0x01 (+0x39 in layer)

    bool BParse(const char* pszText, const char** ppEnd); // src: client.dll:0xb341a0 guess: name
    bool BIsSet() const { return m_eX != 0 && m_eY != 0; }
};
static_assert(sizeof(CBackgroundImageRepeat) == 0x02, "CBackgroundImageRepeat size");

extern CStyleSymbol g_SymBackgroundImage;    // src: client.dll:0x1122b0a
extern CStyleSymbol g_SymBackgroundPosition; // src: client.dll:0x1122b09
extern CStyleSymbol g_SymBackgroundSize;     // src: client.dll:0x11228c7
extern CStyleSymbol g_SymBackgroundRepeat;   // src: client.dll:0x1122586
extern bool BSkipStyleComma(const char* pchText, const char** ppchEnd); // src: client.dll:0xb3c810

struct CBackgroundImageLayer {
    CBackgroundImageUrl m_strUrl;        // +0x00..+0x08
    int32_t m_nLoadState;                // +0x08
    CBackgroundImagePosition m_Position; // +0x0c..+0x24
    uint8_t m_bSizeCoverOrContain;       // +0x24 (0=explicit, 1=contain, 2=cover)
    CStyleLength m_Width;                // +0x28..+0x30
    CStyleLength m_Height;               // +0x30..+0x38
    CBackgroundImageRepeat m_Repeat;     // +0x38..+0x3a
    float m_flOpacity;                   // +0x3c
    bool m_bPendingRemoval;              // +0x40
    mutable IImageSourceRef* m_pImage;
    mutable CSmartPtr<CPanoramaVideoPlayer> m_pVideoPlayer;

    CBackgroundImageLayer();                         // src: client.dll:0xb538c0
    ~CBackgroundImageLayer();                        // src: client.dll:0xb53930
    CBackgroundImageLayer& operator=(const CBackgroundImageLayer& other); // src: client.dll:0xb54040 (the image is not copied)
    void MergeInto(CBackgroundImageLayer* pTarget) const; // src: client.dll:0xb53c60 guess: name, as of the property
    void ApplyIfUrl(IUIPanel* pPanel) const;              // src: client.dll:0xb53d00 guess: name
    void ApplyUrlHelper(IUIPanel* pPanel) const;          // src: client.dll:0xb53da0 guess: name
    float GetFadeOpacity(float flProgress) const;    // src: client.dll:0xb53c40 guess: name

    // src: expanded in client.dll:0xb42a40, 0xb41320, 0xb41820; the fade state does not count.
    bool operator==(const CBackgroundImageLayer& other) const {
        return m_nLoadState == other.m_nLoadState && m_strUrl == other.m_strUrl &&
               m_Position.m_ePosXOrigin == other.m_Position.m_ePosXOrigin &&
               m_Position.m_PosX.m_flValue == other.m_Position.m_PosX.m_flValue &&
               m_Position.m_PosX.m_eUnits == other.m_Position.m_PosX.m_eUnits &&
               m_Position.m_ePosYOrigin == other.m_Position.m_ePosYOrigin &&
               m_Position.m_PosY.m_flValue == other.m_Position.m_PosY.m_flValue &&
               m_Position.m_PosY.m_eUnits == other.m_Position.m_PosY.m_eUnits &&
               m_Width.m_flValue == other.m_Width.m_flValue && m_Width.m_eUnits == other.m_Width.m_eUnits &&
               m_Height.m_flValue == other.m_Height.m_flValue && m_Height.m_eUnits == other.m_Height.m_eUnits &&
               m_Repeat.m_eX == other.m_Repeat.m_eX && m_Repeat.m_eY == other.m_Repeat.m_eY &&
               m_bSizeCoverOrContain == other.m_bSizeCoverOrContain;
    }
    void GetValueAsString(CStyleBufferString* pOut);
    void GetValueAsString(CFmtStrN<1024, false>* pOut) const; // src: client.dll:0xb541a0
};
static_assert(offsetof(CBackgroundImageLayer, m_Position) == 0x0c, "CBackgroundImageLayer::m_Position");
static_assert(offsetof(CBackgroundImageLayer, m_bSizeCoverOrContain) == 0x24, "CBackgroundImageLayer::m_bSizeCoverOrContain");
static_assert(offsetof(CBackgroundImageLayer, m_Width) == 0x28, "CBackgroundImageLayer::m_Width");
static_assert(offsetof(CBackgroundImageLayer, m_Height) == 0x30, "CBackgroundImageLayer::m_Height");
static_assert(offsetof(CBackgroundImageLayer, m_Repeat) == 0x38, "CBackgroundImageLayer::m_Repeat");
static_assert(offsetof(CBackgroundImageLayer, m_flOpacity) == 0x3c, "CBackgroundImageLayer::m_flOpacity");
static_assert(offsetof(CBackgroundImageLayer, m_bPendingRemoval) == 0x40, "CBackgroundImageLayer::m_bPendingRemoval");
static_assert(offsetof(CBackgroundImageLayer, m_pImage) == 0x48, "background image");
static_assert(offsetof(CBackgroundImageLayer, m_pVideoPlayer) == 0x50, "background video");
static_assert(sizeof(CBackgroundImageLayer) == 0x58, "CBackgroundImageLayer size");

class CStylePropertyBackgroundImage : public CStyleProperty {
public:
    CUtlVector<CBackgroundImageLayer*> m_vecLayers; // +0x10..+0x28

    CStylePropertyBackgroundImage() {}
    ~CStylePropertyBackgroundImage() override;
    CStylePropertyBackgroundImage(const CStylePropertyBackgroundImage& other); // src: client.dll:0xb4dd70
    void MergeInto(CStylePropertyBackgroundImage* pTarget) const; // src: client.dll:0xb41140 (slot 1) guess: name

    void Interpolate(IUIPanel* pPanel, const CStyleProperty* pTargetProperty, float flProgress); // src: client.dll:0xb41320 (slot 3)
    void MergeForTransition(const CStyleProperty* pSourceProperty); // src: client.dll:0xb41820 (slot 4) guess: name
    bool BSetFromString(CStyleSymbol symParsedName, const char* pchString) override; // src: client.dll:0xb41dd0 (slot 6)
    void AddLayer(); // src: client.dll:0xb4e3d0 guess: name
    void ClearPendingRemovals();
    void GetValueAsString(CStyleBufferString* pOut);
};
static_assert(offsetof(CStylePropertyBackgroundImage, m_vecLayers) == 0x10, "CStylePropertyBackgroundImage::m_vecLayers");
static_assert(sizeof(CStylePropertyBackgroundImage) == 0x28, "CStylePropertyBackgroundImage size");

} // namespace panorama
