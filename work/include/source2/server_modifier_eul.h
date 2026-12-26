#pragma once
// src: RTTI (.?AVCDAC_Modifier_Eul_Debuff@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x25e560, 0x25e8c0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDAC_Modifier_Eul_Debuff game header.

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "dac_modifier.h"
#include "server_entities.h"

struct CEulSceneNode {
    uint8_t m_Opaque00[0x108]; // +0x000..+0x108 // RULE-EXCEPTION: filler-member, opaque CGameSceneNode prefix before m_vecAbsOrigin (+0x108)
    Vector m_vecAbsOrigin;     // +0x108
};
static_assert(offsetof(CEulSceneNode, m_vecAbsOrigin) == 0x108, "CEulSceneNode::m_vecAbsOrigin");

void Server_EulEnsureAbsTransform(CEulSceneNode* pNode);                // src: server.dll:0x0b49a0
void Server_EulSetAbsOrigin(CGameSceneNode* pNode, const Vector* pPos); // src: server.dll:0x759bd0

void Server_EulSetAbsAngles(CGameSceneNode* node, const QAngle* angles); // src: server.dll:0x759ea0

// ---- CDAC_Modifier_Eul_Debuff (server.dll game modifier; vtable 0xd5f4c8) ----
class CDAC_Modifier_Eul_Debuff : public CDAC_Modifier {
public:
    bool UpdateMotion(float flDeltaTime) override;                           // slot 21, server.dll:0x25e560 (268 B)
    void OnCreated(KeyValues* pKV) override;                                 // slot 68, server.dll:0x25ea70 (219 B)
    virtual void UpdateHorizontalMotion(CBaseEntity* pParent, float dt);     // slot 93, server.dll:0x25e670 (579 B)
    virtual void UpdateVerticalMotion(CBaseEntity* pParent, float dt);       // slot 94, server.dll:0x25e8c0 (195 B)
    // src: schema enum modifierfunction MODIFIER_PROPERTY_OVERRIDE_ANIMATION_WEIGHT; registered at +0x440 by 0x25eec0
    CModifierFunctionResult FUN_25e9b0(const CModifierParams& params);       // server.dll:0x25e9b0 (165 B)

    int32_t m_nSupportAspdSlow; // +0x840 str "support_aspd_slow"
    float m_flSupportDuration;  // +0x844 str "support_duration"
    float m_flRampStartTime;    // +0x848 guess: name; the animation weight handler 0x25e9b0 measures the elapsed time from it
    Vector m_vStartOrigin;      // +0x84c the parent's origin when the modifier was created (0x25ea70)
    float m_flElapsed;          // +0x858 guess: name; slot 93 adds the time step
    float m_flScale;            // +0x85c guess: name; 0..1, how far the unit is lifted
};
static_assert(offsetof(CDAC_Modifier_Eul_Debuff, m_vStartOrigin) == 0x84c, "Eul::m_vStartOrigin");
static_assert(offsetof(CDAC_Modifier_Eul_Debuff, m_flElapsed) == 0x858, "Eul::m_flElapsed");
static_assert(offsetof(CDAC_Modifier_Eul_Debuff, m_flScale) == 0x85c, "Eul::m_flScale");
static_assert(sizeof(CDAC_Modifier_Eul_Debuff) == 0x860, "Eul size"); // src: allocation in the factory
