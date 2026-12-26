// src: disasm (server.dll:0x89fdd0, 100 B)
#include <cstdint>

class IJointMotorOps_89fdd0 {
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void SetMotionMode(int32_t nMode) = 0; // +0x58 (slot 11)
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
    virtual void SetTargetSpeed(float flSpeed) = 0; // +0x98 (slot 19)
};

class CJointMotorWrapper_89fdd0 : public IJointMotorOps_89fdd0 {
public:
    explicit CJointMotorWrapper_89fdd0(void* pJoint);
    void v0() override; void v1() override; void v2() override; void v3() override;
    void v4() override; void v5() override; void v6() override; void v7() override;
    void v8() override; void v9() override; void v10() override;
    void SetMotionMode(int32_t nMode) override;
    void v12() override; void v13() override; void v14() override; void v15() override;
    void v16() override; void v17() override; void v18() override;
    void SetTargetSpeed(float flSpeed) override;

    uint64_t m_pJoint;
};

class CPhysMotor_89fdd0 {
public:
    uint64_t m_aPreJoint[0x8d];
    void* m_pJoint;
    uint64_t m_nField470;
    uint32_t m_nState;

    void SetNextThink(float flTime, uint32_t nContextHash);
    void TurnOff();
};
static_assert(__builtin_offsetof(CPhysMotor_89fdd0, m_pJoint) == 0x468, "joint");
static_assert(__builtin_offsetof(CPhysMotor_89fdd0, m_nState) == 0x478, "state");

void CPhysMotor_89fdd0::TurnOff() {
    m_nState = 0;
    SetNextThink(-1.0f, 0);
    if (m_pJoint) {
        CJointMotorWrapper_89fdd0 wrapper(m_pJoint);
        IJointMotorOps_89fdd0* pOps = &wrapper;
        pOps->SetTargetSpeed(0.0f);
        pOps->SetMotionMode(2);
    }
}
