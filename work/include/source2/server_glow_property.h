#pragma once
// The glow state of a model entity (CBaseModelEntity::m_Glow, +0x550).
// src: RTTI .?AVCGlowProperty@@ (vtable server.dll:0xf2a0c0); schema CGlowProperty (server.dll.json: sizeof 0x48).
// The networked members report through slot 1; a source defines GAME_DLL before its first include (networkvar.h).
#ifndef GAME_DLL
#error "define GAME_DLL before the first include: networkvar.h picks the server form of CNetworkVar with it"
#endif
#include "source2/networkvar.h"
#include "source2/server_entities.h"

// src: public Source SDK color.h, one 32-bit value on comparison and assignment. guess: name
struct GlowColor32 {
    GlowColor32() {}
    GlowColor32(int r, int g, int b, int a) {
        m_Channels[0] = static_cast<uint8_t>(r);
        m_Channels[1] = static_cast<uint8_t>(g);
        m_Channels[2] = static_cast<uint8_t>(b);
        m_Channels[3] = static_cast<uint8_t>(a);
    }
    uint32_t GetRawColor() const { return m_nRaw; }
    union {
        uint8_t m_Channels[4];
        uint32_t m_nRaw;
    };
};

// guess: class name (the shipped one is CGlowProperty, which client_entities.h declares for the client module without the slots).
class CServerGlowProperty {
public:
    typedef CServerGlowProperty ThisClass;

    virtual void GlowSlot0();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1 (+0x08)

    // src: server.dll:0x707580
    void StopGlowing() {
        m_iGlowType = 0;
        m_bGlowing = false;
    }

    Vector m_fGlowColor;                        // +0x08
    int32_t m_iGlowTeam;                        // +0x14
    uint8_t m_Opaque18[0x18];                   // +0x18..+0x30 // RULE-EXCEPTION: filler-member, two material handles that this header's users do not read
    CNetworkVar(int32_t, m_iGlowType);          // +0x30
    CNetworkVar(int32_t, m_nGlowRange);         // +0x34
    CNetworkVar(int32_t, m_nGlowRangeMin);      // +0x38
    CNetworkVar(uint32_t, m_glowColorOverride); // +0x3c (a Color)
    bool m_bFlashing;                           // +0x40
    bool m_bGlowing;                            // +0x41
};
static_assert(offsetof(CServerGlowProperty, m_iGlowType) == 0x30, "CServerGlowProperty::m_iGlowType");
static_assert(offsetof(CServerGlowProperty, m_glowColorOverride) == 0x3c, "CServerGlowProperty::m_glowColorOverride");
static_assert(sizeof(CServerGlowProperty) == 0x48, "CServerGlowProperty size");

// CBaseModelEntity declares m_Glow as raw bytes.
inline CServerGlowProperty* EntityGlow(CBaseModelEntity* pEntity) {
    static_assert(sizeof(pEntity->m_Glow) == sizeof(CServerGlowProperty), "CBaseModelEntity::m_Glow size");
    return reinterpret_cast<CServerGlowProperty*>(pEntity->m_Glow);
}
