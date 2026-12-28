// src: public Source SDK game/server/logic_measure_movement.cpp CLogicMeasureMovement::InputSetMeasureTarget.
#include "source2/logic_measure_movement.h"
#include "source2/entity_io.h"

inline const char* StringOrEmpty(const char* pszText) { return pszText ? pszText : ""; } // public Source SDK STRING()

// server.dll:0x878eb0 (251 B)
void CLogicMeasureMovement::InputSetMeasureTarget(inputdata_t& inputdata) {
    m_strMeasureTarget = AllocPooledString(InputValueString(inputdata.value)).m_pString;
    SetMeasureTarget(InputValueString(inputdata.value));
    SetTarget(StringOrEmpty(m_target.m_pString));
    SetTargetReference(StringOrEmpty(m_strTargetReference));
}
