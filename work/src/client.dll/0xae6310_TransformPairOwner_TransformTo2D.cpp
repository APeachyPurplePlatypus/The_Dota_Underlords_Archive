// src: guess - transform 3D point via member transform at +0x288 and write XY to Vector2D (client.dll:0xae6310)
struct Vec2 {
    float x;
    float y;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct MatrixPair {
    float m_Mat[4][4];
};

extern void TransformPointByMatrix(const MatrixPair* pMat, const Vec3* pIn, Vec3* pOut); // src: client.dll:0xadf480

struct TransformPairOwner {
    void* m_pOwnerSlots[81];
    MatrixPair m_Primary;
    MatrixPair m_Secondary;

    // src: guess - transform 3D input with primary transform and copy X/Y to output 2D vector
    void TransformTo2D(const Vec3& vIn, Vec2& vOut) const {
        Vec3 vTmp;
        TransformPointByMatrix(&m_Primary, &vIn, &vTmp);
        vOut.x = vTmp.x;
        vOut.y = vTmp.y;
    }
};

void TransformPairOwner_TransformTo2D(const TransformPairOwner* pSelf, const Vec3& vIn, Vec2& vOut) {
    pSelf->TransformTo2D(vIn, vOut);
}
