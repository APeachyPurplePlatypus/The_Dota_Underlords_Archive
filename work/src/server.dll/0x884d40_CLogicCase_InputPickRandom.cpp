// src: RTTI CLogicCase; datadesc (server.dll:0x884630: "InputPickRandom" -> 0x884d40); schema CLogicCase;
//      str "Firing PickRandom input on logic_case %s with no cases set up\n"; Source logic_case InputPickRandom.
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w176_logic_case.h"

// server.dll:0x884d40 (264 B): fire one of the connected case outputs at random.
void CLogicCase::InputPickRandom(inputdata_t& inputdata) {
    uint8_t uchCases[MAX_LOGIC_CASES] = {};
    int nCaseCount = 0;
    for (int i = 0; i < MAX_LOGIC_CASES; i++) {
        if (m_OnCase[i].NumberOfElements() > 0) {
            uchCases[nCaseCount] = i;
            nCaseCount++;
        }
    }

    if (nCaseCount > 0) {
        int nRandom = random->RandomInt(0, nCaseCount - 1);
        uint8_t uchCase = uchCases[nRandom];
        if (uchCase < MAX_LOGIC_CASES) {
            m_OnCase[uchCase].FireOutput(inputdata.pActivator, this);
        }
    } else {
        DevMsg(1, "Firing PickRandom input on logic_case %s with no cases set up\n", GetDebugName());
    }
}
