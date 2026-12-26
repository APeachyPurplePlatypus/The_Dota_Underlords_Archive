// src: RTTI, three game systems of server.dll that own one vector (all : CAutoGameSystem : IGameSystem)
//   CVisibilityMonitor                   object 0x11f85a0   atexit destructor server.dll:0xc42750 (137 B, .text$yd)
//   CAnchorList                          object 0x11f9668   server.dll:0xc44260 (137 B)
//   CNetworkPVSModifierEntityManager     object 0x11f9998   server.dll:0xc44900 (137 B)
// Each shipped object sits in its own source file; they are kept together here because only the destructors are rebuilt.
// Element types are not recovered (guess: entity pointers); the destructor does not depend on them.

#include "../../include/source2/entity_common.h"

class CVisibilityMonitor : public CAutoGameSystem {
private:
    void* m_pUnknown10;                    // +0x10 not recovered
    CUtlVector<CBaseEntity*> m_vecEntries; // +0x18
};

class CAnchorList : public CAutoGameSystem {
private:
    void* m_pUnknown10;                    // +0x10 not recovered
    CUtlVector<CBaseEntity*> m_vecAnchors; // +0x18
};

class CNetworkPVSModifierEntityManager : public CAutoGameSystem {
private:
    CUtlVector<CBaseEntity*> m_vecModifiers; // +0x10
};

static CVisibilityMonitor g_VisibilityMonitor;                             // guess: name
static CAnchorList g_AnchorList;                                           // guess: name
static CNetworkPVSModifierEntityManager g_NetworkPVSModifierEntityManager; // guess: name
