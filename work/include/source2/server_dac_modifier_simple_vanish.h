#pragma once
#include "dac_modifier.h"
#include "mathlib/vector.h"

// src: RTTI CDAC_Modifier_Assassin_SimpleVanish (vtable 0xcc2828, 98 slots): five own virtuals after CDAC_Modifier's 93.
// The base returns nullptr from 93..96 and a float constant from 97; the spirit jump overrides 93 and 95 with the
// teleport particle name. guess: all five names (93 / 95 from the override bodies; 94 / 96 / 97 have no evidence yet).
class CDAC_Modifier_Assassin_SimpleVanish : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x18d460
    void OnDestroy() override; // server.dll:0x18d930

    // src: guess - server.dll:0x2a4660 resolves m_hParent and checks m_bIsDACNPC.
    CDAC_NPC* GetParent() const;

    virtual const char* GetVanishParticleName();   // 93: 0x95270 nullptr
    virtual const char* GetVanishSoundName();      // 94: 0x95270 nullptr
    virtual const char* GetAppearParticleName();   // 95: 0x95270 nullptr
    virtual const char* GetAppearSoundName();      // 96: 0x95270 nullptr
    virtual float GetVanishDuration();             // 97: 0xc8e80 float constant 0xfb60d4

    // src: server.dll:0x18d460 (OnCreated) and 0x18d930 (OnDestroy). guess: names
    Vector m_vVanishOrigin;    // +0x840
    int32_t m_nVanishParticle; // +0x84c
};
static_assert(sizeof(CDAC_Modifier_Assassin_SimpleVanish) == 0x850, "CDAC_Modifier_Assassin_SimpleVanish size");
