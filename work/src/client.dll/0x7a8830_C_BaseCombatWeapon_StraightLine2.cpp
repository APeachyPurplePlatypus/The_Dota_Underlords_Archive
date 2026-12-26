// src: RTTI (.?AVC_BaseCombatWeapon@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseCombatWeapon straight-line virtual methods (5 RVAs):
//   DrawModelOrCheck (0x7c2480, 60 B), GetWeaponModeScore (0x7a5210, 82 B),
//   ActivityOverride (0x7addc0, 119 B), ReloadWeaponDefault (0x7aa890, 135 B),
//   OnWeaponDataChanged (0x7a7510, 137 B).
// Compiler: MSVC 14.0 (`--profile valve --toolset 14.0 -- /wd4577`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

class IWeaponModeEvaluator {
public:
    virtual void v0(); virtual void v1();
    virtual int EvalWeaponMode(int nMode1, int nMode2); // slot 2 (+0x10)
};
extern IWeaponModeEvaluator g_WeaponModeEvaluator; // src: client.dll:0x1169b00

struct CWeaponModelHelpers {
    static uint32_t GetModelFlags(void* pModel); // src: client.dll:0xaef220
};

static inline bool IsWeaponRenderEnabled(const CRenderComponent* pRender) {
    if (!pRender || !pRender->m_bEnableRendering) {
        return false;
    }
    return (pRender->m_nSplitscreenFlags & 1u) != 0;
}

// client.dll:0x7c2480 (60 B)
int C_BaseCombatWeapon::DrawModelOrCheck() {
    if (IsWeaponRenderEnabled(m_pRenderComponent) && !CheckCustomWeaponDraw()) {
        DoCustomWeaponDraw();
    }
    return 0;
}

// client.dll:0x7a5210 (82 B)
int C_BaseCombatWeapon::GetWeaponModeScore() {
    IWeaponModeEvaluator* pEval = &g_WeaponModeEvaluator;
    return pEval->EvalWeaponMode(GetFireMode1(), GetFireMode2());
}

// client.dll:0x7addc0 (119 B)
int C_BaseCombatWeapon::ActivityOverride(int nBaseAct, bool* pRequired) {
    WeaponActTable_t* pTable = ActivityList();
    int nCount = ActivityListCount();
    for (int i = 0; i < nCount; ++i, ++pTable) {
        if (nBaseAct == pTable->m_nBaseAct) {
            if (pRequired) {
                *pRequired = pTable->m_bRequired;
            }
            return pTable->m_nWeaponAct;
        }
    }
    return nBaseAct;
}

// client.dll:0x7aa890 (135 B)
void C_BaseCombatWeapon::ReloadWeaponDefault() {
    DefaultDeploy(GetViewModel(0), GetWorldModel(), GetDrawActivity(), GetAnimPrefix());
}

// client.dll:0x7a7510 (137 B)
void C_BaseCombatWeapon::OnWeaponDataChanged(uint32_t nUpdateType) {
    BaseWeaponOnDataChanged(nUpdateType);
    AddToEntityList(1, 0);
    if (nUpdateType > 1) {
        void* pModel = GetModel();
        if (pModel) {
            m_bIsStaticProp = ((CWeaponModelHelpers::GetModelFlags(pModel) >> 10) & 1u) == 0;
        }
        m_bInitModelEffects = true;
        AddToEntityList(1, 0);
        BaseWeaponPostModel();
    }
    if (!m_pWeaponData) {
        LoadWeaponData();
    }
}
