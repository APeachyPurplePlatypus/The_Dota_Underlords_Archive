// src: RTTI CDAC_DB_Control_ChallengeList, str "updateingame" (client.dll:0x09bd20).
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/p8_daily_challenge_events.h"

using namespace panorama;

class CDAC_DB_Control_ChallengeList : public CPanel2D {
public:
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override;

    CPanel2D* m_pChallengeListContainer; // +0x20
};

bool CDAC_DB_Control_ChallengeList::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symUpdateInGame("updateingame");
    if (symName.m_nId == s_symUpdateInGame.m_nId) {
        bool updateInGame = false;
        if (!FUN_b3bdc0(pchValue, &updateInGame))
            return false;

        if (updateInGame)
            RegisterDailyChallengeUpdates(m_pChallengeListContainer);
        return true;
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}
