// src: str "file://{resources}/layout/tooltips/tooltip_synergy.xml" (client.dll:0x222bf0, 260 B)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <cstdint>

class IUIPanelChild {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void* GetClientPanel() = 0; // +0x38
};

class IUIPanel {
public:
    void LoadLayout(const char* pFile, bool bOverride, bool bPartial) {
        using Fn = void (*)(IUIPanel*, const char*, bool, bool);
        (*reinterpret_cast<Fn* const*>(this))[0x60 / 8](this, pFile, bOverride, bPartial);
    }
    IUIPanelChild* FindChildTraverse(const char* pId) {
        using Fn = IUIPanelChild* (*)(IUIPanel*, const char*);
        return (*reinterpret_cast<Fn* const*>(this))[0x178 / 8](this, pId);
    }
    IUIPanelChild* FindChildInLayoutFile(const char* pId) {
        using Fn = IUIPanelChild* (*)(IUIPanel*, const char*);
        return (*reinterpret_cast<Fn* const*>(this))[0x180 / 8](this, pId);
    }
};

struct UIPanelHolder {
    void* m_pReserved00;
    IUIPanel* m_pPanel; // +0x08
};

class CTooltipSynergy {
public:
    uint8_t m_BaseFields[0x30];
    UIPanelHolder* m_pHolder; // +0x30
    void* m_pReserved38;      // +0x38
    void* m_pIcon;            // +0x40
    void* m_pLevelRow;        // +0x48
    void* m_pLevelDesc;       // +0x50
    void* m_pSynergyExtra;    // +0x58
    void* m_pHeroesContainer; // +0x60

    // src: guess - loads tooltip_synergy.xml layout and caches child panels (client.dll:0x222bf0, 260 B)
    void SetupLayout();
};

void CTooltipSynergy::SetupLayout() {
    UIPanelHolder* pHolder = m_pHolder;
    pHolder->m_pPanel->LoadLayout("file://{resources}/layout/tooltips/tooltip_synergy.xml", false, false);

    IUIPanelChild* pIcon = pHolder->m_pPanel->FindChildTraverse("icon");
    m_pIcon = pIcon ? pIcon->GetClientPanel() : nullptr;

    IUIPanelChild* pLevelRow = pHolder->m_pPanel->FindChildInLayoutFile("LevelRow");
    m_pLevelRow = pLevelRow ? pLevelRow->GetClientPanel() : nullptr;

    IUIPanelChild* pHeroes = pHolder->m_pPanel->FindChildInLayoutFile("HeroesContainer");
    m_pHeroesContainer = pHeroes ? pHeroes->GetClientPanel() : nullptr;

    IUIPanelChild* pLevelDesc = pHolder->m_pPanel->FindChildInLayoutFile("LevelDescription");
    m_pLevelDesc = pLevelDesc ? pLevelDesc->GetClientPanel() : nullptr;

    IUIPanelChild* pExtra = pHolder->m_pPanel->FindChildInLayoutFile("SynergyExtraData");
    m_pSynergyExtra = pExtra ? pExtra->GetClientPanel() : nullptr;
}
