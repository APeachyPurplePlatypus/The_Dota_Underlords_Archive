// src: RTTI (.?AVCLogicCase@@); datadesc (server.dll:0x884630: "InputPickRandomShuffle" -> 0x884e50);
//      schema (work/schemas/server.dll.json: CLogicCase);
//      str ("Firing PickRandom input on logic_case %s with no cases set up\n");
//      Source logic_case InputPickRandomShuffle; server.dll:0x884e50 (442 B, 3 chunks).
// Canonical recipe (game area): 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#include <string.h>
#include "include/w176_logic_case.h"

static int BuildCaseList(CEntityIOOutput* pOnCase, uint8_t* pCases) {
    memset(pCases, 0, sizeof(uint8_t) * MAX_LOGIC_CASES);
    int nCaseCount = 0;
    for (int i = 0; i < MAX_LOGIC_CASES; i++) {
        if (pOnCase[i].NumberOfElements() > 0) {
            pCases[nCaseCount] = static_cast<uint8_t>(i);
            nCaseCount++;
        }
    }
    return nCaseCount;
}

// server.dll:0x884e50 (442 B, 3 chunks: 0x884e50, 0x884f31, 0x884fdb)
void CLogicCase::InputPickRandomShuffle(inputdata_t& inputdata) {
    int nChoiceCount = m_nShuffleCases;
    if (nChoiceCount == 0) {
        nChoiceCount = m_nShuffleCases = BuildCaseList(m_OnCase, m_uchShuffleCaseMap);

        if (nChoiceCount > 1 && m_nLastShuffleCase != -1) {
            uint8_t* pCase = m_uchShuffleCaseMap;
            for (int i = 0; i < nChoiceCount; i++, pCase++) {
                if (*pCase == m_nLastShuffleCase) {
                    nChoiceCount--;
                    uint8_t uchTemp = m_uchShuffleCaseMap[i];
                    m_uchShuffleCaseMap[i] = m_uchShuffleCaseMap[nChoiceCount];
                    m_uchShuffleCaseMap[nChoiceCount] = uchTemp;
                    break;
                }
            }
        }
    }

    if (nChoiceCount > 0) {
        int nRandom = random->RandomInt(0, nChoiceCount - 1);
        int nCase = m_uchShuffleCaseMap[nRandom];
        if (nCase < MAX_LOGIC_CASES) {
            m_OnCase[nCase].FireOutput(inputdata.pActivator, inputdata.pCaller);
        }
        m_uchShuffleCaseMap[nRandom] = m_uchShuffleCaseMap[m_nShuffleCases - 1];
        m_nShuffleCases--;
        m_nLastShuffleCase = nCase;
    } else {
        DevMsg(1, "Firing PickRandom input on logic_case %s with no cases set up\n", GetDebugName());
    }
}
