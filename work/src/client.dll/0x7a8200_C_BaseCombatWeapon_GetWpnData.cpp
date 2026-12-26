// src: RTTI .?AVC_BaseCombatWeapon@@ slot 347 (+0xad8); .?AVFileWeaponInfo_t@@ (client.dll:0xe5fd00);
//      public Source SDK game/shared/basecombatweapon_shared.cpp CBaseCombatWeapon::GetWpnData & weapon_parse.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/client_entities.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlmap.h"

struct CHudTexture;

struct WeaponSoundEntry_t {
    CUtlString m_strSoundA;  // +0x00
    CUtlString m_strSoundB;  // +0x08
    CUtlString m_strSoundC;  // +0x10
    uint64_t m_nMeta18;      // +0x18 guess
    uint64_t m_nMeta20;      // +0x20 guess
    uint64_t m_nMeta28;      // +0x28 guess
};
static_assert(sizeof(WeaponSoundEntry_t) == 0x30, "WeaponSoundEntry_t size");

static bool WeaponIntLessFunc(const int32_t& lhs, const int32_t& rhs) {
    return lhs < rhs;
}

class FileWeaponInfo_t {
public:
    FileWeaponInfo_t()
        : m_iSlot(0),
          m_iPosition(0),
          m_iMaxClip1(0),
          m_iMaxClip2(0),
          m_iDefaultClip1(0),
          m_iDefaultClip2(0),
          m_iWeight(0),
          m_iRumbleEffect(-1),
          m_nWeaponMeta70(0),
          m_nWeaponMeta74(0),
          m_iFlags(0),
          m_bParsedScript(false),
          m_bLoadedHudElements(false),
          m_bAutoSwitchTo(false),
          m_bAutoSwitchFrom(false),
          m_bBuiltRightHanded(false),
          m_bAllowFlipping(true),
          m_bShowUsageHint(true),
          m_pIconActive(nullptr),
          m_pIconInactive(nullptr),
          m_pIconAmmo(nullptr),
          m_pIconAmmo2(nullptr),
          m_pIconCrosshair(nullptr),
          m_pIconAutoaim(nullptr),
          m_pIconZoomCross(nullptr),
          m_pIconZoomAutoaim(nullptr),
          m_pIconSmall(nullptr),
          m_SubProperties(WeaponIntLessFunc)
    {}

    ~FileWeaponInfo_t();
    virtual void Parse(void* pKeyValuesData, const char* szWeaponName);

    CUtlString m_szClassName;                     // +0x08
    CUtlString m_szPrintName;                     // +0x10
    CUtlString m_szViewModel;                     // +0x18
    CUtlString m_szWorldModel;                    // +0x20
    CUtlString m_szAnimPrefix;                    // +0x28
    CUtlString m_szAmmo1;                         // +0x30
    CUtlString m_szAmmo2;                         // +0x38
    CUtlString m_szSoundPrefix;                   // +0x40
    CUtlString m_szHudIcon;                       // +0x48
    int32_t m_iSlot;                              // +0x50
    int32_t m_iPosition;                          // +0x54
    int32_t m_iMaxClip1;                          // +0x58
    int32_t m_iMaxClip2;                          // +0x5c
    int32_t m_iDefaultClip1;                      // +0x60
    int32_t m_iDefaultClip2;                      // +0x64
    int32_t m_iWeight;                            // +0x68
    int32_t m_iRumbleEffect;                      // +0x6c
    int32_t m_nWeaponMeta70;                      // +0x70 guess
    int32_t m_nWeaponMeta74;                      // +0x74 guess
    int32_t m_iFlags;                             // +0x78
    bool m_bParsedScript;                         // +0x7c
    bool m_bLoadedHudElements;                    // +0x7d
    bool m_bAutoSwitchTo;                         // +0x7e
    bool m_bAutoSwitchFrom;                       // +0x7f
    bool m_bBuiltRightHanded;                     // +0x80
    bool m_bAllowFlipping;                        // +0x81
    bool m_bShowUsageHint;                        // +0x82
    CUtlVector<WeaponSoundEntry_t> m_vecSounds;   // +0x88..+0xa0
    CHudTexture* m_pIconActive;                   // +0xa0
    CHudTexture* m_pIconInactive;                 // +0xa8
    CHudTexture* m_pIconAmmo;                     // +0xb0
    CHudTexture* m_pIconAmmo2;                    // +0xb8
    CHudTexture* m_pIconCrosshair;                // +0xc0
    CHudTexture* m_pIconAutoaim;                  // +0xc8
    CHudTexture* m_pIconZoomCross;                // +0xd0
    CHudTexture* m_pIconZoomAutoaim;              // +0xd8
    CHudTexture* m_pIconSmall;                    // +0xe0
    CUtlMap<int32_t, CUtlString> m_SubProperties; // +0xe8..+0x110
};
static_assert(offsetof(FileWeaponInfo_t, m_iSlot) == 0x50, "m_iSlot offset");
static_assert(offsetof(FileWeaponInfo_t, m_bBuiltRightHanded) == 0x80, "m_bBuiltRightHanded offset");
static_assert(offsetof(FileWeaponInfo_t, m_vecSounds) == 0x88, "m_vecSounds offset");
static_assert(offsetof(FileWeaponInfo_t, m_pIconActive) == 0xa0, "m_pIconActive offset");
static_assert(offsetof(FileWeaponInfo_t, m_SubProperties) == 0xe8, "m_SubProperties offset");
static_assert(sizeof(FileWeaponInfo_t) == 0x110, "FileWeaponInfo_t size");

class GameFileWeaponInfo_t : public FileWeaponInfo_t {
public:
    GameFileWeaponInfo_t() {}
};

// client.dll:0x7a8200 (356 B)
const FileWeaponInfo_t& C_BaseCombatWeapon::GetWpnData() const {
    static GameFileWeaponInfo_t s_DefaultWeaponInfo;
    return m_pWeaponData ? *static_cast<const FileWeaponInfo_t*>(m_pWeaponData) : s_DefaultWeaponInfo;
}
