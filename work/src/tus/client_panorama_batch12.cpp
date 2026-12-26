// Reconstructed Source 2 panorama batch 12 (gem-w1, r6)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_props_p19.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2);

namespace panorama {

// =============================================================================
// 1-2. Case-insensitive descending string comparators with priority flag
//      client.dll:0xbb6a00 (113 B), 0xbb6bc0 (113 B)
// =============================================================================
struct SSortableItem {
    uint8_t m_OpaqueHead[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque item prefix before +0x58
    const char* m_pszField58;   // +0x58
    uint8_t m_OpaqueMid[0x08];  // +0x60..+0x68 // RULE-EXCEPTION: filler-member, opaque item middle before +0x68
    const char* m_pszField68;   // +0x68
    bool m_bPriority;           // +0x70
};
static_assert(offsetof(SSortableItem, m_pszField58) == 0x58, "m_pszField58");
static_assert(offsetof(SSortableItem, m_pszField68) == 0x68, "m_pszField68");
static_assert(offsetof(SSortableItem, m_bPriority) == 0x70, "m_bPriority");

static inline int CompareItemsByField58Asc(const SSortableItem* pA, const SSortableItem* pB) {
    if (!pA || !pB) {
        return 0;
    }
    if (pA->m_bPriority && !pB->m_bPriority) {
        return -1;
    }
    if (!pA->m_bPriority && pB->m_bPriority) {
        return 1;
    }
    const char* pszB = pB->m_pszField58 ? pB->m_pszField58 : "";
    const char* pszA = pA->m_pszField58 ? pA->m_pszField58 : "";
    return V_stricmp_fast(pszA, pszB);
}

static inline int CompareItemsByField68Asc(const SSortableItem* pA, const SSortableItem* pB) {
    if (!pA || !pB) {
        return 0;
    }
    if (pA->m_bPriority && !pB->m_bPriority) {
        return -1;
    }
    if (!pA->m_bPriority && pB->m_bPriority) {
        return 1;
    }
    const char* pszB = pB->m_pszField68 ? pB->m_pszField68 : "";
    const char* pszA = pA->m_pszField68 ? pA->m_pszField68 : "";
    return V_stricmp_fast(pszA, pszB);
}

// src: guess - descending case-insensitive comparator on +0x58 with +0x70 priority (client.dll:0xbb6a00)
int CompareItemsByField58Desc(const SSortableItem* pA, const SSortableItem* pB) {
    return -CompareItemsByField58Asc(pA, pB);
}

// src: guess - descending case-insensitive comparator on +0x68 with +0x70 priority (client.dll:0xbb6bc0)
int CompareItemsByField68Desc(const SSortableItem* pA, const SSortableItem* pB) {
    return -CompareItemsByField68Asc(pA, pB);
}

// =============================================================================
// 3-5. Panel state map event handlers setting per-panel dirty/event flags
//      client.dll:0xb893d0 (119 B), 0xb89450 (119 B), 0xb897b0 (119 B)
// =============================================================================
struct SPanelStateEntry {
    uint8_t m_OpaqueHead[0x24]; // +0x00..+0x24 // RULE-EXCEPTION: filler-member, opaque panel state fields
    bool m_bFlag24;             // +0x24
    bool m_bFlag25;             // +0x25
    bool m_bFlag26;             // +0x26
};
static_assert(offsetof(SPanelStateEntry, m_bFlag24) == 0x24, "m_bFlag24");
static_assert(offsetof(SPanelStateEntry, m_bFlag25) == 0x25, "m_bFlag25");
static_assert(offsetof(SPanelStateEntry, m_bFlag26) == 0x26, "m_bFlag26");

class CPanelStateMap {
public:
    SPanelStateEntry* FindEntry(CPanel2D* pPanel); // src: client.dll:0xb8a910

