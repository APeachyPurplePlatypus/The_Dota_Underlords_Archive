// src: str "file://{resources}/layout/tooltips/tooltip_synergy.xml", "icon", "LevelRow", "HeroesContainer", "LevelDescription", "SynergyExtraData" (client.dll:0x222bf0)
#include <stdint.h>

struct IUIPanelRaw {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual class CUIPanel2D* GetClientPtr() = 0; // +0x38
};

class CUIPanel2D {
public:
    void* m_pVTable;
    IUIPanelRaw* m_pUIPanel; // +0x08

    void BLoadLayout(const char* pszFilename, bool bRebuild, bool bSkip) const {
        typedef void (*FnLoad)(IUIPanelRaw*, const char*, bool, bool);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        reinterpret_cast<FnLoad>(vt[0x60 / 8])(m_pUIPanel, pszFilename, bRebuild, bSkip);
    }

    CUIPanel2D* FindChild(const char* pszId) const {
        typedef IUIPanelRaw* (*FnFind)(IUIPanelRaw*, const char*);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        IUIPanelRaw* pRaw = reinterpret_cast<FnFind>(vt[0x178 / 8])(m_pUIPanel, pszId);
        return pRaw ? pRaw->GetClientPtr() : nullptr;
    }

    CUIPanel2D* FindChildInLayoutFile(const char* pszId) const {
        typedef IUIPanelRaw* (*FnFind)(IUIPanelRaw*, const char*);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        IUIPanelRaw* pRaw = reinterpret_cast<FnFind>(vt[0x180 / 8])(m_pUIPanel, pszId);
        return pRaw ? pRaw->GetClientPtr() : nullptr;
    }
};

class CSynergyTooltipPanel {
public:
    void LoadLayout();

    void* m_pVTable;                  // +0x00
    void* m_pTooltipManager;          // +0x08
    uint64_t m_nFlags;                // +0x10
    uint64_t m_nState;                // +0x18
    void* m_pOwner;                   // +0x20
    uint64_t m_nSynergyId;            // +0x28
    CUIPanel2D* m_pPanel;             // +0x30
    uint64_t m_pOwnerData;            // +0x38
    CUIPanel2D* m_pIcon;              // +0x40
    CUIPanel2D* m_pLevelRow;          // +0x48
    CUIPanel2D* m_pLevelDescription;  // +0x50
    CUIPanel2D* m_pSynergyExtraData;  // +0x58
    CUIPanel2D* m_pHeroesContainer;   // +0x60
};

void CSynergyTooltipPanel::LoadLayout() {
    CUIPanel2D* pPanel = m_pPanel;
    pPanel->BLoadLayout("file://{resources}/layout/tooltips/tooltip_synergy.xml", false, false);
    m_pIcon = pPanel->FindChild("icon");
    m_pLevelRow = pPanel->FindChildInLayoutFile("LevelRow");
    m_pHeroesContainer = pPanel->FindChildInLayoutFile("HeroesContainer");
    m_pLevelDescription = pPanel->FindChildInLayoutFile("LevelDescription");
    m_pSynergyExtraData = pPanel->FindChildInLayoutFile("SynergyExtraData");
}
