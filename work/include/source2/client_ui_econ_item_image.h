#pragma once
// src: RTTI (.?AVCUI_EconItemImage@@, .?AVCImagePanel@panorama@@ in client.dll:0x93c9d0)
// Canonical Source 2 CUI_EconItemImage header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"

extern uint8_t g_bEconItemImageDefaultFlag; // src: client.dll:0x10c9bc6

struct CEconItemImageRef {
    uint64_t m_nAssetId;   // +0x00 (+0xe0)
    uint32_t m_nDefIndex;  // +0x08 (+0xe8)
    uint32_t m_nPad0C;     // +0x0c (+0xec)
    uint8_t m_bUseHighRes; // +0x10 (+0xf0)
    uint8_t m_bAlign11;
    uint16_t m_nAlign12;
    uint32_t m_nAlign14;

    CEconItemImageRef() : m_nAssetId(0), m_nDefIndex(0), m_bUseHighRes(g_bEconItemImageDefaultFlag) {}
};
static_assert(sizeof(CEconItemImageRef) == 0x18, "CEconItemImageRef size");

class CUI_EconItemImage : public panorama::CImagePanel {
public:
    static void* operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }

    uint64_t m_nItemId;        // +0xd8
    CEconItemImageRef m_ItemRef; // +0xe0..+0xf8

    CUI_EconItemImage(panorama::CPanel2D* pParent, const char* pszID)
        : panorama::CImagePanel(pParent, pszID)
        , m_ItemRef()
    {
        m_nItemId = 0;
    }

    CUI_EconItemImage* Clone(); // src: client.dll:0x93c9d0
};
static_assert(offsetof(CUI_EconItemImage, m_nItemId) == 0xd8, "CUI_EconItemImage::m_nItemId");
static_assert(offsetof(CUI_EconItemImage, m_ItemRef) == 0xe0, "CUI_EconItemImage::m_ItemRef");
static_assert(sizeof(CUI_EconItemImage) == 0xf8, "CUI_EconItemImage size");
