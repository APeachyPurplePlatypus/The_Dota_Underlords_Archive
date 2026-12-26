// src: disasm server.dll / client.dll script variant formatting
#include "source2/shared_script_and_reg_g17.h"

void CScriptVariantIntStringTarget::AssignIntFormatted(const ScriptVariantHolder_t* pHolder) {
    CUtlStringFormatOwned strBuf;
    int32_t nValue;
    if (pHolder->m_Variant.m_nType == SCRIPT_FIELD_FLOAT) {
        nValue = static_cast<int32_t>(pHolder->m_Variant.m_float);
    } else if (pHolder->m_Variant.m_nType == SCRIPT_FIELD_FLOAT64) {
        nValue = static_cast<int32_t>(pHolder->m_Variant.m_double);
    } else {
        nValue = pHolder->m_Variant.m_int;
    }
    strBuf.Format("%d", nValue);
    SetStringValue(strBuf.m_pString ? strBuf.m_pString : "");
}
