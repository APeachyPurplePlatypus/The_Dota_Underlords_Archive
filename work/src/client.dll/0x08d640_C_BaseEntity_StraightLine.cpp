// src: RTTI (.?AVC_BaseEntity@@ in client.dll, vtable 0xe628d8) + str "SUB_Remove called on entity with health > 0\n" (0xe69d70)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseEntity straight-line virtual methods (14 RVAs):
//   GetRenderOriginCopy (0x08d640, 27 B), GetSmoothedVelocity (0x08bf40, 30 B),
//   GetAbsAngles (0x08d670, 34 B), OnPostRestoreData (0x7d0a30, 39 B),
//   RegisterDamageable (0x2606a0, 41 B), HasVelocity (0x25f120, 43 B),
//   GetRenderGroup (0x260990, 45 B), OBBMaxs (0x08dac0, 58 B),
//   OBBMins (0x08db00, 58 B), SUB_Remove (0x7cbb50, 59 B),
//   GetAbsOriginCopy (0x07f7e0, 63 B), CheckDataChangeFlags (0x7c54b0, 73 B),
//   WorldSpaceCenter (0x08da40, 117 B), EyePosition (0x08d6a0, 119 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct CDamageTargetList {
    void AddEntity(C_BaseEntity* pEnt); // src: client.dll:0x8a0190
};

class IRenderGroupConfig {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41();
    virtual bool IsRenderGroupEnabled(); // slot 42 (+0x150)
};
extern IRenderGroupConfig* g_pRenderGroupConfig; // src: client.dll:0x118eac0

// client.dll:0x08d640 (27 B)
Vector C_BaseEntity::GetRenderOriginCopy() {
    return GetRenderOrigin();
}

// client.dll:0x08bf40 (30 B)
Vector C_BaseEntity::GetSmoothedVelocity() {
    return GetVelocity(0);
}

// client.dll:0x08d670 (34 B)
const QAngle& C_BaseEntity::GetAbsAngles() {
    return m_pGameSceneNode->GetAbsAngles();
}

// client.dll:0x7d0a30 (39 B)
bool C_BaseEntity::OnPostRestoreData() {
    bool bRestored = false;
    if (BasePostRestore()) {
        bRestored = true;
    }
    return bRestored;
}

// client.dll:0x2606a0 (41 B)
bool C_BaseEntity::RegisterDamageable(void* pTargetList) {
    if (m_takedamage) {
        static_cast<CDamageTargetList*>(pTargetList)->AddEntity(this);
        return true;
    }
    return false;
}

// client.dll:0x25f120 (43 B)
bool C_BaseEntity::HasVelocity() {
    Vector vVel = GetVelocity(0);
    return vVel != vec3_origin;
}

// client.dll:0x260990 (45 B)
int C_BaseEntity::GetRenderGroup() {
    int nGroup = -1;
    if (g_pRenderGroupConfig->IsRenderGroupEnabled()) {
        nGroup = 1;
    }
    return nGroup;
}

// client.dll:0x08dac0 (58 B)
const Vector& C_BaseEntity::OBBMaxs() {
    if (!GetCollisionProp()) {
        return vec3_origin;
    }
    return GetCollisionProp()->m_vecMaxs;
}

// client.dll:0x08db00 (58 B)
const Vector& C_BaseEntity::OBBMins() {
    if (!GetCollisionProp()) {
        return vec3_origin;
    }
    return GetCollisionProp()->m_vecMins;
}

// client.dll:0x7cbb50 (59 B)
void C_BaseEntity::SUB_Remove() {
    if (m_iHealth > 0) {
        m_iHealth = 0;
        DevWarning(2, "SUB_Remove called on entity with health > 0\n");
    }
    UTIL_Remove(this);
}

// client.dll:0x07f7e0 (63 B)
Vector C_BaseEntity::GetAbsOriginCopy() {
    return m_pGameSceneNode->GetAbsOrigin();
}

// client.dll:0x7c54b0 (73 B)
bool C_BaseEntity::CheckDataChangeFlags() {
    bool bWasSet = (m_pEntity->m_flags & 0x80u) != 0;
    m_pEntity->m_flags &= ~0x80u;
    uint8_t nFlags = QueryChangeFlags();
    if (bWasSet) {
        m_pEntity->m_flags |= 0x80u;
    }
    return (nFlags & 0xfu) != 0;
}

// client.dll:0x08da40 (117 B)
Vector C_BaseEntity::WorldSpaceCenter() {
    if (!GetCollisionProp()) {
        return m_pGameSceneNode->GetAbsOrigin();
    }
    return GetCollisionProp()->WorldSpaceCenter();
}

// client.dll:0x08d6a0 (119 B)
Vector C_BaseEntity::EyePosition() {
    const Vector& vAbs = m_pGameSceneNode->GetAbsOrigin();
    const Vector& vOffset = GetViewOffset();
    Vector vOut;
    vOut.x = vAbs.x + vOffset.x;
    vOut.y = vAbs.y + vOffset.y;
    vOut.z = vAbs.z + vOffset.z;
    return vOut;
}
