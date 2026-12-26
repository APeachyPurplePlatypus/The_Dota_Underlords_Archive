// What kind of disable a modifier is, for the unit's status display.
// src: RTTI and vtable slot 88 of the modifier classes; server.dll:0x2a4a20 (base), 0xecb10 (override)
// The recorded row of 0x2a4a20 belongs to dac_modifier_r47.cpp, which has the same body on a private class.

#include "../server.dll/include/dac_modifier_events.h"

// guess: all names; the values are the ones returned by server.dll:0x2a4a20.
enum ModifierStatusType_t {
    MODIFIER_STATUS_HIDDEN = 0,
    MODIFIER_STATUS_BANISHED = 1,
    MODIFIER_STATUS_ASLEEP = 2,
    MODIFIER_STATUS_STUNNED = 3,
    MODIFIER_STATUS_HEXED = 4,
    MODIFIER_STATUS_TAUNTED = 5,
    MODIFIER_STATUS_FEARED = 6,
    MODIFIER_STATUS_MUTED = 8,
    MODIFIER_STATUS_SILENCED = 9,
    MODIFIER_STATUS_ROOTED = 10,
    MODIFIER_STATUS_DISARMED = 11,
    MODIFIER_STATUS_BROKEN = 12,
    MODIFIER_STATUS_NONE = 13,
};

// String tokens of modifier names (tier1/utlstringtoken.h: MurmurHash2 of the lower-case name, seed 0x31415926).
// guess: that the source hashes the names at compile time.
const uint32_t k_nTokenEchoStomp = 0x1db75aa8;         // "modifier_elder_titan_echo_stomp"
const uint32_t k_nTokenDisruption = 0xc82a221c;        // "modifier_shadow_demon_disruption"
const uint32_t k_nTokenAstralImprisonment = 0x952f170c; // "modifier_obsidian_destroyer_astral_imprisonment_prison"
const uint32_t k_nTokenBerserkersCall = 0xed0916d4;    // "modifier_axe_berserkers_call"
const uint32_t k_nTokenDuel = 0x64f1b233;              // "modifier_legion_commander_duel"
const uint32_t k_nTokenWintersCurse = 0x27ef91c6;      // "modifier_winter_wyvern_winters_curse"
const uint32_t k_nTokenWillOWisp = 0x4d743f53;         // "modifier_keeper_of_the_light_will_o_wisp"
const uint32_t k_nTokenSavageRoar = 0xe33b43c7;        // "modifier_lone_druid_savage_roar"
const uint32_t k_nTokenTerrorize = 0x49f0c460;         // "modifier_dark_willow_debuff_fear"
const uint32_t k_nTokenScreamOfPain = 0x6d98b93b;      // "modifier_queenofpain_scream_of_pain_fear"
const uint32_t k_nTokenSinisterGaze = 0x9a1eecfa;      // "modifier_lich_sinister_gaze"

static inline bool HasState(const CModifierStateFlags& states, modifierstate eState) {
    return ((states.m_nEnabledStates >> eState) & 1) != 0;
}

// server.dll:0x2a4a20
int CDAC_Modifier::GetModifierStatusType() {
    CModifierStateFlags states = { 0, 0 };
    CheckState(&states);
    if (HasState(states, MODIFIER_STATE_NO_HEALTH_BAR)) {
        return MODIFIER_STATUS_HIDDEN;
    }
    if (!IsDebuff()) {
        return MODIFIER_STATUS_NONE;
    }
    if (HasState(states, MODIFIER_STATE_NIGHTMARED) || m_classToken.m_nHashCode == k_nTokenEchoStomp) {
        return MODIFIER_STATUS_ASLEEP;
    }
    if (m_classToken.m_nHashCode == k_nTokenDisruption || m_classToken.m_nHashCode == k_nTokenAstralImprisonment) {
        return MODIFIER_STATUS_BANISHED;
    }
    if (HasState(states, MODIFIER_STATE_HEXED)) {
        return MODIFIER_STATUS_HEXED;
    }
    if (HasState(states, MODIFIER_STATE_STUNNED)) {
        return MODIFIER_STATUS_STUNNED;
    }
    if (m_classToken.m_nHashCode == k_nTokenBerserkersCall || m_classToken.m_nHashCode == k_nTokenDuel || m_classToken.m_nHashCode == k_nTokenWintersCurse) {
        return MODIFIER_STATUS_TAUNTED;
    }
    if (m_classToken.m_nHashCode == k_nTokenWillOWisp) {
        return MODIFIER_STATUS_ASLEEP;
    }
    if (m_classToken.m_nHashCode == k_nTokenSavageRoar || m_classToken.m_nHashCode == k_nTokenTerrorize || m_classToken.m_nHashCode == k_nTokenScreamOfPain
        || m_classToken.m_nHashCode == k_nTokenSinisterGaze) {
        return MODIFIER_STATUS_FEARED;
    }
    if (HasState(states, MODIFIER_STATE_MUTED)) {
        return MODIFIER_STATUS_MUTED;
    }
    if (HasState(states, MODIFIER_STATE_ROOTED)) {
        return MODIFIER_STATUS_ROOTED;
    }
    if (HasState(states, MODIFIER_STATE_SILENCED)) {
        return MODIFIER_STATUS_SILENCED;
    }
    if (HasState(states, MODIFIER_STATE_DISARMED)) {
        return MODIFIER_STATUS_DISARMED;
    }
    if (HasState(states, MODIFIER_STATE_PASSIVES_DISABLED)) {
        return MODIFIER_STATUS_BROKEN;
    }
    return MODIFIER_STATUS_NONE;
}

class CDAC_Modifier_Weaver_Shukuchi : public CDAC_Modifier {
public:
    int GetModifierStatusType() override; // src: server.dll:0xecb10
};

int CDAC_Modifier_Weaver_Shukuchi::GetModifierStatusType() {
    return MODIFIER_STATUS_NONE;
}
