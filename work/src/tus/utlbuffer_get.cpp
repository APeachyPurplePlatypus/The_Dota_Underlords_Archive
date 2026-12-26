// src: host.dll:0x289280 (CUtlBuffer::GetDouble), server.dll:0xb6a380/0xa55820, client.dll:0xab7250/0xa3d300
//      imp:tier0.dll!V_strtod (public/tier1/utlbuffer.h, public/tier1/byteswap.h)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer_get.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/utlbuffer.h"

double CUtlBuffer::GetDouble() { // src: host.dll:0x289280, server.dll:0xb6a380, client.dll:0xab7250 (289B x3)
    if (!IsText()) {
        if (!CheckGet(sizeof(double))) {
            return 0.0;
        }
        double val = *(const double*)PeekGet();
        if (m_Byteswap.IsSwappingBytes()) {
            m_Byteswap.LowLevelByteSwap(&val, &val);
        }
        m_nGet += sizeof(double);
        return val;
    }
    int nMaxLen = 128;
    if (!CheckArbitraryPeekGet(0, nMaxLen)) {
        return 0.0;
    }
    const char* pStart = (const char*)PeekGet();
    char* pEnd = (char*)pStart;
    double val = V_strtod(pStart, &pEnd);
    int nConsumed = (int)(pEnd - pStart);
    if (nConsumed != 0) {
        m_nGet += nConsumed;
    }
    return val;
}

float CUtlBuffer::GetFloat() { // src: server.dll:0xa55820, client.dll:0xa3d300 (263B x2)
    if (!IsText()) {
        if (!CheckGet(sizeof(float))) {
            return 0.0f;
        }
        float val = *(const float*)PeekGet();
        if (m_Byteswap.IsSwappingBytes()) {
            m_Byteswap.LowLevelByteSwap(&val, &val);
        }
        m_nGet += sizeof(float);
        return val;
    }
    int nMaxLen = 128;
    if (!CheckArbitraryPeekGet(0, nMaxLen)) {
        return 0.0f;
    }
    const char* pStart = (const char*)PeekGet();
    char* pEnd = (char*)pStart;
    float val = (float)V_strtod(pStart, &pEnd);
    int nConsumed = (int)(pEnd - pStart);
    if (nConsumed != 0) {
        m_nGet += nConsumed;
    }
    return val;
}
