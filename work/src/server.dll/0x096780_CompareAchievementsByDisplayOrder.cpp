// src: guess - CPlayerAchievementState sorts CBaseAchievement pointers by display order
// V_qsort at 0x096d8b. IAchievement slot 13 (0xc8cb00) calls 0x095280,
// which reads m_iDisplayOrder at CBaseAchievement +0xb4.
#include "source2/server_base_achievement.h"

int CompareAchievementsByDisplayOrder(CBaseAchievement* const* a, CBaseAchievement* const* b)
{
    return (*a)->GetDisplayOrder() - (*b)->GetDisplayOrder();
}
