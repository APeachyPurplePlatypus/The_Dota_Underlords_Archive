// src: str "UNKNOWN", "RGBA8888", "ABGR8888", "RGB888", "BGR888", "RGB565" at client.dll:0x102b220
//      (93-entry ImageFormatInfo_t table), imp:tier0.dll!V_stricmp_fast (client.dll:0xa1d100, 105 B).
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast

struct ImageFormatInfo_t {
    const char* m_pName;     // +0x00
    uint8_t m_Rest[0x18];    // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque ImageFormatInfo_t fields
};
static_assert(sizeof(ImageFormatInfo_t) == 0x20, "ImageFormatInfo_t size");

enum ImageFormat : int {
    IMAGE_FORMAT_UNKNOWN = -1,
    NUM_IMAGE_FORMATS = 92,
};

extern ImageFormatInfo_t g_ImageFormatInfo[NUM_IMAGE_FORMATS + 1];

// src: public Source SDK bitmap/imageformat.cpp ImageLoader::StringToImageFormat (client.dll:0xa1d100)
ImageFormat StringToImageFormat(const char* pName) {
    for (int i = IMAGE_FORMAT_UNKNOWN; i < NUM_IMAGE_FORMATS; ++i) {
        if (!V_stricmp_fast(pName, g_ImageFormatInfo[i + 1].m_pName)) {
            return static_cast<ImageFormat>(i);
        }
    }
    return IMAGE_FORMAT_UNKNOWN;
}
