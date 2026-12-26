// src: FUN_115b10
class CDAC_UI {
public:
    virtual ~CDAC_UI();
};

class CDAC_UI_BattlepassLevel : public CDAC_UI {
public:
    int   m_level;
    int   m_xp;
    int   m_cooldown;
    float m_arrowOffset;
    float m_wheelPointer;
    float m_bubble;
    float m_selected;
    int   m_phrases;
    int   m_deadZoneRadius;
    int   m_buyPressedError;
    ~CDAC_UI_BattlepassLevel();
};

CDAC_UI_BattlepassLevel::~CDAC_UI_BattlepassLevel() {}
