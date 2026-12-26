// src: RTTI .?AVCFakeSpawnGroup@@, .?AVISpawnGroup@@; only caller CSpawnGroupMgrGameSystem::ReleaseSpawnGroup (client.dll:0x2c82e1)
#include "source2/client_fake_spawn_group.h"
#include "source2/tier0_memalloc.h"

// client.dll:0x2c7bc0 (352 B): the spawn group goes away; an entry that must stay gets a copy of its description.
void ClientSpawnGroupEntry_t::Release() {
    m_bReleased = true;
    if (!m_bKeepAfterRelease)
        return;
    CFakeSpawnGroup* pFake = new CFakeSpawnGroup;
    pFake->m_strA = m_pSpawnGroup->GetWorldName();
    pFake->m_strB = m_pSpawnGroup->GetLumpName();
    pFake->m_strC = m_pSpawnGroup->GetMapName();
    pFake->m_nHandle = m_pSpawnGroup->GetHandle();
    pFake->m_nFlags24 = m_pSpawnGroup->VFunc_17();
    pFake->m_nUnk28 = m_pSpawnGroup->VFunc_13();
    pFake->m_nUnk2c = m_pSpawnGroup->VFunc_15();
    pFake->m_pResource = m_pSpawnGroup->GetResource();
    m_pSpawnGroup->CopySpawnGroupDesc(&pFake->m_Desc);
    if (pFake->m_pResource)
        pFake->m_pResource->AddRef();
    m_pSpawnGroup = pFake;
}
