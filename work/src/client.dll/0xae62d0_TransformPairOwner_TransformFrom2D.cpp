// src: guess - lift 2D point to XY0 and transform via secondary member transform at +0x2c8 (client.dll:0xae62d0)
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

    // src: guess - embed 2D point with z=0 and transform using secondary transform
    void TransformFrom2D(const Vec2& vIn, Vec3& vOut) const {
        Vec3 vTmp;
        vTmp.x = vIn.x;
        vTmp.y = vIn.y;
        vTmp.z = 0.0f;
        TransformPointByMatrix(&m_Secondary, &vTmp, &vOut);
    }
};

void TransformPairOwner_TransformFrom2D(const TransformPairOwner* pSelf, const Vec2& vIn, Vec3& vOut) {
    pSelf->TransformFrom2D(vIn, vOut);
}
