// flags: --profile valve --toolset 14.29.30037; chained function
// src: RTTI CBaseCameraManager, FUN_817af0
struct ICameraCurve {
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual float Evaluate(float t);
};
class CBaseCameraManager {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual bool IsBlending();
    virtual void n15(); virtual void n16(); 
    virtual float GetWeight();
    char unk8[0x20];
    ICameraCurve* m_pCurveA;
    ICameraCurve* m_pCurveB;
    float BlendD(float t);
};
static_assert(__builtin_offsetof(CBaseCameraManager, m_pCurveA) == 0x28, "layout");
static_assert(__builtin_offsetof(CBaseCameraManager, m_pCurveB) == 0x30, "layout");
float CBaseCameraManager::BlendD(float t)
{
    if (!m_pCurveA)
        return t;
    if (IsBlending()) {
        float a = m_pCurveA->Evaluate(t);
        float b = m_pCurveB->Evaluate(t);
        float w = GetWeight();
        return b + w * (a - b);
    }
    return m_pCurveA->Evaluate(t);
}
