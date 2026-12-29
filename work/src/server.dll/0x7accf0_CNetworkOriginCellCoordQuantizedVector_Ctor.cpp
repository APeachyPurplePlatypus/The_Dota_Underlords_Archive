// src: schema CNetworkOriginCellCoordQuantizedVector (sizeof 0x68, m_vecX/Y/Z at +0x20/+0x38/+0x50);
//      str "m_vecX", "m_vecY", "m_vecZ"; imp:vstdlib.dll!FindOrCreateQuantizedFloatEncoder,
//      imp:vstdlib.dll!GetQuantizedFloatEncoderByIndex;
//      called by SchemaClassBindingOps<CNetworkOriginCellCoordQuantizedVector> (server.dll:0x44c490, client.dll:0x313ba0).
// server.dll:0x7accf0, client.dll:0x7a22c0 (432 B).
#include <new>

#include "source2/client_entities.h"
#include "source2/mathlib/vector_compare.h"
#include "source2/networked_quantized_float.h"

CNetworkOriginCellCoordQuantizedVector& NetworkOrigin_Assign(CNetworkOriginCellCoordQuantizedVector& origin, const Vector& vecValue); // src: server.dll:0x76b210, client.dll:0x71d9a0

static inline float ClampQuantizedRange(float flValue, const float& flLow, const float& flHigh) {
    if (flValue > flHigh) {
        return flHigh;
    } else if (flValue < flLow) {
        return flLow;
    }
    return flValue;
}

static inline void InitQuantizedAxis(CNetworkedQuantizedFloat& rFloat, const char* pszName, int nBits, int nFlags, float flLow, float flHigh) {
    rFloat.m_flValue = 0.0f;
    rFloat.m_nEncoder = 0xffff;
    rFloat.m_bRegistered = false;
    rFloat.m_pszName = pszName;
    rFloat.m_nEncoder = FindOrCreateQuantizedFloatEncoder(true, pszName, nBits, nFlags, flLow, flHigh);
    const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(rFloat.m_nEncoder);
    rFloat.m_flValue = ClampQuantizedRange(rFloat.m_flValue, pRange->m_flLow, pRange->m_flHigh);
}

// src: schema CNetworkOriginCellCoordQuantizedVector (constructor; free form until client_entities.h replaces uint8_t m_vecX/Y/Z[24])
CNetworkOriginCellCoordQuantizedVector* ConstructNetworkOriginCellCoordQuantizedVector(CNetworkOriginCellCoordQuantizedVector* pOrigin) {
    new (&pOrigin->m_vecValue) Vector(vec3_origin);
    pOrigin->m_pChainEntity = nullptr;
    InitQuantizedAxis(*reinterpret_cast<CNetworkedQuantizedFloat*>(pOrigin->m_vecX), "m_vecX", 15, 1, 0.0f, 1024.0f);
    InitQuantizedAxis(*reinterpret_cast<CNetworkedQuantizedFloat*>(pOrigin->m_vecY), "m_vecY", 15, 1, 0.0f, 1024.0f);
    InitQuantizedAxis(*reinterpret_cast<CNetworkedQuantizedFloat*>(pOrigin->m_vecZ), "m_vecZ", 15, 1, 0.0f, 1024.0f);
    pOrigin->m_nOutsideWorld = 0;
    NetworkOrigin_Assign(*pOrigin, pOrigin->m_vecValue);
    if (pOrigin->m_vecValue == vec3_origin) {
        for (int nAxis = 0; nAxis < 3; ++nAxis) {
            pOrigin->UpdateCell(nAxis);
        }
    }
    return pOrigin;
}
