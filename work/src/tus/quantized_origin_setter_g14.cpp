// src: disasm server.dll:0x7687e0, 0x768a80, 0x768d20 &
//             client.dll:0x71bb00, 0x71bbe0, 0x71bcc0 (87 B x6 = 522 B, exact-refs).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/quantized_origin_setter_g14.h"

int COriginCellCoordQuantizedSetter::SetVecZ(void* pUnused, const float* pValue) { // src: server.dll:0x7687e0, client.dll:0x71bb00 (87 B x2)
    (void)pUnused;
    CQuantizedFloatSlot* pSlot = static_cast<CQuantizedFloatSlot*>(static_cast<void*>(m_pTarget->m_vecZ));
    const CQuantizedFloatRange* pEnc = GetQuantizedFloatEncoderByIndex(pSlot->m_nEncoderIndex);
    float flVal = *pValue;
    if (flVal > pEnc->m_flHigh) {
        pSlot->m_flValue = pEnc->m_flHigh;
        return 1;
    }
    pSlot->m_flValue = (flVal > pEnc->m_flLow) ? flVal : pEnc->m_flLow;
    return 1;
}

int COriginCellCoordQuantizedSetter::SetVecY(void* pUnused, const float* pValue) { // src: server.dll:0x768a80, client.dll:0x71bbe0 (87 B x2)
    (void)pUnused;
    CQuantizedFloatSlot* pSlot = static_cast<CQuantizedFloatSlot*>(static_cast<void*>(m_pTarget->m_vecY));
    const CQuantizedFloatRange* pEnc = GetQuantizedFloatEncoderByIndex(pSlot->m_nEncoderIndex);
    float flVal = *pValue;
    if (flVal > pEnc->m_flHigh) {
        pSlot->m_flValue = pEnc->m_flHigh;
        return 1;
    }
    pSlot->m_flValue = (flVal > pEnc->m_flLow) ? flVal : pEnc->m_flLow;
    return 1;
}

int COriginCellCoordQuantizedSetter::SetVecX(void* pUnused, const float* pValue) { // src: server.dll:0x768d20, client.dll:0x71bcc0 (87 B x2)
    (void)pUnused;
    CQuantizedFloatSlot* pSlot = static_cast<CQuantizedFloatSlot*>(static_cast<void*>(m_pTarget->m_vecX));
    const CQuantizedFloatRange* pEnc = GetQuantizedFloatEncoderByIndex(pSlot->m_nEncoderIndex);
    float flVal = *pValue;
    if (flVal > pEnc->m_flHigh) {
        pSlot->m_flValue = pEnc->m_flHigh;
        return 1;
    }
    pSlot->m_flValue = (flVal > pEnc->m_flLow) ? flVal : pEnc->m_flLow;
    return 1;
}
