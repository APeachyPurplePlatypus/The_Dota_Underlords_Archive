// src: disasm (server.dll:0x8a31a0, 0x8a3220, 2x126 B)
#include <cstdint>

class IPhysicsJoint_8a31a0 {
public:
    virtual void v0() = 0;
    virtual int32_t GetJointType() = 0; // +0x08 (slot 1)
};

class IJointType3Ops_8a31a0 {
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void SetMotionMode(int32_t nMode) = 0; // +0x58 (slot 11)
};

class CJointType3Wrapper_8a31a0 : public IJointType3Ops_8a31a0 {
public:
    explicit CJointType3Wrapper_8a31a0(IPhysicsJoint_8a31a0* pJoint);
    void v0() override; void v1() override; void v2() override; void v3() override;
    void v4() override; void v5() override; void v6() override; void v7() override;
    void v8() override; void v9() override; void v10() override;
    void SetMotionMode(int32_t nMode) override;

    uint64_t m_pJoint;
};

class IJointType2Ops_8a31a0 {
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0;
    virtual void SetMotionMode(int32_t nMode) = 0; // +0x38 (slot 7)
};

class CJointType2Wrapper_8a31a0 : public IJointType2Ops_8a31a0 {
public:
    explicit CJointType2Wrapper_8a31a0(IPhysicsJoint_8a31a0* pJoint);
    void v0() override; void v1() override; void v2() override; void v3() override;
    void v4() override; void v5() override; void v6() override;
    void SetMotionMode(int32_t nMode) override;

    uint64_t m_pJoint;
};

class CPhysConstraintModes_8a31a0 {
public:
    uint64_t m_aPreJoint[0x88];
    IPhysicsJoint_8a31a0* m_pJoint;

    void EnableMotion();
    void DisableMotion();
};
static_assert(__builtin_offsetof(CPhysConstraintModes_8a31a0, m_pJoint) == 0x440, "joint");

void CPhysConstraintModes_8a31a0::EnableMotion() {
    if (m_pJoint) {
        if (m_pJoint->GetJointType() == 3) {
            CJointType3Wrapper_8a31a0 wrapper(m_pJoint);
            IJointType3Ops_8a31a0* pOps = &wrapper;
            pOps->SetMotionMode(1);
        }
        if (m_pJoint->GetJointType() == 2) {
            CJointType2Wrapper_8a31a0 wrapper(m_pJoint);
            IJointType2Ops_8a31a0* pOps = &wrapper;
            pOps->SetMotionMode(1);
        }
    }
}

void CPhysConstraintModes_8a31a0::DisableMotion() {
    if (m_pJoint) {
        if (m_pJoint->GetJointType() == 3) {
            CJointType3Wrapper_8a31a0 wrapper(m_pJoint);
            IJointType3Ops_8a31a0* pOps = &wrapper;
            pOps->SetMotionMode(2);
        }
        if (m_pJoint->GetJointType() == 2) {
            CJointType2Wrapper_8a31a0 wrapper(m_pJoint);
            IJointType2Ops_8a31a0* pOps = &wrapper;
            pOps->SetMotionMode(2);
        }
    }
}
