// src: RTTI CDAC_UI_HudTopBar
class CDAC_UI_HudPlayerIcons {
public:
    virtual ~CDAC_UI_HudPlayerIcons();
};

class CDAC_UI_HudTopBar : public CDAC_UI_HudPlayerIcons {
public:
    virtual ~CDAC_UI_HudTopBar();
    void* m_pSnapshot;
    void* m_pChart;
    void* m_pIcons;
    void* m_pManager;
    void* m_pHandler;
    void* m_pEvent;
    void* m_pMsg;
};

CDAC_UI_HudTopBar::~CDAC_UI_HudTopBar() {
}
