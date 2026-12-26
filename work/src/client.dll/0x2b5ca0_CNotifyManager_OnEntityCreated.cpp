// src: RTTI .?AVCNotifyManager@@ (client.dll IEntityListener vtable 0xd77880, slot 0)
//   OnEntityCreated (0x2b5ca0, 215 B): turns the debug text overlay on for entities whose name or class is on the
//   entity debug game system's list.
#include "source2/interfaces/iapplication.h"
#include "source2/notify_manager.h"
#include "source2/tier1/utlstring.h"

// The two wildcard tests of an entity identity (declared here because CEntityIdentity itself has no methods yet).
class CEntityIdentityWildcard : public CEntityIdentity {
public:
    bool BMatchesName(const char* pszPattern) const;      // src: client.dll:0xa6ab50
    bool BMatchesClassName(const char* pszPattern) const; // src: client.dll:0xa6a4e0 guess: name (compares m_designerName, +0x20)
};

enum { OVERLAY_TEXT_BIT = 0x1 }; // Source SDK shared debug overlay bits

// src: RTTI .?AVCEntityDebugGameSystem@@; sizeof 0x2a8 (CGameSystemReallocatingFactory, server.dll:0x410490)
class CEntityDebugGameSystem {
public:
    void ToggleDebugOverlayBits(CEntityInstance* pEntity, uint64_t nOverlayBits); // src: client.dll:0x2ac760 guess: name

    uint8_t m_OpaqueState[0x288];             // RULE-EXCEPTION: filler-member, opaque debug overlay state before m_AutoTextNames (+0x288)
    CUtlVector<CUtlString> m_AutoTextNames; // +0x288 guess: name
    uint64_t m_nReserved2a0;                  // +0x2a0
};
static_assert(sizeof(CEntityDebugGameSystem) == 0x2a8, "CEntityDebugGameSystem size");
extern CEntityDebugGameSystem* g_pEntityDebugGameSystem; // src: client.dll:0x1131f90

// client.dll:0x2b5ca0 (215 B)
void CNotifyManager::OnEntityCreated(CEntityInstance* pEntity) {
    CEntityDebugGameSystem* pDebugSystem = g_pEntityDebugGameSystem;
    if (g_pApplication->GetRunMode() == 2) {
        return;
    }
    if (pDebugSystem->m_AutoTextNames.Count() > 0 && pEntity) {
        for (int i = 0; i < pDebugSystem->m_AutoTextNames.Count(); ++i) {
            if (static_cast<const CEntityIdentityWildcard*>(pEntity->m_pEntity)->BMatchesName(pDebugSystem->m_AutoTextNames[i].Get()) ||
                static_cast<const CEntityIdentityWildcard*>(pEntity->m_pEntity)->BMatchesClassName(pDebugSystem->m_AutoTextNames[i].Get())) {
                g_pEntityDebugGameSystem->ToggleDebugOverlayBits(pEntity, OVERLAY_TEXT_BIT);
                break;
            }
        }
    }
}
