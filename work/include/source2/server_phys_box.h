#pragma once
// src: RTTI (.?AVCPhysBox@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPhysBox 0x8c0 [18 fields], CBaseEntity::m_flNavIgnoreUntilTime +0x414);
//      str ("Nav ignore = %s", "true", "false");
//      reads server_breakable.h read-only.
// Standalone Source 2 server CPhysBox header.

#include <stddef.h>
#include <stdint.h>

#include "server_breakable.h"
#include "server_physics_object.h"

struct CPhysBoxFmtBuf {
    uint8_t m_aData[0x110]; // +0x00..+0x110 // RULE-EXCEPTION: filler-member, opaque CFmtStrN<256> formatting buffer
};
static_assert(sizeof(CPhysBoxFmtBuf) == 0x110, "CPhysBoxFmtBuf size");

struct inputdata_t; // source2/variant.h
class CPropData;
class CPhysBoxDebugOverlay;
extern CPhysBoxDebugOverlay* g_pPhysBoxDebugOverlay; // src: server.dll:0x12b36a0
extern CPropData* g_pPropDataSystem;                 // src: server.dll:0x126e590
extern CGameEntitySystem* g_pGameEntitySystem;       // src: server.dll:0x12538a0

extern ConVar func_breakdmg_bullet;    // src: server.dll:0x127c4a0 str "func_breakdmg_bullet"
extern ConVar func_breakdmg_club;      // src: server.dll:0x127c530 str "func_breakdmg_club"
extern ConVar func_breakdmg_explosive; // src: server.dll:0x127c5c0 str "func_breakdmg_explosive"

int32_t Server_PhysBoxBaseDrawDebugTextOverlays(CBaseEntity* pSelf, uint64_t nBits, int32_t nFlags); // src: server.dll:0x844170
const char* Server_PhysBoxFormatText(CPhysBoxFmtBuf* pBuf, const char* pszFmt, ...);               // src: server.dll:0x0a2a90
void Server_PhysBoxAddEntityTextOverlay(CPhysBoxDebugOverlay* pOverlay, CBaseEntity* pEnt, int32_t nLine, const char* pszText, double flDuration, int32_t r, int32_t g, int32_t b, int32_t a); // src: server.dll:0x711620
int Server_PropDataParseFromBase(CPropData* pPropData, CBaseEntity* pProp, IBreakableWithPropData* pBreakable, const char* pszPropData, bool bUnknown); // src: server.dll:0x6e4b90
const char* Server_PhysBoxIdentityDebugName(const CEntityIdentity* pIdentity);                                                                           // src: server.dll:0xb155d0
void Server_PhysBoxApplySpawnKeyValues(CBaseModelEntity* pSelf, const CEntityKeyValues* pKV);                                                            // src: server.dll:0x704540

// ---- CPhysBox (schema server.dll.json: sizeof 0x8c0, 18 fields, inherits CBreakable / CBaseEntity) ----
enum { // public Source SDK physobj.h names; the bits are the shipped ones
    SF_PHYSBOX_NODAMAGE = 1 << 0,                     // 0x8d018e
    SF_BREAK_DONT_TAKE_PHYSICS_DAMAGE = 1 << 10,      // 0x8d025a
    SF_PHYSBOX_DEBRIS = 1 << 14,                      // 0x8d0412
    SF_PHYSBOX_MOTIONDISABLED = 1 << 15,              // 0x8d0849
    SF_PHYSBOX_ASLEEP = 1 << 20,                      // 0x8d0f6b, cleared at the first movement
    SF_PHYSBOX_PREVENT_PLAYER_TOUCH_ENABLE = 1 << 23, // 0x8d13d6
    SF_PHYSBOX_NAV_IGNORE = 1 << 24,                  // 0x8d06ab
};

class CPhysBox : public CBreakable {
public:
    typedef CBreakable BaseClass;
    bool HasSpawnFlags(uint32_t nFlags) const { return (m_spawnflags & nFlags) != 0; } // public Source SDK baseentity.h
    void Spawn(const CEntityKeyValues* pKeyValues) override;                  // slot 7, server.dll:0x8d0090 (1663 B)
    void UseInput(void* pInputData) override; // slot 115, server.dll:0x8d09e0 (236 B)
    void VPhysicsUpdate(IPhysicsObjectBody* pPhysics) override;                 // server.dll:0x8d0f50 (223 B)
    void VPhysicsCollision(int index, gamevcollisionevent_t* pEvent) override; // server.dll:0x8d1330 (230 B)
    bool CreateVPhysics() override;                                            // server.dll:0x8d0710 (561 B)
    int OnTakeDamage(const CTakeDamageInfo& info) override;            // server.dll:0x8d1750 (495 B)
    void EnableMotion();                                                       // server.dll:0x8d0d40 (216 B)
    int32_t DrawDebugTextOverlays(uint64_t nBits, int32_t nFlags); // server.dll:0x8d0ad0 (246 B)
    void InputWake(inputdata_t& inputdata);          // server.dll:0x8d0bd0 (170 B)
    void InputSleep(inputdata_t& inputdata);         // server.dll:0x8d0c80 (176 B)
    void InputDisableMotion(inputdata_t& inputdata); // server.dll:0x8d0e20
    void OnPhysGunPickup(CBasePlayer* pPhysGunUser, int reason) override; // server.dll:0x8d1030 (489 B)
    void OnPhysGunDrop(CBasePlayer* pPhysGunUser, int reason) override;   // server.dll:0x8d1220 (263 B)
    bool ShouldIgnoreDamage(const CTakeDamageInfo& info) override; // server.dll:0x8d1940 (87 B)
    void OnPostTakeDamage(const CTakeDamageInfo& info) override;   // slot 31 (+0xf8), server.dll:0x8d19a0 (602 B)

    int32_t m_damageType;                   // +0x710
    float m_massScale;                      // +0x714
    int32_t m_damageToEnableMotion;         // +0x718 (FIELD_INTEGER in the data description)
    float m_flForceToEnableMotion;          // +0x71c
    QAngle m_angPreferredCarryAngles;       // +0x720
    bool m_bNotSolidToWorld;                // +0x72c
    int32_t m_iExploitableByPlayer;         // +0x730
    float m_flTouchOutputPerEntityDelay;    // +0x734
    CEntityOutput m_OnDamaged;              // +0x738
    CEntityOutput m_OnAwakened;             // +0x760
    CEntityOutput m_OnMotionEnabled;        // +0x788
    CEntityOutput m_OnPhysGunPickup;        // +0x7b0
    CEntityOutput m_OnPhysGunPunt;          // +0x7d8
    CEntityOutput m_OnPhysGunOnlyPickup;    // +0x800
    CEntityOutput m_OnPhysGunDrop;          // +0x828
    CEntityOutput m_OnPlayerUse;            // +0x850
    CEntityOutput m_OnStartTouch;           // +0x878
    CHandle<CBasePlayer> m_hCarryingPlayer; // +0x8a0
    uint8_t m_nTail8a4[0x1c];               // +0x8a4 // RULE-EXCEPTION: filler-member, not in the schema and no reader found
};
static_assert(offsetof(CPhysBox, m_damageType) == 0x710, "CPhysBox::m_damageType");
static_assert(offsetof(CPhysBox, m_OnAwakened) == 0x760, "CPhysBox::m_OnAwakened");
static_assert(offsetof(CPhysBox, m_hCarryingPlayer) == 0x8a0, "CPhysBox::m_hCarryingPlayer");
static_assert(sizeof(CPhysBox) == 0x8c0, "CPhysBox size");
