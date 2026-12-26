// src: RTTI (.?AVCParticleControlPointModifier@@ in client.dll:0x8e6890)
//      str "control_point_number", "cp_position", "0 0 0"
//      Source SDK UTIL_StringToFloatArray (game/shared/util_shared.cpp) inlined under /Ob3
//      counterpart of server.dll:0x99a380 (CParticleControlPointModifier::InitFromKV)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/entity_common.h"
#include "source2/mathlib_types.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars);
__declspec(dllimport) float V_atofloat32(const char* pString);
}

class KeyValues {
public:
    int32_t GetInt(const char* pFieldName, int32_t nDefault = 0);
    const char* GetString(const char* pFieldName, const char* pDefault = "", char* pBuf = nullptr, int64_t nBuf = 0);
};

// Verbatim Source SDK 2013 UTIL_StringToFloatArray (game/shared/util_shared.cpp)
static void UTIL_StringToFloatArray(float* pVector, int count, const char* pString) {
    char* pstr;
    char* pfront;
    char tempString[128];
    int j;

    _V_strncpy(tempString, pString, sizeof(tempString));
    pstr = pfront = tempString;

    for (j = 0; j < count; j++) {
        pVector[j] = V_atofloat32(pfront);
        while (*pstr && *pstr <= ' ') pstr++;
        if (!*pstr) break;
        while (*pstr && *pstr > ' ') pstr++;
        if (!*pstr) break;
        pstr++;
        pfront = pstr;
    }

    for (j++; j < count; j++) {
        pVector[j] = 0.0f;
    }
}

static inline void UTIL_StringToVector(float* pVector, const char* pString) {
    UTIL_StringToFloatArray(pVector, 3, pString);
}

class CEconItemVisualsModifier {
public:
    virtual ~CEconItemVisualsModifier();
    virtual void InitFromKV();
    CUtlString m_sName;       // +0x08
    CUtlString m_sAssetName;  // +0x10
    void* m_pModifierData;    // +0x18
    KeyValues* m_pKV;         // +0x20
    int32_t m_nStyle;         // +0x28
    int32_t m_nModifierFlags; // +0x2c
};
static_assert(offsetof(CEconItemVisualsModifier, m_pKV) == 0x20, "CEconItemVisualsModifier::m_pKV");
static_assert(sizeof(CEconItemVisualsModifier) == 0x30, "CEconItemVisualsModifier size");

class CParticleControlPointModifier : public CEconItemVisualsModifier {
public:
    int32_t m_nControlPoint; // +0x30
    Vector m_vPosition;      // +0x34
    void InitFromKV() override;
};
static_assert(offsetof(CParticleControlPointModifier, m_nControlPoint) == 0x30, "m_nControlPoint");
static_assert(offsetof(CParticleControlPointModifier, m_vPosition) == 0x34, "m_vPosition");

// client.dll:0x8e6890 (248 B)
void CParticleControlPointModifier::InitFromKV() {
    m_nControlPoint = m_pKV->GetInt("control_point_number", 0);
    UTIL_StringToVector(&m_vPosition.x, m_pKV->GetString("cp_position", "0 0 0", nullptr, 0));
}
