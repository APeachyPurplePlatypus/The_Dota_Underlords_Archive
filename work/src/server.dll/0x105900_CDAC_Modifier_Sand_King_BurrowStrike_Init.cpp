// src: RTTI CDAC_Modifier_Sand_King_BurrowStrike; keys src: str "appear_time", "x", "y", "z"
// guess: method name; reads the KV values into the modifier on creation.
#include "include/CDAC_Modifier.h"

class CDAC_Modifier_Sand_King_BurrowStrike : public CDAC_Modifier {
public:
    void ReadValues(KeyValues* pKV);

    float m_flX;       // +0x840 str "x"
    float m_flY;       // +0x844 str "y"
    float m_flZ;       // +0x848 str "z"
    bool m_bStarted;   // guess: cleared on create
};
static_assert(offsetof(CDAC_Modifier_Sand_King_BurrowStrike, m_flX) == 0x840, "layout");
static_assert(offsetof(CDAC_Modifier_Sand_King_BurrowStrike, m_bStarted) == 0x84c, "layout");

// server.dll:0x105900
void CDAC_Modifier_Sand_King_BurrowStrike::ReadValues(KeyValues* pKV)
{
    m_flThinkInterval = pKV->GetFloat("appear_time", 0.0f); // src: str
    m_flThinkTimeAccumulator = 0.0f;
    m_bStarted = false;
    float x = pKV->GetFloat("x", 0.0f);
    float y = pKV->GetFloat("y", 0.0f);
    float z = pKV->GetFloat("z", 0.0f);
    m_flX = x;
    m_flY = y;
    m_flZ = z;
}
