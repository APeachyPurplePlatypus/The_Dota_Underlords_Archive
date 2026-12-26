// src: str "creditsdone" (ConCommand registered by server.dll:0x06c360 with this callback), str "env_credits";
//      schema CCredits (m_OnCreditsDone +0x440).
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w176_credits.h"

// server.dll:0x82f270 (124 B): the client reports the credits finished; fire the credits entity's output.
void CreditsDone_f(const CCommandContext& context, const CCommand& args) {
    CEntityByClassnameIterator iter(nullptr, "env_credits", 0, 0);
    CCredits* pCredits = static_cast<CCredits*>(iter.Next());
    if (pCredits) {
        pCredits->m_OnCreditsDone.FireOutput(pCredits, pCredits);
    }
}
