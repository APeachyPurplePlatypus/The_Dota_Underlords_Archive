// src: call sites in the text code of panorama::CLabel (RTTI .?AVCLabel@panorama@@): GetTextRange client.dll:0xb0b9c0 and
//      ParseMarkup client.dll:0xb10d10. guess: names.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"

namespace panorama {

// A string kept in up to three encodings; each may be its own copy. src: client.dll:0xb0b9c0 (made from UTF-8, converted with
// V_UTF8ToUTF32 on demand).
class CMultiEncodingString {
public:
    CMultiEncodingString() { ClearMembers(); }
    ~CMultiEncodingString() { Free(); }

    void Free() {
        if (m_bOwnsUTF8)
            g_pMemAlloc->Free(m_pUTF8);
        if (m_bOwnsUTF16)
            g_pMemAlloc->Free(m_pUTF16);
        if (m_bOwnsUTF32)
            g_pMemAlloc->Free(m_pUTF32);
        ClearMembers();
    }

private:
    void ClearMembers() {
        m_pUTF8 = nullptr;
        m_pUTF16 = nullptr;
        m_pUTF32 = nullptr;
        m_bHasUTF8 = false;
        m_bOwnsUTF8 = false;
        m_bHasUTF16 = false;
        m_bOwnsUTF16 = false;
        m_bHasUTF32 = false;
        m_bOwnsUTF32 = false;
        m_bEmpty = true;
    }

    char* m_pUTF8;       // +0x00
    wchar_t* m_pUTF16;   // +0x08
    uint32_t* m_pUTF32;  // +0x10
    uint8_t m_bHasUTF8 : 1;   // +0x18
    uint8_t m_bOwnsUTF8 : 1;
    uint8_t m_bHasUTF16 : 1;
    uint8_t m_bOwnsUTF16 : 1;
    uint8_t m_bHasUTF32 : 1;
    uint8_t m_bOwnsUTF32 : 1;
    uint8_t m_bEmpty : 1;
};
static_assert(sizeof(CMultiEncodingString) == 0x20, "CMultiEncodingString size");

// The text of a child panel inside the text of a label. src: client.dll:0xb0be9e (0x28 bytes, the start of the range at +0x00)
struct LabelInlineText_t {
    int32_t m_nStart;              // +0x00
    CMultiEncodingString m_strText; // +0x08
};
static_assert(sizeof(LabelInlineText_t) == 0x28, "LabelInlineText_t size");

// Deletes the elements of a vector at the end of the scope (client.dll:0xb0c34f, 0xb0c69b).
class CInlineTextDeleter {
public:
    ~CInlineTextDeleter();

private:
    CUtlVector<LabelInlineText_t*>& m_vecTexts; // +0x00
};

// client.dll:0xb09710
CInlineTextDeleter::~CInlineTextDeleter() {
    m_vecTexts.PurgeAndDeleteElements();
}

// One open tag of the markup. src: client.dll:0xb122cf
struct LabelOpenTag_t {
    int32_t m_nTag;                           // +0x00
    CUtlVector<CPanoramaSymbol> m_vecClasses; // +0x08
    uint32_t m_unColor;                       // +0x20
};
static_assert(sizeof(LabelOpenTag_t) == 0x28, "LabelOpenTag_t size");

} // namespace panorama

// client.dll:0xb09820, the tag stack of ParseMarkup (0xb12b1c)
template CUtlVector<panorama::LabelOpenTag_t>::~CUtlVector();
