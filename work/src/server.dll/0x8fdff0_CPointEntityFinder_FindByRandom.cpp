// src: RTTI .?AVCPointEntityFinder@@; public Source SDK game/server/point_entity_finder.cpp (csgo, swarm).
#include "source2/server_point_entity_finder.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_iteration.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_filter_multiple.h"
#include "source2/tier1/utlvector.h"
#include "source2/variant.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iMinVal, int32_t iMaxVal);

// The identity and the entity of a stored handle. The handle is read by reference; the by-value lookup of
// server_entity_iteration.h, which NextEnt uses for a temporary handle, gives other registers.
inline CEntityIdentity* IdentityOfHandle(const CBaseHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    const int nEntry = HandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

inline CBaseEntity* EntityOfHandle(const CBaseHandle& hEntity) {
    CEntityIdentity* pIdentity = IdentityOfHandle(hEntity);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// server.dll:0x8fdff0 (781 B)
void CPointEntityFinder::FindByRandom() {
    m_hEntity.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    CBaseFilter* pFilter = static_cast<CBaseFilter*>(EntityOfHandle(m_hFilter));
    CUtlVector<CBaseEntity*> validEnts;

    // note all valid entities
    CBaseEntity* pEntity = NextEnt(nullptr);
    do {
        if (pFilter && pFilter->PassesFilter(this, pEntity))
            validEnts.AddToTail(pEntity);
        pEntity = NextEnt(pEntity);
    } while (pEntity);

    // pick one at random
    if (validEnts.Count() != 0)
        SetHandlePartsFromEntity(m_hEntity, validEnts[RandomInt(0, validEnts.Count() - 1)]);
}

inline void CPointEntityFinder::FindEntity() {
    // Get the reference entity, if it exists
    if (m_iRefName.m_pString)
        SetHandlePartsFromEntity(m_hReference, FindEntityByName(nullptr, m_iRefName, this));

    switch (m_FindMethod) {
    case ENT_FIND_METHOD_NEAREST:
    case ENT_FIND_METHOD_FARTHEST:
        FindByDistance();
        break;
    case ENT_FIND_METHOD_RANDOM:
        FindByRandom();
        break;
    }
}

// server.dll:0x8fe300 (362 B)
void CPointEntityFinder::InputFindEntity(inputdata_t& inputdata) {
    FindEntity();
    m_OnFoundEntity.FireOutput(inputdata.pActivator, EntityOfHandle(m_hEntity));
}
