// src: RTTI C_DAC_NPC_AnimState_TeleportIn - finishes teleport-in state when end time reached (client.dll:0x62c8b0, 144 B)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <cstdint>

struct CGlobalVarsBase {
    float m_flRealTime;           // +0x00
    int32_t m_nFrameCount;        // +0x04
    float m_flAbsFrameTime;       // +0x08
    float m_flAbsFrameStartTime;  // +0x0c
    float m_flCurTime;            // +0x10
    uint8_t m_Fields14[0x14];
    void (*m_pfnUpdateTime)(int); // +0x28
    bool m_bInSimMode;            // +0x30
    bool m_bTimeLocked;           // +0x31

    float GetCurTime() const {
        if (!m_bTimeLocked && !m_bInSimMode && m_pfnUpdateTime) {
            m_pfnUpdateTime(1);
        }
        return m_flCurTime;
    }
};

extern CGlobalVarsBase* gpGlobals;

class C_DAC_NPC_Owner {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot2D() = 0;
    virtual void Slot2E() = 0;
    virtual void Slot2F() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot3A() = 0;
    virtual void Slot3B() = 0;
    virtual void Slot3C() = 0;
    virtual void Slot3D() = 0;
    virtual void Slot3E() = 0;
    virtual void Slot3F() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot4A() = 0;
    virtual void Slot4B() = 0;
    virtual void Slot4C() = 0;
    virtual void Slot4D() = 0;
    virtual void Slot4E() = 0;
    virtual void Slot4F() = 0;
    virtual void Slot50() = 0;
    virtual void OnTeleportInFinished() = 0; // +0x288
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot5A() = 0;
    virtual void Slot5B() = 0;
    virtual void Slot5C() = 0;
    virtual void Slot5D() = 0;
    virtual void Slot5E() = 0;
    virtual void Slot5F() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void Slot68() = 0;
    virtual void Slot69() = 0;
    virtual void Slot6A() = 0;
    virtual void Slot6B() = 0;
    virtual void Slot6C() = 0;
    virtual void Slot6D() = 0;
    virtual void Slot6E() = 0;
    virtual void Slot6F() = 0;
    virtual void Slot70() = 0;
    virtual void Slot71() = 0;
    virtual void Slot72() = 0;
    virtual void Slot73() = 0;
    virtual void Slot74() = 0;
    virtual void Slot75() = 0;
    virtual void Slot76() = 0;
    virtual void Slot77() = 0;
    virtual void Slot78() = 0;
    virtual void Slot79() = 0;
    virtual void Slot7A() = 0;
    virtual void Slot7B() = 0;
    virtual void Slot7C() = 0;
    virtual void Slot7D() = 0;
    virtual void Slot7E() = 0;
    virtual void Slot7F() = 0;
    virtual void Slot80() = 0;
    virtual void Slot81() = 0;
    virtual void Slot82() = 0;
    virtual void Slot83() = 0;
    virtual void Slot84() = 0;
    virtual void Slot85() = 0;
    virtual void Slot86() = 0;
    virtual void Slot87() = 0;
    virtual void Slot88() = 0;
    virtual void Slot89() = 0;
    virtual void Slot8A() = 0;
    virtual void Slot8B() = 0;
    virtual void Slot8C() = 0;
    virtual void Slot8D() = 0;
    virtual void Slot8E() = 0;
    virtual void Slot8F() = 0;
    virtual void Slot90() = 0;
    virtual void Slot91() = 0;
    virtual void Slot92() = 0;
    virtual void Slot93() = 0;
    virtual void Slot94() = 0;
    virtual void Slot95() = 0;
    virtual void Slot96() = 0;
    virtual void Slot97() = 0;
    virtual void Slot98() = 0;
    virtual void Slot99() = 0;
    virtual void Slot9A() = 0;
    virtual void Slot9B() = 0;
    virtual void Slot9C() = 0;
    virtual void Slot9D() = 0;
    virtual void Slot9E() = 0;
    virtual void Slot9F() = 0;
    virtual void SlotA0() = 0;
    virtual void SlotA1() = 0;
    virtual void SlotA2() = 0;
    virtual void SlotA3() = 0;
    virtual void SlotA4() = 0;
    virtual void SlotA5() = 0;
    virtual void SlotA6() = 0;
    virtual void SlotA7() = 0;
    virtual void SlotA8() = 0;
    virtual void SlotA9() = 0;
    virtual void SlotAA() = 0;
    virtual void SlotAB() = 0;
    virtual void SlotAC() = 0;
    virtual void SlotAD() = 0;
    virtual void SlotAE() = 0;
    virtual void SlotAF() = 0;
    virtual void SlotB0() = 0;
    virtual void SlotB1() = 0;
    virtual void SlotB2() = 0;
    virtual void SlotB3() = 0;
    virtual void SlotB4() = 0;
    virtual void SetEffects(uint32_t nEffects) = 0; // +0x5a8

    uint8_t m_BaseFields[0x3b0 - sizeof(void*)];
    uint32_t m_fEffects; // +0x3b0
};

class C_DAC_NPC_AnimState_TeleportIn {
public:
    virtual void Destroy() = 0;
    // src: guess - advances teleport-in anim state and returns nullptr once complete (client.dll:0x62c8b0, 144 B)
    C_DAC_NPC_AnimState_TeleportIn* Update();

    C_DAC_NPC_Owner* m_pOwner; // +0x08
    uint8_t m_StateFields[0x0c];
    float m_flEndTime;         // +0x1c
};

// client.dll:0x62c8b0 (144 B)
C_DAC_NPC_AnimState_TeleportIn* C_DAC_NPC_AnimState_TeleportIn::Update() {
    if (m_flEndTime > 0.0f && gpGlobals && m_flEndTime <= gpGlobals->GetCurTime()) {
        C_DAC_NPC_Owner* pOwner = m_pOwner;
        pOwner->SetEffects(pOwner->m_fEffects & ~0x20u);
        pOwner->OnTeleportInFinished();
        return nullptr;
    }
    return this;
}
