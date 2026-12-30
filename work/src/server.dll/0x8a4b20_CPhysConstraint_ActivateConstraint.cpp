// src: RTTI (.?AVCPhysConstraint@@ in server.dll), schema (CPhysConstraint sizeof 0x498, base CBaseEntity 0x440),
//      str ("Constraint (%s) attached two non-physical objects (%s and %s)!!!\n" @ 0xf55270, "world" @ 0xe131b8),
//      public Source SDK game/server/physconstraint.cpp (CPhysConstraint::ActivateConstraint, hl_constraint_info_t).
#include "source2/server_phys_constraint.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

bool CPhysConstraint::ActivateConstraint() {
    constexpr unsigned markedForDeletionBit = 9;
    const bool markedForDeletion = static_cast<bool>((m_pEntity->m_flags >> markedForDeletionBit) & 1u);
    if (markedForDeletion) {
        return false;
    }

    hl_constraint_info_t info;
    if (m_pConstraint) {
        // The constraint and hinge headers describe the same physics body through separate interfaces.
        info.pObjects[0] = reinterpret_cast<IPhysicsObjectBody*>(m_pConstraint->GetReferenceObject());
        info.pObjects[1] = reinterpret_cast<IPhysicsObjectBody*>(m_pConstraint->GetAttachedObject());
        OnConstraintSetup(info);
        return true;
    }

    GetConstraintObjects(info);
    if (!info.pObjects[0] && !info.pObjects[1]) {
        Warning("Constraint (%s) attached two non-physical objects (%s and %s)!!!\n",
            CUtlSymbolLarge(m_pEntity->m_name).String(),
            m_nameAttach1.String(),
            m_nameAttach2.m_pString ? m_nameAttach2.String() : "world");
        return false;
    }

    m_pConstraint = CreateConstraint(info);
    if (!m_pConstraint) {
        return false;
    }

    OnConstraintSetup(info);
    return true;
}
