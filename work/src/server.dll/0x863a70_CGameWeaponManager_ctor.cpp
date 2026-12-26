// src: RTTI (.?AVCGameWeaponManager@@ in server.dll:0x863a70, 316 B, 5 CHAININFO chunks);
//      schema (work/schemas/server.dll.json: CGameWeaponManager sizeof 0x478, base CBaseEntity 0x440);
//      datamap (server.dll:0x863cf0: m_iszWeaponName @ +0x440, m_pWeaponClass @ +0x448, m_iMaxPieces @ +0x450,
//      m_flAmmoMod @ +0x454, m_bExpectingWeapon @ +0x458, m_ManagedNonWeapons @ +0x460).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"

class CGameWeaponManager;

extern CUtlVector<CGameWeaponManager*> g_WeaponManagers; // src: server.dll:0x127f1b8

class CGameWeaponManager : public CBaseEntity {
public:
    CGameWeaponManager();

    CUtlSymbolLarge m_iszWeaponName;                      // +0x440
    void* m_pWeaponClass;                                 // +0x448
    int32_t m_iMaxPieces;                                 // +0x450
    float m_flAmmoMod;                                    // +0x454
    bool m_bExpectingWeapon;                              // +0x458
    CUtlVector<CHandle<CBaseEntity>> m_ManagedNonWeapons; // +0x460
};
static_assert(offsetof(CGameWeaponManager, m_iszWeaponName) == 0x440, "m_iszWeaponName");
static_assert(offsetof(CGameWeaponManager, m_pWeaponClass) == 0x448, "m_pWeaponClass");
static_assert(offsetof(CGameWeaponManager, m_iMaxPieces) == 0x450, "m_iMaxPieces");
static_assert(offsetof(CGameWeaponManager, m_flAmmoMod) == 0x454, "m_flAmmoMod");
static_assert(offsetof(CGameWeaponManager, m_bExpectingWeapon) == 0x458, "m_bExpectingWeapon");
static_assert(offsetof(CGameWeaponManager, m_ManagedNonWeapons) == 0x460, "m_ManagedNonWeapons");
static_assert(sizeof(CGameWeaponManager) == 0x478, "CGameWeaponManager size");

// server.dll:0x863a70 (316 B, 5 CHAININFO chunks)
CGameWeaponManager::CGameWeaponManager() {
    m_flAmmoMod = 1.0f;
    m_bExpectingWeapon = false;
    g_WeaponManagers.AddToTail(this);
}
