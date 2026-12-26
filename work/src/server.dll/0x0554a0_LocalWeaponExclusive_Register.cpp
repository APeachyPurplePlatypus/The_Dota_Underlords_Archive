// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: str "LocalWeaponExclusive" (FUN_0554a0); local-static registration entry {name, handler} published through a global
struct CEntry { const char* m_pszName; void (*m_pfn)(); CEntry(const char* p, void (*f)()) { m_pszName = p; m_pfn = f; } };
void LocalWeaponExclusiveHandler();
CEntry* g_pEntry;
void FUN_0554a0() { static CEntry s_entry("LocalWeaponExclusive", LocalWeaponExclusiveHandler); g_pEntry = &s_entry; }
