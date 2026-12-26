#pragma once
// src: Source SDK physics_saverestore.h/.cpp (CPhysObjSaveRestoreOps, GetPhysObjSaveRestoreOps) and
//      RTTI .?AVCPhysObjSaveRestoreOps@@ (server.dll vtable 0xf45e70), re-derived from server.dll's
//      data-description initializers that describe physics-object members (e.g. 0x8a1390
//      CKeepUpright::m_pController, 0x8a37b0 CPhysConstraint::m_hJoint). Each one inlines the
//      first-call setup of the shared ops array: a `static bool` (server.dll 0x1301bdc) guards
//      `ops[i].SetType(i)` for the seven elements of a statically initialized array of
//      CPhysObjSaveRestoreOps (server.dll 0x11f9920, 16 bytes each: vtable, type), then the entry stores
//      &ops[type] as its save/restore ops.
// Own header (worker w170). Only declarations the initializers need; the ops' member bodies are not
// needed to rebuild them and are left undefined.
// Include after include/w160_datadesc.h or include/w170_datadesc.h.

#include "w170_utlvector_dataops.h" // ISaveRestoreOps, CDefSaveRestoreOps

// Only the values the shipped tables use are named; the array has PIID_NUM_TYPES (7) elements.
enum PhysInterfaceId_t {
    PIID_UNKNOWN = 0,
    PIID_PHYSICSBODY = 1,        // guess: used by m_hTrackedPositionPhysicsBody
    PIID_PHYSICSJOINT = 3,       // guess: used by m_hJoint, m_pSpringJoint, m_hPhysicallyConstrainedWeldJoint
    PIID_MOTIONCONTROLLER = 5,   // guess: used by m_pController, m_pShakeController
    PIID_NUM_TYPES = 7,
};

class CPhysObjSaveRestoreOps : public CDefSaveRestoreOps {
public:
    void SetType(PhysInterfaceId_t type) { m_type = type; }
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave);
    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore);
    virtual bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo);
    virtual void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo);

private:
    PhysInterfaceId_t m_type = PIID_UNKNOWN;
};

inline ISaveRestoreOps* GetPhysObjSaveRestoreOps(PhysInterfaceId_t type) {
    static CPhysObjSaveRestoreOps ops[PIID_NUM_TYPES];
    static bool inited = false;
    if (!inited) {
        inited = true;
        for (int i = 0; i < PIID_NUM_TYPES; i++) {
            ops[i].SetType(static_cast<PhysInterfaceId_t>(i));
        }
    }
    return &ops[type];
}
