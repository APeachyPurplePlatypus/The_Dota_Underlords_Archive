// src: RTTI (.?AVCBaseCombatWeapon@@ in server.dll:0x7c6010, 314 B);
//      public Source SDK 2013 basecombatweapon_shared.cpp CBaseCombatWeapon::GiveDefaultAmmo.
//      Uses frozen source2/networkvar.h read-only.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/networkvar.h"

class CServerWeaponDefaultAmmo : public CEntityInstance {
public:
    typedef CServerWeaponDefaultAmmo ThisClass;

    void GiveDefaultAmmo(); // server.dll:0x7c6010 (314 B)

    void NetworkStateChanged(uint32_t nFieldOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) {
        typedef void (*Fn)(CServerWeaponDefaultAmmo*, uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);
        (*reinterpret_cast<Fn* const*>(this))[0xa0 / 8](this, nFieldOffset, nArrayIndex, nPathIndex);
    }

    int32_t CallGetDefaultClip1() {
        typedef int32_t (*Fn)(CServerWeaponDefaultAmmo*);
        return (*reinterpret_cast<Fn* const*>(this))[0xaf0 / 8](this);
    }

    int32_t CallGetDefaultClip2() {
        typedef int32_t (*Fn)(CServerWeaponDefaultAmmo*);
        return (*reinterpret_cast<Fn* const*>(this))[0xaf8 / 8](this);
    }

    bool CallUsesClipsForAmmo1() {
        typedef bool (*Fn)(CServerWeaponDefaultAmmo*);
        return (*reinterpret_cast<Fn* const*>(this))[0xb50 / 8](this);
    }

    bool CallUsesClipsForAmmo2() {
        typedef bool (*Fn)(CServerWeaponDefaultAmmo*);
        return (*reinterpret_cast<Fn* const*>(this))[0xb58 / 8](this);
    }

    uint64_t m_aWeaponPrefix[(0x7d8 - sizeof(CEntityInstance)) / sizeof(uint64_t)];
    uint32_t m_nClipAlign;
    CNetworkVar(int32_t, m_iClip1); // +0x7dc
    CNetworkVar(int32_t, m_iClip2); // +0x7e0
    uint32_t m_nAmmoSlotAlign;
    uint64_t m_aWeaponMid[(0x808 - 0x7e8) / sizeof(uint64_t)];
    uint32_t m_nAmmoExtraAlign;
    int32_t m_nPrimaryAmmoCount;    // +0x80c
    int32_t m_nSecondaryAmmoCount;  // +0x810
};
static_assert(offsetof(CServerWeaponDefaultAmmo, m_iClip1) == 0x7dc, "m_iClip1");
static_assert(offsetof(CServerWeaponDefaultAmmo, m_iClip2) == 0x7e0, "m_iClip2");
static_assert(offsetof(CServerWeaponDefaultAmmo, m_nPrimaryAmmoCount) == 0x80c, "m_nPrimaryAmmoCount");
static_assert(offsetof(CServerWeaponDefaultAmmo, m_nSecondaryAmmoCount) == 0x810, "m_nSecondaryAmmoCount");

void CServerWeaponDefaultAmmo::GiveDefaultAmmo() {
    if (CallUsesClipsForAmmo1()) {
        m_iClip1 = CallGetDefaultClip1();
    } else {
        m_nPrimaryAmmoCount = CallGetDefaultClip1();
        m_iClip1 = -1;
    }

    if (CallUsesClipsForAmmo2()) {
        m_iClip2 = CallGetDefaultClip2();
    } else {
        m_nSecondaryAmmoCount = CallGetDefaultClip2();
        m_iClip2 = -1;
    }
}
