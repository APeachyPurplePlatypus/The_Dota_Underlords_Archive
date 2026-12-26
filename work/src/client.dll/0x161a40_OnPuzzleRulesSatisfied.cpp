// src: str "Puzzle_RulesSatisfied" (client.dll:0x161a40, 64 B)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

extern int32_t g_nGamePhase_115a360; // src: client.dll:0x115a360

struct CPuzzleRuleState_161a40 {
    uint8_t m_Opaque00[0x44]; // +0x00..+0x44 // RULE-EXCEPTION: filler-member, opaque state prefix
    bool m_bRulesSatisfied;    // +0x44
};
static_assert(offsetof(CPuzzleRuleState_161a40, m_bRulesSatisfied) == 0x44, "m_bRulesSatisfied offset");

extern CPuzzleRuleState_161a40 g_DefaultPuzzleRuleState_1135ad0; // src: client.dll:0x1135ad0

struct CEventArg_161a40 {
    uint8_t m_Opaque00[0x18];       // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque event header
    CPuzzleRuleState_161a40* m_pState; // +0x18
    int32_t m_nType;                // +0x20
};
static_assert(offsetof(CEventArg_161a40, m_pState) == 0x18, "m_pState offset");
static_assert(offsetof(CEventArg_161a40, m_nType) == 0x20, "m_nType offset");

class CUIPanel_161a40 {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void SetHasClass(const char* pszClass, bool bHasClass); // slot 156 (+0x4e0)
};

class CPuzzlePanel_161a40 {
public:
    virtual ~CPuzzlePanel_161a40();
    CUIPanel_161a40* m_pPanel; // +0x08

    bool OnPuzzleRulesSatisfied(CEventArg_161a40* pEvent);
};

bool CPuzzlePanel_161a40::OnPuzzleRulesSatisfied(CEventArg_161a40* pEvent) {
    if (g_nGamePhase_115a360 == 6) {
        const CPuzzleRuleState_161a40* pState =
            (pEvent->m_nType == 6) ? pEvent->m_pState : &g_DefaultPuzzleRuleState_1135ad0;
        m_pPanel->SetHasClass("Puzzle_RulesSatisfied", pState->m_bRulesSatisfied);
    }
    return true;
}
