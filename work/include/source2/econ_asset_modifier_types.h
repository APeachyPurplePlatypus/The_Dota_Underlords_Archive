#pragma once
// rf1 2026-11-29. The asset modifier classes of the econ item schema (server.dll / client.dll RTTI: 55 classes with the
// base list ... : CAssetModifier; vtables of 6 slots, work/cal/hs3/rtti_server.json). Only what the type-id slot needs is
// declared; members and the other overrides are added by whoever reconstructs each class.
// src: disasm of slot 2 of every class (server.dll 0x9d7bd0 CActivityModifier ... 0x9da7e0 CPortraitModifier_Game,
//      110 B each): `static int s = <counter>; <counter>++; <per-class global> = s;` with one function-local static and
//      one global per class. server.dll 0x2d92b0 contains the CParticleModifier copy inline (same static 0x1309084, same
//      global 0x12bd718) and uses the value, so the slot returns it.
// NOTE: work/include/source2/asset_modifiers_g10.h has older standalone CActivityModifier / CParticleCombined stand-ins
//       (no base class); do not include both headers in one TU.
#include "server_asset_modifier.h"

// guess: name and form (the SDK's Internal_GetAttributeTypeUniqueIdentifierNextValue is the model: a counter that hands
// out the next value). Shipped: one counter per module (server.dll 0x12bd650), expanded inline at every use.
inline int Internal_GetAssetModifierTypeNextValue() {
    static int s_nCounter = 0;
    int nCounter = s_nCounter;
    s_nCounter++;
    return nCounter;
}

// guess: macro, member and static names. GetType / GetTypeName are slots 2 / 3 of CAssetModifier. GetStaticType is a function of its own:
// code without an object expands it too, with the same static (client.dll:0x129330 and the slot 0x8daa20 both use 0x11a0c0c).
#define DECLARE_ASSET_MODIFIER_TYPE(className, baseName)           \
public:                                          \
    className(KeyValues* pKV, KeyValues* pDefinition, bool bParseCriteria, int nMinPriority) \
        : baseName(pKV, pDefinition, bParseCriteria, nMinPriority) {} \
    static int GetStaticType() {                 \
        static int s_nUniqueType = Internal_GetAssetModifierTypeNextValue(); \
        s_nType = s_nUniqueType;                 \
        return s_nType;                          \
    }                                            \
    int GetType() override;                      \
    const char* GetTypeName() override;          \
    void Parse(KeyValues* pDefinition) override; \
    static int s_nType

#define IMPLEMENT_ASSET_MODIFIER_TYPE(className)                          \
    int className::GetType() { return GetStaticType(); }

class CActivityModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CActivityModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CActivityModifier) == 0x38, "CActivityModifier size");
class CAnnouncerModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CAnnouncerModifier, CAssetModifier);
};
static_assert(sizeof(CAnnouncerModifier) == 0x30, "CAnnouncerModifier size");
class CAnnouncerPreviewModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CAnnouncerPreviewModifier, CAssetModifier);
};
static_assert(sizeof(CAnnouncerPreviewModifier) == 0x30, "CAnnouncerPreviewModifier size");
class CHudSkinModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CHudSkinModifier, CAssetModifier);
    // src: key read in Parse, server.dll:0x9d7df0; the offset is proven there, the name is built from the key
    int m_bDayNight; // +0x30 guess: name; 1 when the modifier is "day_night"; written as 4 bytes
};
static_assert(sizeof(CHudSkinModifier) == 0x38, "CHudSkinModifier size");
class CAbilityNameModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CAbilityNameModifier, CAssetModifier);
};
static_assert(sizeof(CAbilityNameModifier) == 0x30, "CAbilityNameModifier size");
class CSoundModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CSoundModifier, CAssetModifier);
};
static_assert(sizeof(CSoundModifier) == 0x30, "CSoundModifier size");
class CSpeechModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CSpeechModifier, CAssetModifier);
};
static_assert(sizeof(CSpeechModifier) == 0x30, "CSpeechModifier size");
class CChatWheelModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CChatWheelModifier, CAssetModifier);
};
static_assert(sizeof(CChatWheelModifier) == 0x30, "CChatWheelModifier size");
class CParticleCreateModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CParticleCreateModifier, CAssetModifier);
    // src: keys read in Parse, server.dll:0x999f30; each offset is proven there, each name is built from its key
    int m_nSpawnInLoadoutOnly;                // +0x30 guess: name; key "spawn_in_loadout_only"
    CUtlStringToken m_CustomType;             // +0x34 guess: name; key "custom_type"
    bool m_bSpawnInAlternateLoadoutOnly : 1;  // +0x38 guess: name; key "spawn_in_alternate_loadout_only"
    bool m_bIsLoadoutIntroEffect : 1;         // guess: name; key "is_loadout_intro_effect"
    bool m_bFakeParticleSystem : 1;           // guess: name; key "fake_particle_system"
    bool m_bDestroyImmediately : 1;           // guess: name; key "destroy_immediately"
    bool m_bHideInShop : 1;                   // guess: name; key "hide_in_shop"
};
static_assert(sizeof(CParticleCreateModifier) == 0x40, "CParticleCreateModifier size");
class CParticleSnapshotModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CParticleSnapshotModifier, CAssetModifier);
};
static_assert(sizeof(CParticleSnapshotModifier) == 0x30, "CParticleSnapshotModifier size");
class CParticleControlPointModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CParticleControlPointModifier, CAssetModifier);
    uint8_t m_Unknown30[16];
};
static_assert(sizeof(CParticleControlPointModifier) == 0x40, "CParticleControlPointModifier size");
class CParticleModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CParticleModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CParticleModifier) == 0x38, "CParticleModifier size");
class CParticleCombined : public CParticleModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CParticleCombined, CParticleModifier);
    uint8_t m_Unknown38[8];
};
static_assert(sizeof(CParticleCombined) == 0x40, "CParticleCombined size");
class CModelModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CModelModifier, CAssetModifier);
};
static_assert(sizeof(CModelModifier) == 0x30, "CModelModifier size");
class CEntityModelModifier : public CModelModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CEntityModelModifier, CModelModifier);
};
static_assert(sizeof(CEntityModelModifier) == 0x30, "CEntityModelModifier size");
class CEntityClientsideModelModifier : public CModelModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CEntityClientsideModelModifier, CModelModifier);
    // src: keys read in Parse, server.dll:0x9d8560; each offset is proven there, each name is built from its key
    bool m_bReplaceAnimations;      // +0x30 guess: name; key "replace_animations"
    CUtlString m_sPortraitActivity; // +0x38 guess: name; key "portrait_activity"
};
static_assert(sizeof(CEntityClientsideModelModifier) == 0x40, "CEntityClientsideModelModifier size");
class CEntityScaleModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CEntityScaleModifier, CAssetModifier);
    // src: key read in Parse, server.dll:0x9d8680; the offset is proven there, the name is built from the key
    float m_flScaleSize; // +0x30 guess: name; key "scale_size"
};
static_assert(sizeof(CEntityScaleModifier) == 0x38, "CEntityScaleModifier size");
class CIconModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CIconModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CIconModifier) == 0x38, "CIconModifier size");
class CIconModifier_Hero : public CIconModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CIconModifier_Hero, CIconModifier);
};
static_assert(sizeof(CIconModifier_Hero) == 0x38, "CIconModifier_Hero size");
class CIconModifier_HeroMinimap : public CIconModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CIconModifier_HeroMinimap, CIconModifier);
};
static_assert(sizeof(CIconModifier_HeroMinimap) == 0x38, "CIconModifier_HeroMinimap size");
class CInventoryIconModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CInventoryIconModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CInventoryIconModifier) == 0x38, "CInventoryIconModifier size");
class CAbilityIconModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CAbilityIconModifier, CAssetModifier);
};
static_assert(sizeof(CAbilityIconModifier) == 0x30, "CAbilityIconModifier size");
class CCourierModifier : public CModelModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CCourierModifier, CModelModifier);
};
static_assert(sizeof(CCourierModifier) == 0x30, "CCourierModifier size");
class CCourierFlyingModifier : public CModelModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CCourierFlyingModifier, CModelModifier);
};
static_assert(sizeof(CCourierFlyingModifier) == 0x30, "CCourierFlyingModifier size");
class CHeroModelChangeModifier : public CModelModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CHeroModelChangeModifier, CModelModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CHeroModelChangeModifier) == 0x38, "CHeroModelChangeModifier size");
class CLoadingScreenModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CLoadingScreenModifier, CAssetModifier);
};
static_assert(sizeof(CLoadingScreenModifier) == 0x30, "CLoadingScreenModifier size");
class CVersusScreenModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CVersusScreenModifier, CAssetModifier);
};
static_assert(sizeof(CVersusScreenModifier) == 0x30, "CVersusScreenModifier size");
class CResponseCriteriaModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CResponseCriteriaModifier, CAssetModifier);
};
static_assert(sizeof(CResponseCriteriaModifier) == 0x30, "CResponseCriteriaModifier size");
class CCustomKillEffectModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CCustomKillEffectModifier, CAssetModifier);
};
static_assert(sizeof(CCustomKillEffectModifier) == 0x30, "CCustomKillEffectModifier size");
class CHexModelModifier : public CModelModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CHexModelModifier, CModelModifier);
};
static_assert(sizeof(CHexModelModifier) == 0x30, "CHexModelModifier size");
class CSoundscapeModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CSoundscapeModifier, CAssetModifier);
};
static_assert(sizeof(CSoundscapeModifier) == 0x30, "CSoundscapeModifier size");
class CWeatherModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CWeatherModifier, CAssetModifier);
    // src: key read in Parse, server.dll:0x9d8ec0; the offset is proven there, the name is built from the key
    int m_nWeatherType; // +0x30 guess: name; key "weather_type"
};
static_assert(sizeof(CWeatherModifier) == 0x38, "CWeatherModifier size");
class CPortraitBackgroundModelModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CPortraitBackgroundModelModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CPortraitBackgroundModelModifier) == 0x38, "CPortraitBackgroundModelModifier size");
class CPortraitBackgroundParticleModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CPortraitBackgroundParticleModifier, CAssetModifier);
};
static_assert(sizeof(CPortraitBackgroundParticleModifier) == 0x30, "CPortraitBackgroundParticleModifier size");
class CPortraitBackgroundMapModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CPortraitBackgroundMapModifier, CAssetModifier);
};
static_assert(sizeof(CPortraitBackgroundMapModifier) == 0x30, "CPortraitBackgroundMapModifier size");
class CBuffModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CBuffModifier, CAssetModifier);
};
static_assert(sizeof(CBuffModifier) == 0x30, "CBuffModifier size");
class CCursorPackModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CCursorPackModifier, CAssetModifier);
};
static_assert(sizeof(CCursorPackModifier) == 0x30, "CCursorPackModifier size");
class CStrangeControlPointModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CStrangeControlPointModifier, CAssetModifier);
    // src: key read in Parse, server.dll:0x9d9270; the offset is proven there, the name is built from the key
    int m_nStrangeType;  // +0x30 guess: name; key "strange_type"
    int m_nControlPoint; // +0x34 guess: name; key "control_point"
};
static_assert(sizeof(CStrangeControlPointModifier) == 0x38, "CStrangeControlPointModifier size");
class CPetModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CPetModifier, CAssetModifier);
    // src: keys read in Parse, server.dll:0x99a120; each offset is proven there, each name is built from its key
    CUtlString m_sPickupItem;           // +0x30 guess: name; key "pickup_item"
    int m_nSkin;                        // +0x38 guess: name; key "skin"
    float m_flIngameScale;              // +0x3c guess: name; key "ingame_scale"
    float m_flLoadoutScale;             // +0x40 guess: name; key "loadout_scale"
    float m_vecLoadoutDefaultOffset[3]; // +0x44 guess: name; key "loadout_default_offset", "x y z" text
    int m_nLevelupRule;                 // +0x50 guess: name; key "levelup_rule", index in a table of names
    int m_nStrangeType;                 // +0x54 guess: name; key "strange_type"
    int m_nCompendiumEventID;           // +0x58 guess: name; key "compendium_event_id"
    bool m_bSupportsCoopTeleport;       // +0x5c guess: name; key "supports_coop_teleport"
};
static_assert(sizeof(CPetModifier) == 0x60, "CPetModifier size");
class CHealthBarModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CHealthBarModifier, CAssetModifier);
    // src: key read in Parse, server.dll:0x9d94e0; the offset is proven there, the name is built from the key
    int m_nOffset; // +0x30 guess: name; key "offset"
};
static_assert(sizeof(CHealthBarModifier) == 0x38, "CHealthBarModifier size");
class CEntityHealthBarModifier : public CHealthBarModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CEntityHealthBarModifier, CHealthBarModifier);
};
static_assert(sizeof(CEntityHealthBarModifier) == 0x38, "CEntityHealthBarModifier size");
class CAdditionalWearableModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CAdditionalWearableModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CAdditionalWearableModifier) == 0x38, "CAdditionalWearableModifier size");
class CMapModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CMapModifier, CAssetModifier);
};
static_assert(sizeof(CMapModifier) == 0x30, "CMapModifier size");
class CWeatherEffectModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CWeatherEffectModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CWeatherEffectModifier) == 0x38, "CWeatherEffectModifier size");
class CTerrainParticleEffectModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CTerrainParticleEffectModifier, CAssetModifier);
};
static_assert(sizeof(CTerrainParticleEffectModifier) == 0x30, "CTerrainParticleEffectModifier size");
class CArcanaLevelModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CArcanaLevelModifier, CAssetModifier);
    // src: key read in Parse, server.dll:0x9d97f0; the offset is proven there, the name is built from the key
    int m_nLevel; // +0x30 guess: name; key "level"
};
static_assert(sizeof(CArcanaLevelModifier) == 0x38, "CArcanaLevelModifier size");
class CNamedValueModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CNamedValueModifier, CAssetModifier);
    // src: key read in Parse, server.dll:0x9d98d0; the offset is proven there, the name is built from the key
    int m_nValue;    // +0x30 guess: name; key "value" as an integer
    float m_flValue; // +0x34 guess: name; key "value" as a float
};
static_assert(sizeof(CNamedValueModifier) == 0x38, "CNamedValueModifier size");
class CNPCMaterialOverrideModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CNPCMaterialOverrideModifier, CAssetModifier);
};
static_assert(sizeof(CNPCMaterialOverrideModifier) == 0x30, "CNPCMaterialOverrideModifier size");
class CSkinChangeModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CSkinChangeModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CSkinChangeModifier) == 0x38, "CSkinChangeModifier size");
class CWaterMaterialOverrideModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CWaterMaterialOverrideModifier, CAssetModifier);
};
static_assert(sizeof(CWaterMaterialOverrideModifier) == 0x30, "CWaterMaterialOverrideModifier size");
class CColorCorrectionMaterialOverrideModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CColorCorrectionMaterialOverrideModifier, CAssetModifier);
};
static_assert(sizeof(CColorCorrectionMaterialOverrideModifier) == 0x30, "CColorCorrectionMaterialOverrideModifier size");
class CDefaultIdleExpresionModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CDefaultIdleExpresionModifier, CAssetModifier);
};
static_assert(sizeof(CDefaultIdleExpresionModifier) == 0x30, "CDefaultIdleExpresionModifier size");
class CPortraitBackgroundLightModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CPortraitBackgroundLightModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CPortraitBackgroundLightModifier) == 0x38, "CPortraitBackgroundLightModifier size");
class CPortraitBackgroundCameraModifier : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CPortraitBackgroundCameraModifier, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CPortraitBackgroundCameraModifier) == 0x38, "CPortraitBackgroundCameraModifier size");
class CPortraitModifier_Game : public CAssetModifier {
    DECLARE_ASSET_MODIFIER_TYPE(CPortraitModifier_Game, CAssetModifier);
    uint8_t m_Unknown30[8];
};
static_assert(sizeof(CPortraitModifier_Game) == 0x38, "CPortraitModifier_Game size");
