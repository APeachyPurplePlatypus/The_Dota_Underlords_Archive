// src: str "PageName"/"HomeType"/"PlayType"/"PlayGameMode"/"PlayMatchMode" (client.dll:0x0f53f0, 424 B, game, 14.29.30148)

#include <stdint.h>

class CPanel2D {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0A() = 0; virtual void Slot0B() = 0;
    virtual void Slot0C() = 0; virtual void Slot0D() = 0; virtual void Slot0E() = 0; virtual void Slot0F() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot1A() = 0; virtual void Slot1B() = 0;
    virtual void Slot1C() = 0; virtual void Slot1D() = 0; virtual void Slot1E() = 0; virtual void Slot1F() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot2A() = 0; virtual void Slot2B() = 0;
    virtual void Slot2C() = 0; virtual void Slot2D() = 0; virtual void Slot2E() = 0; virtual void Slot2F() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual void Slot38() = 0; virtual void Slot39() = 0; virtual void Slot3A() = 0; virtual void Slot3B() = 0;
    virtual void Slot3C() = 0; virtual void Slot3D() = 0; virtual void Slot3E() = 0; virtual void Slot3F() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot4A() = 0; virtual void Slot4B() = 0;
    virtual void Slot4C() = 0; virtual void Slot4D() = 0; virtual void Slot4E() = 0; virtual void Slot4F() = 0;
    virtual void Slot50() = 0; virtual void Slot51() = 0; virtual void Slot52() = 0; virtual void Slot53() = 0;
    virtual void Slot54() = 0; virtual void Slot55() = 0; virtual void Slot56() = 0; virtual void Slot57() = 0;
    virtual void Slot58() = 0; virtual void Slot59() = 0; virtual void Slot5A() = 0; virtual void Slot5B() = 0;
    virtual void Slot5C() = 0; virtual void Slot5D() = 0; virtual void Slot5E() = 0; virtual void Slot5F() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot6A() = 0; virtual void Slot6B() = 0;
    virtual void Slot6C() = 0; virtual void Slot6D() = 0; virtual void Slot6E() = 0; virtual void Slot6F() = 0;
    virtual void Slot70() = 0; virtual void Slot71() = 0; virtual void Slot72() = 0; virtual void Slot73() = 0;
    virtual void Slot74() = 0; virtual void Slot75() = 0; virtual void Slot76() = 0; virtual void Slot77() = 0;
    virtual void Slot78() = 0; virtual void Slot79() = 0; virtual void Slot7A() = 0; virtual void Slot7B() = 0;
    virtual void Slot7C() = 0; virtual void Slot7D() = 0; virtual void Slot7E() = 0; virtual void Slot7F() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot8A() = 0; virtual void Slot8B() = 0;
    virtual void Slot8C() = 0; virtual void Slot8D() = 0; virtual void Slot8E() = 0; virtual void Slot8F() = 0;
    virtual void Slot90() = 0; virtual void Slot91() = 0; virtual void Slot92() = 0; virtual void Slot93() = 0;
    virtual void Slot94() = 0; virtual void Slot95() = 0; virtual void Slot96() = 0; virtual void Slot97() = 0;
    virtual void Slot98() = 0; virtual void Slot99() = 0; virtual void Slot9A() = 0; virtual void Slot9B() = 0;
    virtual void Slot9C() = 0; virtual void Slot9D() = 0; virtual void Slot9E() = 0; virtual void Slot9F() = 0;
    virtual void SetDialogVariable(const char* pszName, const char* pszValue) = 0; // +0x500 (slot 0xA0)
};

class CDAC_UI_PlayPanel {
public:
    void* m_pVtbl;          // +0x00
    CPanel2D* m_pPanel;     // +0x08
    uint64_t m_q10;         // +0x10
    uint64_t m_q18;         // +0x18
    uint32_t m_u20;         // +0x20
    int32_t m_nPageName;    // +0x24
    int32_t m_nHomeType;    // +0x28
    int32_t m_nPlayType;    // +0x2c
    int32_t m_nGameMode;    // +0x30
    int32_t m_nMatchMode;   // +0x34

    // src: guess - sets Panorama dialog variable strings for page/home/play/mode state
    bool ApplyPlayStateDialogVars();
};

bool CDAC_UI_PlayPanel::ApplyPlayStateDialogVars() {
        switch (m_nPageName) {
        case 0:
            m_pPanel->SetDialogVariable("PageName", "PageName_Home");
            break;
        case 1:
            m_pPanel->SetDialogVariable("PageName", "PageName_Play");
            break;
        default:
            break;
        }

        switch (m_nHomeType) {
        case 0:
            m_pPanel->SetDialogVariable("HomeType", "HomeType_Play");
            break;
        case 1:
            m_pPanel->SetDialogVariable("HomeType", "HomeType_ReadyUp");
            break;
        case 2:
            m_pPanel->SetDialogVariable("HomeType", "HomeType_Reconnect");
            break;
        case 3:
            m_pPanel->SetDialogVariable("HomeType", "HomeType_Resume");
            break;
        default:
            break;
        }

        switch (m_nPlayType) {
        case 0:
            m_pPanel->SetDialogVariable("PlayType", "PlayType_Play");
            break;
        case 1:
            m_pPanel->SetDialogVariable("PlayType", "PlayType_Resume");
            break;
        case 2:
            m_pPanel->SetDialogVariable("PlayType", "PlayType_NewGame");
            break;
        case 3:
            m_pPanel->SetDialogVariable("PlayType", "PlayType_Training");
            break;
        case 4:
            m_pPanel->SetDialogVariable("PlayType", "PlayType_InviteFriend");
            break;
        default:
            break;
        }

        switch (m_nGameMode) {
        case 2:
            m_pPanel->SetDialogVariable("PlayGameMode", "PlayMode_Turbo");
            break;
        case 1:
        case 11:
            m_pPanel->SetDialogVariable("PlayGameMode", "PlayMode_Standard");
            break;
        case 3:
            m_pPanel->SetDialogVariable("PlayGameMode", "PlayMode_Duos");
            break;
        case 5:
        case 7:
            m_pPanel->SetDialogVariable("PlayGameMode", "PlayMode_Training");
            break;
        default:
            break;
        }

        switch (m_nMatchMode) {
        case 1:
            m_pPanel->SetDialogVariable("PlayMatchMode", "PlayType_Multiplayer_Casual");
            break;
        case 3:
            m_pPanel->SetDialogVariable("PlayMatchMode", "PlayType_SoloBot");
            break;
        case 4:
            m_pPanel->SetDialogVariable("PlayMatchMode", "PlayType_Multiplayer_Ranked");
            break;
        default:
            break;
        }

        return true;
    }
