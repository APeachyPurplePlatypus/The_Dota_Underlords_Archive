// src: str ("player_regenerates_health" @ server.dll:0xf58c38);
//      globals (server.dll:0x11f8db0 g_GlobalStateManager, server.dll:0x125e630 gpGlobals);
//      callees (server.dll:0xbdaf90 ConVarRef::ConVarRef(IConVar*), 0xbdb1b0 ConVarRef::~ConVarRef,
//               0xb299e0 AllocPooledString).
// Reconstructed ConVar change callback for player_regenerates_health (server.dll:0x94ad10, 210 B).

#include "source2/server_multi_source.h"

class IConVar;

// src: public Source SDK tier1/convar.h ConVarRef (IConVar* ctor server.dll:0xbdaf90, dtor 0xbdb1b0)
class ConVarRef {
public:
    explicit ConVarRef(IConVar* pConVar); // src: server.dll:0xbdaf90
    ~ConVarRef();                         // src: server.dll:0xbdb1b0
    bool GetBool() const { return GetInt() != 0; }
    int GetInt() const { return m_pConVarState->m_nValue; }

    IConVar* m_pConVar;     // +0x00
    ConVar* m_pConVarState; // +0x08
};
static_assert(sizeof(ConVarRef) == 0x10, "ConVarRef size");

extern CUtlSymbolLarge AllocPooledString(const char* pszString); // src: server.dll:0xb299e0

enum GLOBALESTATE : uint8_t {
    GLOBAL_OFF = 0,
    GLOBAL_ON = 1,
    GLOBAL_DEAD = 2,
};

static inline const char* StringFromSymbol(const CUtlSymbolLarge& sym) {
    return sym.m_pString ? sym.m_pString : "";
}

static inline void GlobalEntity_SetState(const CUtlSymbolLarge& globalname, GLOBALESTATE state) {
    const char* pszName = StringFromSymbol(globalname);
    IGlobalStateManager* pGlobalState = &g_GlobalStateManager;
    pGlobalState->SetState(pGlobalState->GetIndex(pszName), state);
}

// src: guess - server.dll:0x94ad10 (210 B): ConVar change callback updating global state "player_regenerates_health"
void OnPlayerRegeneratesHealthChanged(IConVar* pVar, const char* pOldValue, float flOldValue) {
    ConVarRef var(pVar);
    IGlobalStateManager* pGlobalState = &g_GlobalStateManager;
    int nIndex = pGlobalState->GetIndex("player_regenerates_health");
    if (nIndex < 0) {
        pGlobalState->AddEntity("player_regenerates_health", gpGlobals->m_pszMapName,
                                var.GetBool() ? GLOBAL_ON : GLOBAL_OFF);
    } else {
        GlobalEntity_SetState(AllocPooledString("player_regenerates_health"),
                              var.GetBool() ? GLOBAL_ON : GLOBAL_OFF);
    }
}
