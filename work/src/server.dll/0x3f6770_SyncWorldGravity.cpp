// src: disasm
#include <cstdint>

struct Vec3Grav {
    float x;
    float y;
    float z;
    Vec3Grav() {}
    Vec3Grav(float fx, float fy, float fz) {
        x = fx;
        y = fy;
        z = fz;
    }
};

class IPhysWorld {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void SetGravity(const Vec3Grav& vGravity) = 0; // +0xc0 (slot 24)
};

struct CPhysWorldHolder {
    void* m_pReserved;
    IPhysWorld* m_pWorld; // +0x08
};

struct CPhysWorldMgr {
    CPhysWorldHolder* GetWorld(int nIndex, int nFlags);
};

struct CGravityConVar {
    uint32_t m_aFields[21]; // +0x00..+0x53
    float m_flGravity;      // +0x54
    float GetFloat() const { return m_flGravity; }
};

extern CPhysWorldMgr* g_pPhysWorldMgr;
extern CGravityConVar* g_pGravityConVar;

void SyncWorldGravity() {
    IPhysWorld* pWorld = g_pPhysWorldMgr->GetWorld(0, 0)->m_pWorld;
    if (pWorld) {
        pWorld->SetGravity(Vec3Grav(0.0f, 0.0f, -g_pGravityConVar->GetFloat()));
    }
}
