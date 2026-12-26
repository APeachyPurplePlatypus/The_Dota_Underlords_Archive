#pragma once
// src: RTTI .?AVCDCGGameMovement@@ / .?AVCGameMovement@@ / .?AVIGameMovement@@ (client.dll;
//      CDCGGameMovement vtable 0xe57da8, 85 slots; IGameMovement vtable 0xe58058, 11 slots; the one object is the
//      statically initialised global at client.dll:0x10b38d0, 0x950 bytes).
// Client build of the Source 2 game/shared/gamemovement.h declarations (class text in gamemovement.h, shared with
// server_gamemovement.h). Moved from work/src/client.dll/include/w182_gamemovement.h (2026-11-29, cl1), which now
// forwards here.

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

// game/client/c_baseplayer.h: client code names the player class through this define.
#define CBasePlayer C_BasePlayer

// ---- tier1 ConVar (layout verified in server.dll, see work/include/source2/server_entities.h) ----
class ConVar {
public:
    float GetFloat() const { return m_pParent->m_fValue; }
    int GetInt() const { return m_pParent->m_nValue; }

    void* m_pVTable;               // +0x00
    ConVar* m_pNext;               // +0x08
    bool m_bRegistered;            // +0x10
    const char* m_pszName;         // +0x18
    const char* m_pszHelpString;   // +0x20
    uint64_t m_nFlags;             // +0x28
    void* m_pChangeCallback;       // +0x30
    ConVar* m_pParent;             // +0x38
    const char* m_pszDefaultValue; // +0x40
    const char* m_pszString;       // +0x48
    uint32_t m_StringLength;       // +0x50
    float m_fValue;                // +0x54
    int32_t m_nValue;              // +0x58
};
static_assert(offsetof(ConVar, m_pParent) == 0x38, "ConVar::m_pParent");
static_assert(offsetof(ConVar, m_fValue) == 0x54, "ConVar::m_fValue");

extern CGlobalVarsClient* gpGlobals; // src: client.dll:0x105fa28 (SDK name of the object client_entities.h calls g_pClientGlobalVars)
// Client-side CNetworkVar assignment: store only when the value changes (the shared client entity header declares the
// networked members as plain values; game-movement code assigns them through this helper, e.g. FinishUnDuckJump
// client.dll:0x85fd30, CanUnDuckJump 0x860600). Moved here from the FinishUnDuckJump source (2026-11-29, cl1).
template <class T>
inline void SetNetworkedValue(T& var, const T& val) {
    if (var != val) {
        var = val;
    }
}

extern ConVar sv_airaccelerate; // src: str "sv_airaccelerate" (client.dll dyninit 0x050650, object 0x1173c70)
extern ConVar sv_friction;      // src: client.dll object 0x1173fd0 (Friction 0x8599c0)
extern ConVar sv_stopspeed;     // src: client.dll object 0x11736d0 (Friction 0x8599c0)
extern ConVar sv_maxspeed;      // src: client.dll object 0x1173b50 (ProcessMovement 0x858474)
extern ConVar sv_gravity;       // src: client.dll object 0x1173640 (FinishGravity 0x859b80 reads its parent's value)
extern ConVar sv_accelerate;    // src: str "sv_accelerate" client.dll object 0x1173be0 (FullTossMove 0x8615f5)

// ---- game rules view vectors (Source SDK game/shared/gamerules.h: GetViewVectors() / VEC_* macros) ----
#include "client_game_rules.h"

inline const CViewVectors* GetViewVectors()
{
    return g_pGameRules ? g_pGameRules->GetViewVectors() : &g_DefaultViewVectors;
}
#define VEC_VIEW (GetViewVectors()->m_vView)
#define VEC_DUCK_VIEW (GetViewVectors()->m_vDuckView)
#define VEC_HULL_MIN (GetViewVectors()->m_vHullMin)
#define VEC_HULL_MAX (GetViewVectors()->m_vHullMax)
#define VEC_DUCK_HULL_MIN (GetViewVectors()->m_vDuckHullMin)
#define VEC_DUCK_HULL_MAX (GetViewVectors()->m_vDuckHullMax)

#include "gamemovement.h"
