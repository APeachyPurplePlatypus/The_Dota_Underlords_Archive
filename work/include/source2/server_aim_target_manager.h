#pragma once
// src: RTTI .?AVCAimTargetManager@@ (server vtable, 39 slots: a CAutoGameSystem; slot 0 = 0x951f0); public Source SDK
//      game/server/entitylist.cpp CAimTargetManager.
#include <stddef.h>
#include "source2/server_entities.h"
#include "source2/gameentitysystem.h"
#include "source2/tier1/utlvector.h"

enum { FL_AIMTARGET = 1 << 16 }; // public Source SDK const.h; server.dll:0x3e560e

class CAimTargetManager : public CAutoGameSystem, public IEntityListener {
public:
    // IEntityListener
    void OnEntityCreated(CEntityInstance* pEntity) override;
    void OnEntitySpawned(CEntityInstance* pEntity) override;
    void OnEntityDeleted(CEntityInstance* pEntity) override;
    void OnEntityParentChanged(CEntityInstance* pEntity, CEntityInstance* pNewParent) override;

    void Clear() { m_targetList.Purge(); }

    bool ShouldAddEntity(CBaseEntity* pEntity) { return (pEntity->m_fFlags & FL_AIMTARGET) != 0; }

    void AddEntity(CBaseEntity* pEntity) {
        if (IsMarkedForDeletion(pEntity))
            return;
        m_targetList.AddToTail(pEntity);
    }

    void RemoveEntity(CBaseEntity* pEntity) {
        int index = m_targetList.Find(pEntity);
        if (m_targetList.IsValidIndex(index))
            m_targetList.FastRemove(index);
    }

private:
    // The identity's flag 9 (as in CPhysBox::ShouldIgnoreDamage, server.dll:0x8d1940).
    static bool IsMarkedForDeletion(const CBaseEntity* pEntity) { return static_cast<unsigned char>(pEntity->m_pEntity->m_flags >> 9) & 1u; }

    CUtlVector<CBaseEntity*> m_targetList; // +0x18 (server.dll:0x3e5645)
};
static_assert(sizeof(CAimTargetManager) == 0x30, "CAimTargetManager size"); // 5 zero stores up to +0x2c, server.dll:0x410780

extern CAimTargetManager* g_pAimManager; // src: server.dll:0x1289a68
