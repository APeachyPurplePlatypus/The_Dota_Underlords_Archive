// src: public Source SDK game/server/basecombatcharacter.cpp CBaseCombatCharacter::AllocateDefaultRelationships and
//      SetDefaultRelationship.
#include "source2/server_entities.h"

#define LAST_SHARED_ENTITY_CLASS 4 // src: the count used without game rules; public Source SDK baseentity.h Class_T

// server.dll:0x7c0370 (381 B)
void CBaseCombatCharacter::AllocateDefaultRelationships() {
    if (!m_DefaultRelationship) {
        int iNumClasses = g_pGameRules ? g_pGameRules->NumEntityClasses() : LAST_SHARED_ENTITY_CLASS;
        m_DefaultRelationship = new Relationship_t*[iNumClasses];

        for (int i = 0; i < iNumClasses; ++i) {
            m_DefaultRelationship[i] = new Relationship_t[iNumClasses];

            for (int j = 0; j < iNumClasses; ++j) {
                SetDefaultRelationship(static_cast<Class_T>(i), static_cast<Class_T>(j), D_NU, 0);
            }
        }
    }
}

void CBaseCombatCharacter::SetDefaultRelationship(Class_T nClass, Class_T nClassTarget, Disposition_t nDisposition, int nPriority) {
    AllocateDefaultRelationships();
    m_DefaultRelationship[nClass][nClassTarget].classType = nClassTarget;
    m_DefaultRelationship[nClass][nClassTarget].disposition = nDisposition;
    m_DefaultRelationship[nClass][nClassTarget].priority = nPriority;
}