    // src: guess - marks panel state flag +0x25 on event (client.dll:0xb893d0)
    bool OnPanelEventFlag25(const CPanelPtr<IUIPanel>& pPanel);
    // src: guess - marks panel state flag +0x26 on event (client.dll:0xb89450)
    bool OnPanelEventFlag26(const CPanelPtr<IUIPanel>& pPanel);
    // src: guess - marks panel state flag +0x24 on event (client.dll:0xb897b0)
    bool OnPanelEventFlag24(const CPanelPtr<IUIPanel>& pPanel);
};

bool CPanelStateMap::OnPanelEventFlag25(const CPanelPtr<IUIPanel>& pPanel) {
    SPanelStateEntry* pEntry = FindEntry(ToPanel2D(pPanel.Get()));
    if (pEntry) {
        pEntry->m_bFlag25 = true;
    }
    return false;
}

bool CPanelStateMap::OnPanelEventFlag26(const CPanelPtr<IUIPanel>& pPanel) {
    SPanelStateEntry* pEntry = FindEntry(ToPanel2D(pPanel.Get()));
    if (pEntry) {
        pEntry->m_bFlag26 = true;
    }
    return false;
}

bool CPanelStateMap::OnPanelEventFlag24(const CPanelPtr<IUIPanel>& pPanel) {
    SPanelStateEntry* pEntry = FindEntry(ToPanel2D(pPanel.Get()));
    if (pEntry) {
        pEntry->m_bFlag24 = true;
    }
    return false;
}

// =============================================================================
// 7-8. CStyleProperty::Clone() methods
//      client.dll:0xb4fa40 (233 B), 0xb4fea0 (183 B)
// =============================================================================
extern CStyleSymbol g_SymStylePropB0C; // src: client.dll:0x1122b0c
extern CStyleSymbol g_SymStyleProp582; // src: client.dll:0x1122582

class CStylePropertyClip : public CStyleProperty {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    CStylePropertyClip() : CStyleProperty(MakeStylePropertyBase(g_SymStylePropB0C)) {
        m_LenA[0].m_flValue = k_flStylePropertyUnset;
        m_LenA[0].m_eUnits = 0;
        m_LenA[1].m_flValue = k_flStylePropertyUnset;
        m_LenA[1].m_eUnits = 0;
        m_LenA[2].m_flValue = k_flStylePropertyUnset;
        m_LenA[2].m_eUnits = 0;
        m_LenA[3].m_flValue = k_flStylePropertyUnset;
        m_LenA[3].m_eUnits = 0;
        m_LenB[0].m_flValue = k_flStylePropertyUnset;
        m_LenB[0].m_eUnits = 0;
        m_LenB[1].m_flValue = k_flStylePropertyUnset;
        m_LenB[1].m_eUnits = 0;
        m_bFlag10 = false;
        m_bFlag34 = false;
        m_flExtra0 = k_flStylePropertyUnset;
        m_flExtra1 = k_flStylePropertyUnset;
    }

    CStylePropertyClip(const CStylePropertyClip& rhs) : CStyleProperty(rhs) {
        m_bFlag10 = rhs.m_bFlag10;
        m_LenA[0] = rhs.m_LenA[0];
        m_LenA[1] = rhs.m_LenA[1];
        m_LenA[2] = rhs.m_LenA[2];
        m_LenA[3] = rhs.m_LenA[3];
        m_bFlag34 = rhs.m_bFlag34;
        m_LenB[0] = rhs.m_LenB[0];
        m_LenB[1] = rhs.m_LenB[1];
        m_flExtra0 = rhs.m_flExtra0;
        m_flExtra1 = rhs.m_flExtra1;
    }

    // src: RTTI (.?AVCStylePropertyClip@panorama@@) - client.dll:0xb4fa40
    CStyleProperty* Clone() const;

    bool m_bFlag10;           // +0x10
    CStyleLength m_LenA[4];   // +0x14..+0x34
    bool m_bFlag34;           // +0x34
    CStyleLength m_LenB[2];   // +0x38..+0x48
    float m_flExtra0;         // +0x48
    float m_flExtra1;         // +0x4c
};
static_assert(sizeof(CStylePropertyClip) == 0x50, "CStylePropertyClip size");

CStyleProperty* CStylePropertyClip::Clone() const {
    CStylePropertyClip* pCopy = new CStylePropertyClip();
    return ::new (pCopy) CStylePropertyClip(*this);
}

class CStylePropertyFont : public CStyleProperty {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    CStylePropertyFont() : CStyleProperty(MakeStylePropertyBase(g_SymStyleProp582)) {
        m_flValue = k_flStylePropertyUnset;
        m_ucA = 0xff;
        m_ucB = 0xff;
        m_ucC = 0xff;
    }

    // src: RTTI (.?AVCStylePropertyFont@panorama@@) - client.dll:0xb4fea0
    CStyleProperty* Clone() const;

    CUtlString m_strValue; // +0x10
    float m_flValue;       // +0x18
    uint8_t m_ucA;         // +0x1c
    uint8_t m_ucB;         // +0x1d
    uint8_t m_ucC;         // +0x1e
};
static_assert(sizeof(CStylePropertyFont) == 0x20, "CStylePropertyFont size");

CStyleProperty* CStylePropertyFont::Clone() const {
    CStylePropertyFont* pCopy = new CStylePropertyFont();
    return ::new (pCopy) CStylePropertyFont(*this);
}

} // namespace panorama
