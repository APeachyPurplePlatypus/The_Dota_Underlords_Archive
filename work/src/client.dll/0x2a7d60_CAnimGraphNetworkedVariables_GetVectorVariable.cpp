// FUN_2a7d60 (client.dll): CAnimGraphNetworkedVariables vector variable getter, optionally interpolated.
// src: RTTI CAnimGraphNetworkedVariables
class Vector {
public:
    float x, y, z;
    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct CAnimVarSlot {
    Vector* m_pVectors;
    char unk8[0xa0];
};

struct CAnimVarGroup {
    char unk0[0x330];
};

class CAnimGraphNetworkedVariables {
public:
    Vector GetVectorVariable(int nGroup, int nIndex, bool bInterpolate, bool bUseTick) const;

    char unk0[0xf8];
    int m_nPredVectors;
    int m_nPredVectorsPad;
    Vector* m_pPredVectors;
    char unk108[0x88];
    Vector* m_pLocalPredVectors;
    char unk198[0xa0c];
    int m_nTick;
    double m_flInterpTime;
    bool m_bFlag;
};
static_assert(__builtin_offsetof(CAnimGraphNetworkedVariables, m_nPredVectors) == 0xf8, "layout");
static_assert(__builtin_offsetof(CAnimGraphNetworkedVariables, m_nPredVectorsPad) == 0xfc, "layout");
static_assert(__builtin_offsetof(CAnimGraphNetworkedVariables, m_pPredVectors) == 0x100, "layout");
static_assert(__builtin_offsetof(CAnimGraphNetworkedVariables, m_pLocalPredVectors) == 0x190, "layout");
static_assert(__builtin_offsetof(CAnimGraphNetworkedVariables, m_nTick) == 0xba4, "layout");
static_assert(__builtin_offsetof(CAnimGraphNetworkedVariables, m_flInterpTime) == 0xba8, "layout");
static_assert(__builtin_offsetof(CAnimGraphNetworkedVariables, m_bFlag) == 0xbb0, "layout");

Vector CAnimGraphNetworkedVariables::GetVectorVariable(int nGroup, int nIndex, bool bInterpolate, bool bUseTick) const {
    if (m_bFlag) {
        if (nGroup == 1)
            return m_pPredVectors[nIndex];
        if (nGroup == 2)
            return m_pLocalPredVectors[nIndex];
    }
    const CAnimVarSlot* pSlots = (const CAnimVarSlot*)((const char*)(((const CAnimVarGroup*)this) + nGroup) + 0x290);
    if (bInterpolate) {
        unsigned int nFrame = (unsigned int)m_flInterpTime;
        Vector a = pSlots[nFrame & 3].m_pVectors[nIndex];
        Vector b = pSlots[(nFrame + 1) & 3].m_pVectors[nIndex];
        float flFrac = (float)(m_flInterpTime - (double)nFrame);
        return Vector(a.x + (b.x - a.x) * flFrac, a.y + (b.y - a.y) * flFrac, a.z + (b.z - a.z) * flFrac);
    }
    unsigned int nSlot = bUseTick ? m_nTick : (unsigned int)m_flInterpTime;
    return pSlots[nSlot & 3].m_pVectors[nIndex];
}
