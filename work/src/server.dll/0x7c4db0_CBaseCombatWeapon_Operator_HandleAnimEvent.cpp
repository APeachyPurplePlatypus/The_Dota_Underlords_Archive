// src: RTTI .?AVCBaseCombatWeapon@@ slot 396; public Source SDK basecombatweapon_shared.cpp Operator_HandleAnimEvent.
#include "source2/server_combat_weapon.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/tier1/kv3.h"
#include "source2/server_anim_event.h"

extern "C" __declspec(dllimport) void DevWarning(int nLevel, const char* pMsg, ...); // src: tier0.dll

struct WeaponSoundName_t { // guess: name
    const char* m_pszName;
    int32_t m_nSound;
};
extern WeaponSoundName_t g_WeaponSoundNames[]; // src: server.dll:0x1161d50 ("empty", "single_shot", ...)

// src: public Source SDK weapon_parse.cpp GetWeaponSoundFromString
inline int GetWeaponSoundFromString(const char* pszString) {
    const WeaponSoundName_t* pEntry = g_WeaponSoundNames;
    for (; pEntry->m_pszName; ++pEntry) {
        if (pszString && !V_stricmp_fast(pszString, pEntry->m_pszName))
            break;
    }
    return pEntry->m_nSound; // the last entry has no name
}

inline const char* EntityClassname(CBaseEntity* pEntity) {
    return pEntity->m_pEntity->m_designerName ? pEntity->m_pEntity->m_designerName : "";
}

// server.dll:0x7c4db0 (337 B)
void CBaseCombatWeapon::Operator_HandleAnimEvent(animevent_t* pEvent, CBaseCombatCharacter* pOperator) {
    if (pEvent->type & AE_TYPE_NEWEVENTSYSTEM) {
        if (pEvent->event == AE_NPC_WEAPON_FIRE) {
            bool bSecondary = pEvent->options->GetMemberBool(CKV3MemberName(0x45f65cabu, "secondary"), false);
            Operator_ForceNPCFire(pOperator, bSecondary, false);
            return;
        } else if (pEvent->event == AE_WPN_PLAYWPNSOUND) {
            const char* pszSoundName = pEvent->options->GetMemberStringRaw(CKV3MemberName(0x70e8f456u, "name"), "");
            int iSnd = GetWeaponSoundFromString(pszSoundName);
            if (iSnd != -1)
                WeaponSound(iSnd, 0.0f);
        }
    }
    DevWarning(2, "Unhandled animation event %d from %s --> %s\n", pEvent->event, EntityClassname(pOperator), EntityClassname(this));
}
