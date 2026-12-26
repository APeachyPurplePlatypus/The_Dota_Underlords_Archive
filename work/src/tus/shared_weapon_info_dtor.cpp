// src: RTTI .?AVFileWeaponInfo_t@@ / .?AVGameFileWeaponInfo_t@@ (server.dll:0xef9c20, client.dll:0xe5fd00);
//      public Source SDK game/shared/weapon_parse.h FileWeaponInfo_t::~FileWeaponInfo_t().
// Targets: server.dll:0x793420 & client.dll:0x7a0750 (483 B, 9 chunks each = 18 .pdata rows).
// Canonical recipe: area=game (14.29.30148, --profile valve, /Ob3 /fp:fast /d2OptimizeMagicStatics- /Iwork/include).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlmap.h"

struct WeaponSoundEntry_t {
    CUtlString m_strSoundA;  // +0x00
    CUtlString m_strSoundB;  // +0x08
    CUtlString m_strSoundC;  // +0x10
    uint64_t m_nMeta18;      // +0x18 guess
    uint64_t m_nMeta20;      // +0x20 guess
    uint64_t m_nMeta28;      // +0x28 guess
};
static_assert(sizeof(WeaponSoundEntry_t) == 0x30, "WeaponSoundEntry_t size");

// src: server.dll:0x7a8c80, client.dll:0x7a1b60 (explicitly instantiated in shared_weapon_info_rbtree_purge.cpp)
extern template void CUtlRBTree<
    CUtlMap<int32_t, CUtlString>::Node_t,
    uint16_t,
    CUtlMap<int32_t, CUtlString>::CKeyLess>::Purge();

// src: public Source SDK game/shared/weapon_parse.h FileWeaponInfo_t
class FileWeaponInfo_t {
public:
    ~FileWeaponInfo_t();

    void* m_pVftableOrBase;                    // +0x00
    CUtlString m_strClassName;                 // +0x08
    CUtlString m_strPrintName;                 // +0x10
    CUtlString m_strViewModel;                 // +0x18
    CUtlString m_strWorldModel;                // +0x20
    CUtlString m_strAnimPrefix;                // +0x28
    CUtlString m_strAmmoPrimary;               // +0x30
    CUtlString m_strAmmoSecondary;             // +0x38
    CUtlString m_strSoundPrefix;               // +0x40
    CUtlString m_strHudIcon;                   // +0x48
    uint64_t m_nProps50[7];                    // +0x50..+0x88 guess: integer/flag weapon properties
    CUtlVector<WeaponSoundEntry_t> m_vecSounds;// +0x88..+0xa0
    uint64_t m_nPropsA0[9];                    // +0xa0..+0xe8 guess: extra weapon metadata
    CUtlMap<int32_t, CUtlString> m_SubProperties; // +0xe8..+0x110
};
static_assert(offsetof(FileWeaponInfo_t, m_strHudIcon) == 0x48, "m_strHudIcon offset");
static_assert(offsetof(FileWeaponInfo_t, m_vecSounds) == 0x88, "m_vecSounds offset");
static_assert(offsetof(FileWeaponInfo_t, m_SubProperties) == 0xe8, "m_SubProperties offset");
static_assert(sizeof(FileWeaponInfo_t) == 0x110, "FileWeaponInfo_t size");

FileWeaponInfo_t::~FileWeaponInfo_t() {}
