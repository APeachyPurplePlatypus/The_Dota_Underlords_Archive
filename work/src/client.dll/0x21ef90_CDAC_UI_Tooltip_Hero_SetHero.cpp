#include "source2/client_ui_dac_tooltips.h"
#include "source2/client_game_rules.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/tier1/fmtstr.h"

// src: guess - level lookup follows the same bounds as CDAC_AbilityLevelArray::GetForLevel.
template <typename T>
static T GetUnitStatForLevel(const CUtlVector<T>& values, int level) {
    if (!values.Count())
        return T();

    const int last = values.Count() - 1;
    const int requested = level - 1;
    const int& index = requested >= last ? last : requested;
    if (index < 0)
        return values[0];
    return values[index];
}

static int64_t GetBaseDPS(const DACUnitDef& hero) {
    const float attackRate = GetUnitStatForLevel(hero.m_vecAttackRate, 1);
    const float secondsPerAttack = attackRate > 0.0f ? attackRate : 0.0001f;
    const int minDamage = GetUnitStatForLevel(hero.m_vecDamageMin, 1);
    const int maxDamage = GetUnitStatForLevel(hero.m_vecDamageMax, 1);
    return static_cast<int64_t>((minDamage + maxDamage) * 0.5f / secondsPerAttack);
}

static void SetHeroIcon(panorama::CImagePanel& icon, const char* path) {
    panorama::ImageSourceDesc_t image;
    image.m_bHasCropRect = icon.m_bPreserveAspect;
    icon.SetImageInternal(path, nullptr, nullptr, image);
}

// src: guess - client.dll:0x220db0 passes the unit ID to populate DACHeroTooltip.
void CDAC_UI_Tooltip_Hero::SetHero(int nUnitID) {
    if (!g_pGameRules)
        return;

    const DACUnitDef* hero = g_pDACGameManager->FindUnitDefinition(nUnitID);
    if (!hero)
        return;

    SetDialogVariableLocString("hero_name", hero->m_strDisplayName.Get());
    SetDialogVariableInt("dps", GetBaseDPS(*hero));
    SetDialogVariableInt("hero_tier", hero->m_nDraftTier);

    auto* icon = static_cast<panorama::CImagePanel*>(FindChildInLayoutFile("HeroIcon"));
    if (!icon)
        return;

    SetHeroIcon(*icon, CFmtStr("file://{images}/heroes/icons/%s.png", hero->m_strDotaUnitName.Get()));
}
