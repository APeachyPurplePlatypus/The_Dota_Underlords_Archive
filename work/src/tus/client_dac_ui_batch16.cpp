// src: client.dll batch 16 (gem-w4 r7) - 20 single-chunk 139 B CDAC_DB_*/CDAC_UI_*/CUI_* factories < 0xae0000 (+2,780 B)
// Compiled with canonical game recipe:
//   --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void v00();
    virtual void* Alloc(size_t nSize); // slot 1 (+0x08)
    virtual void* Realloc(void* pMem, size_t nSize);
    virtual void Free(void* pMem);
};
extern "C" {
__declspec(dllimport) extern IMemAlloc* g_pMemAlloc; // src: client.dll:imp:tier0.dll!g_pMemAlloc
}

inline void* operator new(size_t nSize) noexcept { return g_pMemAlloc->Alloc(nSize); }
inline void operator delete(void* pMem) noexcept { g_pMemAlloc->Free(pMem); }

class IPanelBatch16 {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006();
    virtual void* GetPanel(); // slot 7 (+0x38)
};

// src: RTTI .?AVCDAC_DB_Control_BattlePass@@ (client.dll:0x093c10, ctor 0x093ea0, size 0x58)
class CDAC_DB_Control_BattlePass {
public:
    CDAC_DB_Control_BattlePass(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x58 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x58 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Control_BattlePass_RewardLine@@ (client.dll:0x0955f0, ctor 0x096220, size 0x1e8)
class CDAC_DB_Control_BattlePass_RewardLine {
public:
    CDAC_DB_Control_BattlePass_RewardLine(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x1e8 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x1e8 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_Challenge_World_Map@@ (client.dll:0x0a0900, ctor 0x0a5870, size 0x348)
class CDAC_DB_Page_Challenge_World_Map {
public:
    CDAC_DB_Page_Challenge_World_Map(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x348 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x348 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_Credits@@ (client.dll:0x0b3760, ctor 0x0b37f0, size 0xb0)
class CDAC_DB_Page_Credits {
public:
    CDAC_DB_Page_Credits(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xb0 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xb0 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_Heropedia@@ (client.dll:0x0b65f0, ctor 0x0b6680, size 0x60)
class CDAC_DB_Page_Heropedia {
public:
    CDAC_DB_Page_Heropedia(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x60 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x60 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_Heropedia_Items@@ (client.dll:0x0b81b0, ctor 0x0b8240, size 0x50)
class CDAC_DB_Page_Heropedia_Items {
public:
    CDAC_DB_Page_Heropedia_Items(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x50 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x50 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_Home@@ (client.dll:0x0c88b0, ctor 0x0c9610, size 0x40)
class CDAC_DB_Page_Home {
public:
    CDAC_DB_Page_Home(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x40 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x40 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_Loadout@@ (client.dll:0x0cb6a0, ctor 0x0cba30, size 0xb0)
class CDAC_DB_Page_Loadout {
public:
    CDAC_DB_Page_Loadout(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xb0 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xb0 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_Play@@ (client.dll:0x0cfb50, ctor 0x0d24b0, size 0x40)
class CDAC_DB_Page_Play {
public:
    CDAC_DB_Page_Play(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x40 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x40 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_PostGame@@ (client.dll:0x0d68d0, ctor 0x0d7da0, size 0x158)
class CDAC_DB_Page_PostGame {
public:
    CDAC_DB_Page_PostGame(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x158 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x158 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_Underlords@@ (client.dll:0x0e1e60, ctor 0x0e2280, size 0x38)
class CDAC_DB_Page_Underlords {
public:
    CDAC_DB_Page_Underlords(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x38 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x38 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_DB_Page_Zoo@@ (client.dll:0x0e3220, ctor 0x0e3610, size 0x80)
class CDAC_DB_Page_Zoo {
public:
    CDAC_DB_Page_Zoo(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x80 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x80 (only ctor factory is matched here)
};

namespace panorama {
// src: RTTI .?AVCMagnifingScrollList@panorama@@ (client.dll:0x0f2af0, ctor 0x0f2e00, size 0xd0)
class CMagnifingScrollList {
public:
    CMagnifingScrollList(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xd0 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xd0 (only ctor factory is matched here)
};
} // namespace panorama

// src: RTTI .?AVCDAC_UI_Settings_Panel@@ (client.dll:0x204d50, ctor 0x2059b0, size 0x1f0)
class CDAC_UI_Settings_Panel {
public:
    CDAC_UI_Settings_Panel(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x1f0 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x1f0 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_Shop@@ (client.dll:0x210bf0, ctor 0x211b00, size 0x190)
class CDAC_UI_Shop {
public:
    CDAC_UI_Shop(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x190 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x190 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_Turbo_Shop@@ (client.dll:0x227200, ctor 0x227720, size 0x40)
class CDAC_UI_Turbo_Shop {
public:
    CDAC_UI_Turbo_Shop(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x40 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x40 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_Weekly_Challenge@@ (client.dll:0x23dc10, ctor 0x23dca0, size 0x78)
class CDAC_UI_Weekly_Challenge {
public:
    CDAC_UI_Weekly_Challenge(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x78 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x78 (only ctor factory is matched here)
};

// src: RTTI .?AVCUI_Canvas@@ (client.dll:0x93a370, ctor 0x93a400, size 0x50)
class CUI_Canvas {
public:
    CUI_Canvas(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x50 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x50 (only ctor factory is matched here)
};

// src: RTTI .?AVCUI_PageManager@@ (client.dll:0x93d330, ctor 0x93d5a0, size 0xb0)
class CUI_PageManager {
public:
    CUI_PageManager(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xb0 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xb0 (only ctor factory is matched here)
};

// src: RTTI .?AVCUI_PopupManager@@ (client.dll:0x941250, ctor 0x941840, size 0x40)
class CUI_PopupManager {
public:
    CUI_PopupManager(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x40 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x40 (only ctor factory is matched here)
};

CDAC_DB_Control_BattlePass* CreateDAC_DB_Control_BattlePass(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x093c10
    return new CDAC_DB_Control_BattlePass(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Control_BattlePass_RewardLine* CreateDAC_DB_Control_BattlePass_RewardLine(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0955f0
    return new CDAC_DB_Control_BattlePass_RewardLine(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_Challenge_World_Map* CreateDAC_DB_Page_Challenge_World_Map(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0a0900
    return new CDAC_DB_Page_Challenge_World_Map(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_Credits* CreateDAC_DB_Page_Credits(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0b3760
    return new CDAC_DB_Page_Credits(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_Heropedia* CreateDAC_DB_Page_Heropedia(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0b65f0
    return new CDAC_DB_Page_Heropedia(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_Heropedia_Items* CreateDAC_DB_Page_Heropedia_Items(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0b81b0
    return new CDAC_DB_Page_Heropedia_Items(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_Home* CreateDAC_DB_Page_Home(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0c88b0
    return new CDAC_DB_Page_Home(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_Loadout* CreateDAC_DB_Page_Loadout(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0cb6a0
    return new CDAC_DB_Page_Loadout(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_Play* CreateDAC_DB_Page_Play(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0cfb50
    return new CDAC_DB_Page_Play(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_PostGame* CreateDAC_DB_Page_PostGame(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0d68d0
    return new CDAC_DB_Page_PostGame(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_Underlords* CreateDAC_DB_Page_Underlords(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0e1e60
    return new CDAC_DB_Page_Underlords(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_DB_Page_Zoo* CreateDAC_DB_Page_Zoo(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0e3220
    return new CDAC_DB_Page_Zoo(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

panorama::CMagnifingScrollList* CreateMagnifingScrollList(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x0f2af0
    return new panorama::CMagnifingScrollList(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Settings_Panel* CreateDAC_UI_Settings_Panel(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x204d50
    return new CDAC_UI_Settings_Panel(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Shop* CreateDAC_UI_Shop(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x210bf0
    return new CDAC_UI_Shop(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Turbo_Shop* CreateDAC_UI_Turbo_Shop(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x227200
    return new CDAC_UI_Turbo_Shop(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Weekly_Challenge* CreateDAC_UI_Weekly_Challenge(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x23dc10
    return new CDAC_UI_Weekly_Challenge(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CUI_Canvas* CreateUI_Canvas(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x93a370
    return new CUI_Canvas(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CUI_PageManager* CreateUI_PageManager(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x93d330
    return new CUI_PageManager(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CUI_PopupManager* CreateUI_PopupManager(void* pContext, IPanelBatch16* pParent) { // src: RTTI - client.dll:0x941250
    return new CUI_PopupManager(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}
