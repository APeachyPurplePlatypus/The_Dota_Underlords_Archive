// src: RTTI (.?AVCRagdollPropAttached@@, vtable server.dll:0xf468c0, secondary vtable 0xf47108);
//      schema (work/schemas/server.dll.json: CRagdollPropAttached 0x9a0, base CRagdollProp 0x960);
//      datamap server.dll:0x8c4550; calls CRagdollProp::CRagdollProp (0x8bfda0) and Vector::operator!= (0x0b4970).
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

template <class Changer>
class CNetworkVectorBase {
public:
    CNetworkVectorBase() { m_Value.x = m_Value.y = m_Value.z = 0.0f; }
    CNetworkVectorBase(float ix, float iy, float iz) {
        m_Value.x = m_Value.y = m_Value.z = 0.0f;
        Init(ix, iy, iz);
    }

    void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f) {
        if (m_Value != Vector(ix, iy, iz)) {
            Changer::NetworkStateChanged(this);
            m_Value.Init(ix, iy, iz);
        }
    }

    Vector m_Value;
};

#define CNetworkVector(name)                                                                                     \
    class NetworkVar_##name {                                                                                    \
    public:                                                                                                      \
        static void NetworkStateChanged(void* pVar) {                                                            \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                        \
    };                                                                                                           \
    CNetworkVectorBase<NetworkVar_##name> name

class CRagdollPropAttached : public CRagdollProp {
public:
    typedef CRagdollPropAttached ThisClass;

    CRagdollPropAttached();

    CNetworkVar(int32_t, m_boneIndexAttached);
    CNetworkVar(int32_t, m_ragdollAttachedObjectIndex);
    CNetworkVector(m_attachmentPointBoneSpace);
    CNetworkVector(m_attachmentPointRagdollSpace);
    bool m_bShouldDetach;
    void* m_pAttachConstraint;
    bool m_bShouldDeleteAttachedActivationRecord;
    void* m_pAttachedActivationRecord;
};
static_assert(offsetof(CRagdollPropAttached, m_boneIndexAttached) == 0x960, "m_boneIndexAttached");
static_assert(offsetof(CRagdollPropAttached, m_attachmentPointBoneSpace) == 0x968, "m_attachmentPointBoneSpace");
static_assert(offsetof(CRagdollPropAttached, m_attachmentPointRagdollSpace) == 0x974, "m_attachmentPointRagdollSpace");
static_assert(offsetof(CRagdollPropAttached, m_bShouldDetach) == 0x980, "m_bShouldDetach");
static_assert(offsetof(CRagdollPropAttached, m_pAttachConstraint) == 0x988, "m_pAttachConstraint");
static_assert(offsetof(CRagdollPropAttached, m_bShouldDeleteAttachedActivationRecord) == 0x990, "m_bShouldDeleteAttachedActivationRecord");
static_assert(offsetof(CRagdollPropAttached, m_pAttachedActivationRecord) == 0x998, "m_pAttachedActivationRecord");
static_assert(sizeof(CRagdollPropAttached) == 0x9a0, "CRagdollPropAttached size");

// server.dll:0x8c4380
CRagdollPropAttached::CRagdollPropAttached()
    : m_attachmentPointBoneSpace(0.0f, 0.0f, 0.0f),
      m_attachmentPointRagdollSpace(0.0f, 0.0f, 0.0f) {
    m_bShouldDetach = false;
    m_bShouldDeleteAttachedActivationRecord = false;
    m_pAttachedActivationRecord = nullptr;
}
