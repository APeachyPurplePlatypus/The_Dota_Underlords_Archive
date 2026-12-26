// src: RTTI .?AVCViewRender@@ (client.dll vtable 0xe436a0, slot 7; shared with CDACViewRender)
//   OnRenderStart (0x8ab5c0, 155 B; guess: name, Source SDK view.cpp calls the color correction update there):
//   custom weapon draw for every client weapon that is not dormant, then the deprecated color correction update.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_viewrender.h"
#include "../../include/source2/tier1/utllinkedlist.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // imp:tier0.dll!Warning

extern CUtlLinkedList<C_BaseCombatWeapon*> g_ClientWeaponList; // src: client.dll:0x10b5298 (the C_BaseCombatWeapon constructor links itself) guess: name

constexpr uint32_t EF_IS_DORMANT = 1u << 7; // guess: Source 2 EntityFlags_t name

// src: str "CColorCorrectionMgr::UpdateColorCorrection" (client.dll:0xe87060); expanded into its only caller
class CColorCorrectionMgr {
public:
    static void UpdateColorCorrection();
};

inline void CColorCorrectionMgr::UpdateColorCorrection() {
    static int s_nWarnCount = 0; // src: client.dll:0x118ea74
    if (s_nWarnCount < 1) {
        ++s_nWarnCount;
        Warning("%s(): Deprecated and unimplemented. Fix client code to use new postprocessing resources.\n", __FUNCTION__);
    }
}

inline bool IsDormantEntity(const C_BaseEntity* pEntity) { return (pEntity->m_pEntity->m_flags & EF_IS_DORMANT) != 0; }

// client.dll:0x8ab5c0 (155 B)
void CViewRender::OnRenderStart() {
    for (unsigned short i = g_ClientWeaponList.Head(); i != g_ClientWeaponList.InvalidIndex(); i = g_ClientWeaponList.Next(i)) {
        C_BaseCombatWeapon* pWeapon = g_ClientWeaponList[i];
        if (!IsDormantEntity(pWeapon)) {
            pWeapon->DoCustomWeaponDraw();
        }
    }
    CColorCorrectionMgr::UpdateColorCorrection();
}
