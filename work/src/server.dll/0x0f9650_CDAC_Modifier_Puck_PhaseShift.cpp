// src: RTTI CDAC_Modifier_Puck_PhaseShift
// RVA 0x0f9650 (server.dll), 84 bytes.

// Unattributed kv-lookup helper at 0xbe0910: this=pKV (rcx), name (rdx), default (xmm2) -> float (xmm0).
class CDAC_ModifierInitKV {
public:
    float GetFloat(const char* pName, float flDefault);
};

class CDAC_Modifier_Puck_PhaseShift {
public:
    void* m_pVFTable;            // 0x000
    char m_Unreferenced[0x838];  // 0x008..0x83F inherited modifier state, not touched by this function
    float m_flCooldown;          // 0x840
    float m_flShiftDuration;     // 0x844

    void OnCreated(CDAC_ModifierInitKV* pInit);
};

void CDAC_Modifier_Puck_PhaseShift::OnCreated(CDAC_ModifierInitKV* pInit) {
    if (pInit == nullptr)
        return;
    m_flCooldown = pInit->GetFloat("cooldown", 0.0f);          // movss [this+0x840]
    m_flShiftDuration = pInit->GetFloat("shift_duration", 0.0f); // movss [this+0x844]
}
