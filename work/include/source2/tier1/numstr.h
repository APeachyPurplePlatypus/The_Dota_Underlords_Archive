#pragma once
// src: public SDK tier1/strtools.h class CNumStr (28-byte buffer, "%d", "%.18g"); shipped expanded in client.dll:0xb9bef0
//      (V_snprintf with size 0x1c). Only the conversions used so far are declared.
#include <stdint.h>

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf

class CNumStr {
public:
    explicit CNumStr(int32_t n32) { SetInt32(n32); }
    explicit CNumStr(uint32_t un32) { SetUint32(un32); } // expanded in client.dll:0x106bd0
    explicit CNumStr(float f) { SetFloat(f); }

    void SetInt32(int32_t n32) { V_snprintf(m_szBuf, sizeof(m_szBuf), "%d", n32); }
    void SetUint32(uint32_t un32) { V_snprintf(m_szBuf, sizeof(m_szBuf), "%u", un32); }
    void SetFloat(float f) { V_snprintf(m_szBuf, sizeof(m_szBuf), "%.18g", f); }

    operator const char*() const { return m_szBuf; }
    const char* String() const { return m_szBuf; }

protected:
    char m_szBuf[28]; // long enough to hold 18 digits of precision, a decimal, a - sign, e+### suffix, and quotes
};
