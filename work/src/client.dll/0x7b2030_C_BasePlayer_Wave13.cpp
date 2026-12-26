// src: RTTI (.?AVC_BasePlayer@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BasePlayer methods (7 RVAs in client.dll):
//   ForwardActiveWeaponEvent (0x7b4f00, 117 B), CheckInEyeObserver (0x7dd140, 127 B),
//   GetAimForwardVector (0x7df820, 128 B), SwitchToWeaponIfAllowed (0x7b2d40, 138 B),
//   ComputeDefaultFOV (0x7b5300, 146 B), GetPlayerMins (0x7b18e0, 179 B),
//   GetPlayerMaxs (0x7b19a0, 179 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct PlayerViewVectors_t {
    Vector m_vView;             // +0x00
    Vector m_vHullMin;          // +0x0c
    Vector m_vHullMax;          // +0x18
    Vector m_vDuckHullMin;      // +0x24
    Vector m_vDuckHullMax;      // +0x30
    Vector m_vDuckView;         // +0x3c
    Vector m_vObsHullMin;       // +0x48
    Vector m_vObsHullMax;       // +0x54
};
static_assert(offsetof(PlayerViewVectors_t, m_vHullMin) == 0x0c, "m_vHullMin offset");
static_assert(offsetof(PlayerViewVectors_t, m_vObsHullMax) == 0x54, "m_vObsHullMax offset");

class IPlayerGameRules {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
    virtual int32_t GetDefaultFOV();                     // slot 38 (+0x130)
    virtual const PlayerViewVectors_t* GetViewVectors(); // slot 39 (+0x138)
};
extern IPlayerGameRules* g_pPlayerGameRules;            // src: client.dll:0x118eac0
extern PlayerViewVectors_t g_DefaultPlayerViewVectors;  // src: client.dll:0x10b50c0

struct SplitScreenInputState_t {
    bool m_bBlockMouse;           // +0x00
    bool m_bThirdPerson;          // +0x01
    uint8_t m_OpaqueTail[0x10e];  // +0x02..+0x110 // RULE-EXCEPTION: filler-member, opaque per-slot splitscreen state (stride 0x110)
};
static_assert(sizeof(SplitScreenInputState_t) == 0x110, "SplitScreenInputState_t size");

extern C_BasePlayer* g_pLocalPlayerZero;              // src: client.dll:0x11622d8
extern SplitScreenInputState_t g_SplitScreenStates[]; // src: client.dll:0x1158ad8

struct CPlayerWave13Helpers {
    static void BaseWeaponEvent136(C_BasePlayer* pPlayer, void* pA, void* pB, int nC);               // src: client.dll:0x2608b0
    static void AngleVectors(const QAngle& angles, Vector* pForward, Vector* pRight, Vector* pUp);   // src: client.dll:0xad5b70
};

// client.dll:0x7b4f00 (117 B)
void C_BasePlayer::ForwardActiveWeaponEvent(void* pA, void* pB, int nC) {
    if (GetActiveWeapon()) {
        GetActiveWeapon()->OnWeaponEvent136(pA, pB, nC);
    } else {
        CPlayerWave13Helpers::BaseWeaponEvent136(this, pA, pB, nC);
    }
}

// client.dll:0x7dd140 (127 B)
int C_BasePlayer::CheckInEyeObserver() {
    C_BasePlayer* pLocal = g_pLocalPlayerZero;
    if (pLocal &&
        pLocal->GetObserverMode() != 0 &&
        pLocal->GetObserverMode() == 4 &&
        pLocal->GetObserverTarget() == this &&
        !g_SplitScreenStates[pLocal->m_nSplitScreenSlot].m_bThirdPerson) {
        OnInEyeObserverCheck();
    }
    return 0;
}

// client.dll:0x7df820 (128 B)
Vector C_BasePlayer::GetAimForwardVector() {
    QAngle angView = GetViewAnglesWithFlag(0);
    const QAngle& angPunch = m_Local.m_vecPunchAngle.Get();
    QAngle angTotal;
    angTotal.x = angView.x + angPunch.x;
    angTotal.y = angView.y + angPunch.y;
    angTotal.z = angView.z + angPunch.z;
    Vector vecForward;
    CPlayerWave13Helpers::AngleVectors(angTotal, &vecForward, nullptr, nullptr);
    return vecForward;
}

// client.dll:0x7b2d40 (138 B)
void C_BasePlayer::SwitchToWeaponIfAllowed(C_BaseCombatWeapon* pWeapon) {
    if (GetObserverMode() != 0) {
        return;
    }
    if (!CanSwitchToWeapon(pWeapon)) {
        return;
    }
    if (GetActiveWeapon()) {
        if (!GetActiveWeapon()->CanHolster()) {
            return;
        }
        if (*reinterpret_cast<uint8_t*>(&m_fOnTarget) != 0) {
            *reinterpret_cast<uint8_t*>(&m_fOnTarget) = 0;
        }
    }
    Weapon_Switch(pWeapon, 0);
}

// client.dll:0x7b5300 (146 B)
float C_BasePlayer::ComputeDefaultFOV() {
    if (GetObserverMode() == 4) {
        C_BaseEntity* pTarget = GetObserverTarget();
        if (pTarget && pTarget->IsPlayer()) {
            C_BasePlayer* pObsPlayer = static_cast<C_BasePlayer*>(pTarget);
            if (pObsPlayer->GetObserverMode() == 0) {
                return pObsPlayer->GetDefaultFOV();
            }
        }
    }
    int32_t nFov = static_cast<int32_t>(m_iDefaultFOV);
    if (nFov == 0) {
        nFov = g_pPlayerGameRules->GetDefaultFOV();
    }
    return static_cast<float>(nFov);
}

static inline const PlayerViewVectors_t* GetPlayerViewVectors() {
    if (g_pPlayerGameRules) {
        return g_pPlayerGameRules->GetViewVectors();
    }
    return &g_DefaultPlayerViewVectors;
}

// client.dll:0x7b18e0 (179 B)
const Vector C_BasePlayer::GetPlayerMins() const {
    if (GetObserverMode() != 0) {
        return GetPlayerViewVectors()->m_vObsHullMin;
    }
    if (m_fFlags & 2u) {
        return GetPlayerViewVectors()->m_vDuckHullMin;
    }
    return GetPlayerViewVectors()->m_vHullMin;
}

// client.dll:0x7b19a0 (179 B)
const Vector C_BasePlayer::GetPlayerMaxs() const {
    if (GetObserverMode() != 0) {
        return GetPlayerViewVectors()->m_vObsHullMax;
    }
    if (m_fFlags & 2u) {
        return GetPlayerViewVectors()->m_vDuckHullMax;
    }
    return GetPlayerViewVectors()->m_vHullMax;
}
