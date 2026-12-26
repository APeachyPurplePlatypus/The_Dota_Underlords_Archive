// src: RTTI .?AVCUI_ContextMenu_Script@@, .?AVCUI_ContextMenu_Base@@ (client.dll:0x93b1d0, 292 B).
//      str "file://{resources}/layout/context_menus/context_menu_base.xml", "Contents".
//      Panel factory with inlined CUI_ContextMenu_Script ctor (sizeof == 0x50).
// guess: free-function name CreatePanel_CUI_ContextMenu_Script, lookup/global/member names.

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

struct CContextMenuEntry {
    void* m_pKey;
    struct CContextMenuOwner* m_pOwner;
};

struct CContextMenuOwner {
    uint64_t m_aPrefix[0x48 / 8];
    void* m_pContextMenuParent; // +0x48
};

struct CContextMenuOwnerList {
    int32_t m_nCount;           // +0x00 (0x11612c8)
    int32_t m_nPad04;
    CContextMenuEntry* m_pData; // +0x08 (0x11612d0)
};
extern CContextMenuOwnerList g_ContextMenuOwners;

static void* FindContextMenuParent(CPanel2D* pPanel) {
    if (!pPanel)
        return nullptr;
    void* pKey = pPanel->m_pPanel->GetParentWindow();
    CContextMenuEntry* pBegin = g_ContextMenuOwners.m_pData;
    CContextMenuEntry* pEnd = pBegin + g_ContextMenuOwners.m_nCount;
    for (CContextMenuEntry* pIt = pBegin; pIt != pEnd; ++pIt) {
        if (pIt->m_pKey == pKey) {
            return pIt->m_pOwner ? pIt->m_pOwner->m_pContextMenuParent : nullptr;
        }
    }
    return nullptr;
}

class CContextMenuPanelBase : public CPanel2D {
public:
    CContextMenuPanelBase(void* pMenuParent, const char* pchPanelID, CPanel2D* pParent); // src: client.dll:0xb64840

    uint64_t m_aBaseFields[5]; // +0x20..+0x48
};
static_assert(sizeof(CContextMenuPanelBase) == 0x48, "CContextMenuPanelBase size");

class CUI_ContextMenu_Base : public CContextMenuPanelBase {
public:
    CUI_ContextMenu_Base(CPanel2D* pParent, const char* pchPanelID)
        : CContextMenuPanelBase(FindContextMenuParent(pParent), pchPanelID, pParent) {
        m_pPanel->BLoadLayout("file://{resources}/layout/context_menus/context_menu_base.xml", false, false);
        IUIPanel* pContents = m_pPanel->FindChildInLayoutFile("Contents");
        m_pContents = pContents ? static_cast<CPanel2D*>(pContents->ClientPtr()) : nullptr;
    }

    CPanel2D* m_pContents; // +0x48
};

class CUI_ContextMenu_Script : public CUI_ContextMenu_Base {
public:
    CUI_ContextMenu_Script(CPanel2D* pParent, const char* pchPanelID)
        : CUI_ContextMenu_Base(pParent, pchPanelID) {}
};
static_assert(sizeof(CUI_ContextMenu_Script) == 0x50, "CUI_ContextMenu_Script size");

// client.dll:0x93b1d0
CPanel2D* CreatePanel_CUI_ContextMenu_Script(const char* pchPanelID, IUIPanel* pParent) {
    return new CUI_ContextMenu_Script(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
