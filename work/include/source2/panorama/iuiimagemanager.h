#pragma once
// panorama::IImageSourceRef and panorama::IUIImageManager (IUIPanel slot 229), moved here from panorama_panel2d.h so that the style
// properties can use them without the widgets. src: client.dll:0xb08150, 0xb08490, 0xb0835b, 0xb08f50, 0xb432c0.
#include <stddef.h>
#include <stdint.h>

#include "../tier1/utlstring.h"

class CUtlBuffer; // tier1/utlbuffer.h

namespace panorama {

class IUIPanel;

class IImageSourceRef {
public:
    virtual void v00();
    virtual bool IsValid(); // slot 1 (+0x08) guess: name; client.dll:0xb076c0 shows the source only when it is true
    virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void AddRef();  // slot 10 (+0x50)
    virtual void Release(); // slot 11 (+0x58)
};

struct ImageCropRect_t {
    float m_flValues[11]; // +0x00..+0x2c
    int32_t m_nUnk2c;     // +0x2c the only member a new image description sets (client.dll:0xb0833f). guess: type
};
static_assert(sizeof(ImageCropRect_t) == 0x30, "ImageCropRect_t size");

// The image a CImagePanel shows. src: client.dll:0x91170 builds one on the stack for 0xb09070. guess: names.
struct ImageSourceDesc_t {
    CUtlString m_strSource;     // +0x00
    int32_t m_nTexWidth;        // +0x08
    int32_t m_nTexHeight;       // +0x0c
    int32_t m_nSubRectX;        // +0x10
    int32_t m_nSubRectY;        // +0x14
    float m_flScale;            // +0x18 window scale the image was made for (client.dll:0xb08490), -1 for none
    ImageCropRect_t m_CropRect; // +0x1c..+0x4c
    bool m_bHasCropRect;        // +0x4c

    ImageSourceDesc_t() {
        m_nTexWidth = -1;
        m_nTexHeight = -1;
        m_bHasCropRect = false;
        m_CropRect.m_nUnk2c = 0;
        m_nSubRectX = -1;
        m_nSubRectY = -1;
        m_flScale = -1.0f;
    }
};
static_assert(sizeof(ImageSourceDesc_t) == 0x50, "ImageSourceDesc_t size");

// (IUIPanel slot 229). guess: names; the last slots are not mapped
class IUIImageManager {
public:
    virtual IImageSourceRef* LoadImageFromURL(const IUIPanel* pPanel, const char* pchDefault, const char* pchSource, bool bUnk4, int eFormat,
                                              const ImageSourceDesc_t& image) = 0; // slot 0 client.dll:0xb0835b
    virtual void v01() = 0;
    virtual IImageSourceRef* LoadImageFromMemory(const IUIPanel* pPanel, const char* pchDefault, const CUtlBuffer& buf, int nWidth, int nHeight,
                                                 int eFormat, const ImageSourceDesc_t& image) = 0; // slot 2 (+0x10) client.dll:0xb08f50

    // guess: inline form without a description of the image, expanded in client.dll:0xb08150.
    IImageSourceRef* LoadImageFromURL(const IUIPanel* pPanel, const char* pchDefault, const char* pchSource, bool bUnk4, int eFormat) {
        ImageSourceDesc_t image;
        image.m_bHasCropRect = true;
        return LoadImageFromURL(pPanel, pchDefault, pchSource, bUnk4, eFormat, image);
    }
};

} // namespace panorama
