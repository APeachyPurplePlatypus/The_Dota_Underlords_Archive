// src: RTTI CDAC_Modifier_Enno_EscapeArtist (CDAC_Modifier vtable slot 68, +0x220, OnCreated(KeyValues*));
//      str "escape_health_pct_1", "escape_health_pct_2", "escape_health_pct_3", "escape_length_out",
//      "escape_length_in", "stun_duration"; schema CDAC_Modifier (m_flThinkInterval +0x90, m_flThinkTimeAccumulator +0x94).
// The escape artist keeps its three health thresholds in a list; each AddToTail (with its Grow path) is inlined,
// which the game area recipe's /Ob3 does (r4 lever A, work/notes/levers-r4.md).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast (work/notes/recipe-adoption-2026-11-28.md).
// Draft origin: work/cal/w202/src/enno.cpp (w202), now on the shared KeyValues / CDAC_Modifier headers.

#include "../../include/source2/tier1/kv3.h"
#include "../../include/source2/tier1/keyvalues.h"
#include "../../include/source2/dac_modifier.h"

// ---- CDAC_Modifier_Enno_EscapeArtist (server.dll:0x382b70, 827 B) ----
class CDAC_Modifier_Enno_EscapeArtist : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // vtable slot 68 (+0x220)

    CUtlVectorKV3<int> m_vecEscapeHealthPct; // +0x840 "escape_health_pct_1".."escape_health_pct_3"
    float m_flStunDuration;                   // +0x858 "stun_duration"
    float m_flEscapeLengthOut;                // +0x85c "escape_length_out"
    float m_flEscapeLengthIn;                 // +0x860 "escape_length_in"
};
static_assert(offsetof(CDAC_Modifier_Enno_EscapeArtist, m_vecEscapeHealthPct) == 0x840, "m_vecEscapeHealthPct");
static_assert(offsetof(CDAC_Modifier_Enno_EscapeArtist, m_flStunDuration) == 0x858, "m_flStunDuration");
static_assert(offsetof(CDAC_Modifier_Enno_EscapeArtist, m_flEscapeLengthIn) == 0x860, "m_flEscapeLengthIn");

void CDAC_Modifier_Enno_EscapeArtist::OnCreated(KeyValues* pKV)
{
    m_vecEscapeHealthPct.AddToTail(pKV->GetInt("escape_health_pct_1", 0));
    m_vecEscapeHealthPct.AddToTail(pKV->GetInt("escape_health_pct_2", 0));
    m_vecEscapeHealthPct.AddToTail(pKV->GetInt("escape_health_pct_3", 0));
    m_flEscapeLengthOut = pKV->GetFloat("escape_length_out", 0.0f);
    m_flEscapeLengthIn = pKV->GetFloat("escape_length_in", 0.0f);
    m_flStunDuration = pKV->GetFloat("stun_duration", 0.0f);
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
}
