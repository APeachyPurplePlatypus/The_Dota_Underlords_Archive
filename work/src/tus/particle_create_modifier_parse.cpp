// src: RTTI .?AVCParticleCreateModifier@@ slot 1; the key strings (server.dll:0x999f30, client.dll:0x8e63b0, 309 B each)
#include "source2/particle_create_mod_g11.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/tier1/keyvalues.h"

void CParticleCreateModifier::Parse() {
    m_nSpawnInLoadoutOnly = m_pKV->GetInt("spawn_in_loadout_only");
    m_bSpawnInAlternateLoadoutOnly = m_pKV->GetBool("spawn_in_alternate_loadout_only");
    m_bIsLoadoutIntroEffect = m_pKV->GetBool("is_loadout_intro_effect");
    m_bFakeParticleSystem = m_pKV->GetBool("fake_particle_system");
    m_bDestroyImmediately = m_pKV->GetBool("destroy_immediately");
    m_nCustomType = MakeStringToken(m_pKV->GetString("custom_type"));
    m_bHideInShop = m_pKV->GetBool("hide_in_shop");
}
