// src: str "m_vecX", "m_vecY", "m_vecZ" + vstdlib.dll!FindOrCreateQuantizedFloatEncoder (server.dll:0x44ccc0)
#include <stdint.h>

struct Vector3f {
    float x;
    float y;
    float z;
};

struct CQuantizedFloatEncoderView {
    float m_flMin;
    float m_flMax;
};

extern const Vector3f vec3_origin;

extern "C" __declspec(dllimport) uint16_t FindOrCreateQuantizedFloatEncoder(
    bool bCreate, const char* pszName, int nBits, int nFlags, float flMin, float flMax);
extern "C" __declspec(dllimport) const CQuantizedFloatEncoderView* GetQuantizedFloatEncoderByIndex(uint16_t nIndex);

class CNetworkQuantizedFloat {
public:
    CNetworkQuantizedFloat(const char* pszName, int nBits, int nFlags, float flMin, float flMax)
        : m_flValue(0.0f)
        , m_nEncoderIdx(0xffffu)
        , m_bDirty(false) {
        m_pszName = pszName;
        m_nEncoderIdx = FindOrCreateQuantizedFloatEncoder(true, pszName, nBits, nFlags, flMin, flMax);
        const CQuantizedFloatEncoderView* pEnc = GetQuantizedFloatEncoderByIndex(m_nEncoderIdx);
        float flVal = m_flValue;
        if (flVal > pEnc->m_flMax) {
            flVal = pEnc->m_flMax;
        } else if (flVal < pEnc->m_flMin) {
            flVal = pEnc->m_flMin;
        }
        m_flValue = flVal;
    }

    float m_flValue;
    const char* m_pszName;
    uint16_t m_nEncoderIdx;
    bool m_bDirty;
};

class CNetworkCellQuantizedVector {
public:
    Vector3f m_vecCached;               // +0x00
    void* m_pOwner;                     // +0x10
    CNetworkQuantizedFloat m_vecX;      // +0x18
    CNetworkQuantizedFloat m_vecY;      // +0x30
    CNetworkQuantizedFloat m_vecZ;      // +0x48

    CNetworkCellQuantizedVector();
};

CNetworkCellQuantizedVector::CNetworkCellQuantizedVector()
    : m_vecCached(vec3_origin)
    , m_pOwner(nullptr)
    , m_vecX("m_vecX", 10, 4, -64.0f, 64.0f)
    , m_vecY("m_vecY", 10, 4, -64.0f, 64.0f)
    , m_vecZ("m_vecZ", 20, 4, 0.0f, 128.0f) {
}
