// src: RTTI (.?AVCCleanupDefaultRelationships@@ in server.dll, vtable 0xeffa68, slot 2 = CAutoGameSystem::Shutdown);
//      public Source SDK game/server/basecombatcharacter.cpp CCleanupDefaultRelationships;
//      CBaseCombatCharacter::m_DefaultRelationship (server.dll:0x12b4088),
//      CBaseCombatCharacter::m_FactionRelationship (server.dll:0x12b4080),
//      CBaseCombatCharacter::m_aFactions (server.dll:0x127bef8).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"

// src: public Source SDK tier0/memoverride.cpp (operator delete[] delegates directly to g_pMemAlloc->Free without a null guard)
inline void __CRTDECL operator delete[](void* pMem) noexcept {
    g_pMemAlloc->Free(pMem);
}

#define LAST_SHARED_ENTITY_CLASS 4 // src: public Source SDK baseentity.h Class_T

class CCleanupDefaultRelationships : public CAutoGameSystem {
public:
    void Shutdown() override; // server.dll:0x7b95b0 (520 B, 5 chunks)
};

// server.dll:0x7b95b0 (520 B)
void CCleanupDefaultRelationships::Shutdown() {
    if (CBaseCombatCharacter::m_DefaultRelationship != nullptr) {
        int nNumClasses = g_pGameRules ? g_pGameRules->NumEntityClasses() : LAST_SHARED_ENTITY_CLASS;
        for (int i = 0; i < nNumClasses; ++i) {
            delete[] CBaseCombatCharacter::m_DefaultRelationship[i];
        }
        delete[] CBaseCombatCharacter::m_DefaultRelationship;
        CBaseCombatCharacter::m_DefaultRelationship = nullptr;
    }

    if (CBaseCombatCharacter::m_FactionRelationship != nullptr) {
        for (int i = 0; i < CBaseCombatCharacter::m_aFactions.Count(); ++i) {
            delete[] CBaseCombatCharacter::m_FactionRelationship[i];
            CBaseCombatCharacter::m_aFactions[i].Purge();
        }
        CBaseCombatCharacter::m_aFactions.Purge();
        delete[] CBaseCombatCharacter::m_FactionRelationship;
        CBaseCombatCharacter::m_FactionRelationship = nullptr;
    }
}
