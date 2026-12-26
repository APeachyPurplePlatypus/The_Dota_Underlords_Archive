// src: str "HeroRankContainer", "GiveSelectedButton", "GiveSelectedToOpponentButton", "DropdownType", "IsSelected" (client.dll:0x155e30)
#include <stddef.h>
#include <stdint.h>

struct IUIPanelRaw {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual class CDropdownPanel* GetClientPtr() = 0; // +0x38
};

class CDropdownPanel {
public:
    void* m_pVTable;
    IUIPanelRaw* m_pUIPanel; // +0x08

    CDropdownPanel* FindChildInLayoutFile(const char* pszId) const {
        typedef IUIPanelRaw* (*FnFind)(IUIPanelRaw*, const char*);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        IUIPanelRaw* pRaw = reinterpret_cast<FnFind>(vt[0x180 / 8])(m_pUIPanel, pszId);
        return pRaw ? pRaw->GetClientPtr() : nullptr;
    }

    void SetVisible(bool bVisible) const {
        typedef void (*FnSetVisible)(IUIPanelRaw*, bool);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        reinterpret_cast<FnSetVisible>(vt[0xe8 / 8])(m_pUIPanel, bVisible);
    }

    void AddClass(const char* pszClass) const {
        typedef void (*FnAddClass)(IUIPanelRaw*, const char*);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        reinterpret_cast<FnAddClass>(vt[0x440 / 8])(m_pUIPanel, pszClass);
    }

    void RemoveClass(const char* pszClass) const {
        typedef void (*FnRemoveClass)(IUIPanelRaw*, const char*);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        reinterpret_cast<FnRemoveClass>(vt[0x460 / 8])(m_pUIPanel, pszClass);
    }

    int GetAttributeInt(const char* pszName, int nDefault) const {
        typedef int (*FnGetAttr)(IUIPanelRaw*, const char*, int);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        return reinterpret_cast<FnGetAttr>(vt[0x920 / 8])(m_pUIPanel, pszName, nDefault);
    }
};

class CHeroRankDropdownPanel : public CDropdownPanel {
public:
    bool OnSelectionChanged(CDropdownPanel* pSelected);

    uint8_t m_aFields[0x98];      // +0x10..+0xa8
    CDropdownPanel* m_pSelected;  // +0xa8
};

bool CHeroRankDropdownPanel::OnSelectionChanged(CDropdownPanel* pSelected) {
    CDropdownPanel* pHeroRank = FindChildInLayoutFile("HeroRankContainer");
    CDropdownPanel* pGiveBtn = FindChildInLayoutFile("GiveSelectedButton");
    CDropdownPanel* pGiveOppBtn = FindChildInLayoutFile("GiveSelectedToOpponentButton");

    pHeroRank->SetVisible(false);
    pGiveBtn->SetVisible(true);
    pGiveOppBtn->SetVisible(false);

    if (pSelected != nullptr) {
        switch (pSelected->GetAttributeInt("DropdownType", 0)) {
        case 0:
            pHeroRank->SetVisible(true);
            break;
        case 3:
            pGiveOppBtn->SetVisible(true);
            break;
        default:
            break;
        }
    }

    if (m_pSelected != nullptr) {
        m_pSelected->RemoveClass("IsSelected");
    }
    m_pSelected = pSelected;
    if (pSelected != nullptr) {
        pSelected->AddClass("IsSelected");
    }
    return true;
}
