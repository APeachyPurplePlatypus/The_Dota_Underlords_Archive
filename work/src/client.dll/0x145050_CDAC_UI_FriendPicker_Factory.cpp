// src: RTTI .?AVCDAC_UI_FriendPicker@@ (client.dll:0x145050, 166 B).
//      str "file://{resources}/layout/dac_ui_friend_picker.xml".
//      Panel factory with inlined CDAC_UI_FriendPicker constructor (sizeof == 0x60).
// guess: free-function name CreatePanel_CDAC_UI_FriendPicker and Init() method name (0x145170).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_UI_FriendPicker : public CPanel2D {
public:
    CDAC_UI_FriendPicker(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID)
        , m_pOnSelectImpl(nullptr) {
        m_pPanel->BLoadLayout("file://{resources}/layout/dac_ui_friend_picker.xml", false, false);
        Init();
    }

    virtual ~CDAC_UI_FriendPicker() override; // src: client.dll:0x145100
    void Init();                               // src: client.dll:0x145170

    uint64_t m_aStorage[7]; // +0x20..+0x58
    void* m_pOnSelectImpl;  // +0x58
};
static_assert(sizeof(CDAC_UI_FriendPicker) == 0x60, "CDAC_UI_FriendPicker size");

// client.dll:0x145050
CPanel2D* CreatePanel_CDAC_UI_FriendPicker(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_FriendPicker(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
