// src: RTTI (CBasePlayer, server.dll:0x7ebdd0)
#include <stdint.h>
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib/vector.h"

struct CDefaultViewVectors {
    Vector m_vZero;   // +0x00 (0x12557a0)
    float m_flUnused; // +0x0c
    Vector m_vUp;     // +0x10 (0x12557b0)
};

extern CDefaultViewVectors g_DefaultViewVectors;

class CBasePlayerViewQuery {
public:
    void** m_pVTable;

    Vector* GetEyePositionRaw(Vector* pOut) {
        typedef Vector* (*FnV560)(CBasePlayerViewQuery*, Vector*);
        return reinterpret_cast<FnV560>(m_pVTable[0x560 / 8])(this, pOut);
    }

    void GetViewOriginAndAxes(Vector* pOrigin, Vector* pForward, Vector* pRight, Vector* pUp);
};

void CBasePlayerViewQuery::GetViewOriginAndAxes(Vector* pOrigin, Vector* pForward, Vector* pRight, Vector* pUp) {
    Vector vTmp;
    *pOrigin = *GetEyePositionRaw(&vTmp);
    *pForward = g_DefaultViewVectors.m_vZero;
    *pRight = g_DefaultViewVectors.m_vUp;
    *pUp = g_DefaultViewVectors.m_vZero;
}
